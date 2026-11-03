/**
 * @file ft_render_textured.c
 * @brief Triangles texturés sans perspective en C, à l'identique des noyaux d'origine.
 *
 * Origine : FUN_WIN.EXE 0x00452930 (commande de type 17), 0x00452180 (type 22, coordonnées sur
 * 14 bits), 0x00450090 (type 18), 0x00455778 (type 7,
 * sprite tourné fait de deux triangles de type 18), 0x005D7000-0x005D7A7D
 * (gradients et bords), 0x00455AD8 (lignes opaques) et 0x004559F0 (lignes mélangées). Vérifié contre l'assembleur d'origine dans le jeu 32 bits
 * (FT_RASTER_VERIFY, software_rasterizer_command_list.c).
 *
 * Les sommets sont triés de haut en bas (a, b, c). Le bord « texturé » est toujours le bord droit :
 * il porte, ligne par ligne, l'abscisse et les coordonnées de texture u et v ; le bord « simple »
 * (gauche) ne porte que l'abscisse. Chaque ligne est tracée de droite à gauche, en partant des
 * coordonnées du bord droit et en retirant à chaque pixel les gradients de texture du triangle.
 *
 * Nombres : abscisses et ordonnées en 256e de pixel ; u et v en 256e de texel, portés en 65536e
 * (16.16) le long des bords. Les divisions et produits suivent ceux de l'original (quotients sur
 * 64 bits, inverses en 32.32, produits dont on garde les bits 16 à 47 ou 32 à 63).
 */
#include "render/software/ft_render_textured.h"

#include <stddef.h>

/** Lignes que peut porter un bord (l'original en réserve 600). */
#define MAX_EDGE_ROWS 4096

/** Bornes de découpe telles que les noyaux les lisent (variables du distributeur 0x0044F219). */
typedef struct TexturedClip {
    int32_t min_y_fixed; /**< Haut, en 256e de pixel. */
    int32_t max_x_fixed; /**< Première colonne hors découpe à droite, en 256e de pixel. */
    int32_t max_y_fixed; /**< Première ligne hors découpe en bas, en 256e de pixel. */
    int32_t min_x;       /**< Première colonne visible. */
    int32_t min_y;       /**< Première ligne visible. */
    int32_t end_y;       /**< Première ligne hors découpe en bas. */
} TexturedClip;

/** Gradients de texture du triangle, le long d'une ligne (0x005D7000). */
typedef struct TexturedSetup {
    int32_t gradient_u;          /**< Variation de u pour un pixel vers la droite (16.16). */
    int32_t gradient_v;          /**< Variation de v pour un pixel vers la droite (16.16). */
    int32_t correction_u[8];     /**< k × (−gradient_u >> 3) : recul selon la fraction d'abscisse. */
    int32_t correction_v[8];     /**< Même chose pour v. */
    uint32_t span_step;          /**< Pas d'un pixel vers la gauche, mots u et v entrelacés. */
    uint8_t span_step_u_integer; /**< Octet entier du pas de u. */
    const uint8_t *page;         /**< Début de la page de texture (64 Ko). */
    const uint8_t *blend;        /**< Début de la table de mélange (64 Ko), ou NULL : opaque. */
} TexturedSetup;

/** Un bord en cours de parcours (variable 0x004BA578 et suivantes) : deux extrémités. */
typedef struct EdgeInput {
    int32_t x0, y0, x1, y1;
    int32_t u0, v0, u1, v1;
} EdgeInput;

/** Une ligne du bord droit : v et u corrigés à l'abscisse entière, puis cette abscisse. */
typedef struct TexturedRow {
    int32_t v;
    int32_t u;
    int32_t x;
} TexturedRow;

/** Lignes du bord droit (0x00452140 : g_raster_textured_edge_rows). */
typedef struct TexturedRows {
    int32_t count;
    TexturedRow rows[MAX_EDGE_ROWS];
} TexturedRows;

/** Lignes du bord gauche (0x00452140 : g_raster_plain_edge_rows). */
typedef struct PlainRows {
    int32_t first_row;
    int32_t count;
    int32_t x[MAX_EDGE_ROWS];
} PlainRows;

/** Pentes et départs d'un bord, à sa première ligne entière (0x005D7790, 0x005D7A00). */
typedef struct EdgeSlopes {
    int32_t dx, du, dv;
    int32_t x_start, u_start, v_start;
} EdgeSlopes;

/** Lignes en cours de tracé : image, bord gauche, bord droit. */
typedef struct SpanCursor {
    uint8_t *row;
    const int32_t *plain;
    const TexturedRow *textured;
} SpanCursor;

/* Comme dans l'original, les lignes des bords restent d'un triangle à l'autre. */
static TexturedRows s_textured_rows;
static PlainRows s_plain_rows;

/**
 * @brief Addition sur 32 bits qui déborde en boucle (sans comportement indéfini).
 * @param a Premier terme.
 * @param b Second terme.
 * @return a + b, modulo 2^32.
 */
static int32_t add32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }
/**
 * @brief Soustraction sur 32 bits qui déborde en boucle.
 * @param a Premier terme.
 * @param b Terme retranché.
 * @return a - b, modulo 2^32.
 */
static int32_t sub32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }
/**
 * @brief Multiplication sur 32 bits qui déborde en boucle.
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return a × b, modulo 2^32.
 */
static int32_t mul32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }
/**
 * @brief Décalage à gauche sur 32 bits, sans comportement indéfini pour les négatifs.
 * @param a Valeur décalée.
 * @param count Nombre de bits.
 * @return a << count, modulo 2^32.
 */
static int32_t shl32(int32_t a, int count) { return (int32_t)((uint32_t)a << count); }

/**
 * @brief Bits 16 à 47 d'un produit signé (imul, puis shl edx,16 / shr eax,16 / or).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return Les bits 16 à 47 de a × b.
 */
static int32_t mul_shift16(int32_t a, int32_t b)
{
    return (int32_t)(uint32_t)(uint64_t)(((int64_t)a * (int64_t)b) >> 16);
}

/**
 * @brief Bits 32 à 63 d'un produit signé (imul, edx).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return Les 32 bits hauts de a × b.
 */
static int32_t mul_high32(int32_t a, int32_t b)
{
    return (int32_t)(((int64_t)a * (int64_t)b) >> 32);
}

/**
 * @brief Quotient de (numerator << 32) par denominator, sur 32 bits (div).
 * @param numerator Numérateur.
 * @param denominator Dénominateur.
 * @return Le quotient ; 0xFFFFFFFF pour un dénominateur nul (l'original s'arrête alors, jamais dans le jeu).
 */
static uint32_t divide_fraction(uint32_t numerator, uint32_t denominator)
{
    if (denominator == 0) {
        return 0xFFFFFFFFu; /* L'original s'arrête sur une erreur de division : jamais dans le jeu. */
    }
    return (uint32_t)((((uint64_t)numerator) << 32) / denominator);
}

/**
 * @brief Part fraction31 de difference, fraction en 0.31 (shl eax,1 / imul / edx).
 * @param difference Écart.
 * @param fraction31 Part, 2^31 valant 1.
 * @return La part de l'écart.
 */
static int32_t scaled_difference(int32_t difference, uint32_t fraction31)
{
    return mul_high32(shl32(difference, 1), (int32_t)fraction31);
}

/**
 * @brief Quotient signé (difference << 16) / divisor, sur 32 bits (idiv).
 * @param difference Écart.
 * @param divisor Diviseur.
 * @return Le quotient, ou 0 pour un diviseur nul.
 */
static int32_t divide_fixed16(int32_t difference, int32_t divisor)
{
    if (divisor == 0) {
        return 0;
    }
    return (int32_t)(uint32_t)(uint64_t)(((int64_t)difference * 65536) / divisor);
}

/**
 * @brief Pente d'un bord par ligne (0x005D7790) : quotient, ou produit par l'inverse 32.32 de la hauteur.
 * @param difference Écart le long du bord.
 * @param rows Hauteur du bord.
 * @return La pente.
 */
static int32_t edge_gradient(int32_t difference, uint32_t rows)
{
    int32_t reciprocal;

    if (rows > 0x10000u) {
        return divide_fixed16(difference, (int32_t)rows);
    }
    reciprocal = rows <= 2u ? 0x7FFFFFFF : (int32_t)(uint32_t)(0x100000000ull / rows);
    return mul_shift16(difference, reciprocal);
}

/**
 * @brief Gradients de texture le long d'une ligne (0x005D7000). Le triangle trié a, b, c est mesuré à la
 *        ligne de b : middle_span est l'écart entre le bord long (a vers c) et b.
 * @param setup Reçoit les gradients.
 * @param vertex Sommets : ax, ay, bx, by, cx, cy, au, av, bu, bv, cu, cv.
 * @param texture_page Page de texture.
 * @return middle_span.
 */
static int32_t prepare_setup(TexturedSetup *setup, const int32_t vertex[12], const uint8_t *texture_page)
{
    /* vertex : ax, ay, bx, by, cx, cy, au, av, bu, bv, cu, cv. */
    uint32_t rows_ab = (uint32_t)vertex[3] - (uint32_t)vertex[1];
    uint32_t rows_ac = (uint32_t)vertex[5] - (uint32_t)vertex[1];
    int32_t ratio;
    int32_t middle_span;
    int32_t long_v;
    int32_t span_u;
    int32_t span_v;
    int32_t magnitude;
    int32_t negated;
    uint32_t rotated_u;
    uint32_t shifted_v;
    int32_t eighth;
    int k;

    ratio = rows_ac == rows_ab ? 0x7FFFFFFF : (int32_t)(divide_fraction(rows_ab, rows_ac) >> 1);
    middle_span = sub32(mul_high32(shl32(sub32(vertex[4], vertex[0]), 1), ratio), sub32(vertex[2], vertex[0]));
    long_v = mul_high32(shl32(sub32(vertex[11], vertex[7]), 1), ratio);
    span_u = add32(sub32(mul_high32(shl32(sub32(vertex[10], vertex[6]), 1), ratio), vertex[8]), vertex[6]);
    span_v = add32(sub32(long_v, vertex[9]), vertex[7]);

    magnitude = (middle_span >> 31) ^ middle_span;
    if (magnitude > 0x10000) {
        setup->gradient_u = divide_fixed16(span_u, middle_span);
        setup->gradient_v = divide_fixed16(span_v, middle_span);
    } else {
        int32_t reciprocal;

        if (magnitude > 3) {
            reciprocal = (int32_t)(uint32_t)(uint64_t)(0x100000000ll / middle_span);
        } else {
            reciprocal = middle_span >= 0 ? 0x7FFFFFFF : (int32_t)0x80000000u;
        }
        setup->gradient_u = mul_shift16(span_u, reciprocal);
        setup->gradient_v = mul_shift16(span_v, reciprocal);
    }

    negated = sub32(0, setup->gradient_u);
    eighth = negated >> 3;
    setup->correction_u[0] = 0;
    for (k = 1; k < 8; ++k) {
        setup->correction_u[k] = add32(setup->correction_u[k - 1], eighth);
    }
    rotated_u = ((uint32_t)negated >> 16) | ((uint32_t)negated << 16);
    setup->span_step_u_integer = (uint8_t)rotated_u;

    negated = sub32(0, setup->gradient_v);
    shifted_v = (uint32_t)negated >> 8;
    setup->span_step = (rotated_u & 0xFFFF0000u) | (shifted_v & 0xFFFFu);
    eighth = negated >> 3;
    setup->correction_v[0] = 0;
    for (k = 1; k < 8; ++k) {
        setup->correction_v[k] = add32(setup->correction_v[k - 1], eighth);
    }
    setup->page = texture_page - ((uintptr_t)texture_page & 0xFFFFu);
    return middle_span;
}

/**
 * @brief Pentes et départs d'un bord texturé (0x005D7790).
 * @param edge Bord.
 * @return Pentes et départs en x, u et v.
 */
static EdgeSlopes textured_slopes(const EdgeInput *edge)
{
    EdgeSlopes slopes;
    uint32_t rows = (uint32_t)edge->y1 - (uint32_t)edge->y0;
    int32_t fraction = 256 - (edge->y0 & 0xFF);

    slopes.dv = edge_gradient(sub32(edge->v1, edge->v0), rows);
    slopes.du = edge_gradient(sub32(edge->u1, edge->u0), rows);
    slopes.dx = edge_gradient(sub32(edge->x1, edge->x0), rows);
    slopes.u_start = add32(mul32(fraction, slopes.du) >> 8, shl32(edge->u0, 8));
    slopes.v_start = add32(mul32(fraction, slopes.dv) >> 8, shl32(edge->v0, 8));
    slopes.x_start = add32(mul32(fraction, slopes.dx >> 8), shl32(edge->x0, 8));
    return slopes;
}

/**
 * @brief Pente et départ d'un bord simple (0x005D7A00).
 * @param edge Bord.
 * @return Pente et départ en x.
 */
static EdgeSlopes plain_slopes(const EdgeInput *edge)
{
    EdgeSlopes slopes;
    uint32_t rows = (uint32_t)edge->y1 - (uint32_t)edge->y0;
    int32_t fraction = 256 - (edge->y0 & 0xFF);

    slopes.dx = edge_gradient(sub32(edge->x1, edge->x0), rows);
    slopes.x_start = add32(mul32(fraction, slopes.dx >> 8), shl32(edge->x0, 8));
    slopes.du = slopes.dv = slopes.u_start = slopes.v_start = 0;
    return slopes;
}

/**
 * @brief Lignes du bord droit (0x005D74E0).
 * @param setup Gradients du triangle.
 * @param slopes Pentes et départs du bord.
 * @param count Nombre de lignes.
 * @param out Reçoit les lignes.
 * @return Le nombre de lignes écrites (au moins une).
 */
static int32_t emit_textured_rows(const TexturedSetup *setup, const EdgeSlopes *slopes, int32_t count,
                                  TexturedRow *out)
{
    uint32_t u = (uint32_t)slopes->u_start;
    uint32_t v = (uint32_t)slopes->v_start;
    uint32_t x = (uint32_t)slopes->x_start;
    int32_t written = 0;
    unsigned k = (x >> 13) & 7u;

    do {
        if (written >= MAX_EDGE_ROWS) {
            break;
        }
        out[written].u = add32(setup->correction_u[k], (int32_t)u);
        out[written].v = add32(setup->correction_v[k], (int32_t)v);
        u += (uint32_t)slopes->du;
        out[written].x = (int32_t)x >> 16;
        x += (uint32_t)slopes->dx;
        k = (x >> 13) & 7u;
        v += (uint32_t)slopes->dv;
        ++written;
    } while (--count > 0);
    return written;
}

/**
 * @brief Lignes du bord gauche (0x005D7470, ou 0x005D74A0 qui ramène à la première colonne visible).
 * @param slopes Pente et départ du bord.
 * @param count Nombre de lignes.
 * @param out Reçoit les abscisses.
 * @param clamp Non nul pour ramener à la première colonne visible.
 * @param min_x Première colonne visible.
 * @return Le nombre de lignes écrites.
 */
static int32_t emit_plain_rows(const EdgeSlopes *slopes, int32_t count, int32_t *out, int clamp, int32_t min_x)
{
    int64_t position = slopes->x_start;
    int32_t written = 0;

    do {
        int32_t x = (int32_t)(uint32_t)(uint64_t)(position >> 16);

        if (written >= MAX_EDGE_ROWS) {
            break;
        }
        out[written++] = clamp && sub32(x, min_x) < 0 ? min_x : x;
        position += slopes->dx;
    } while (--count > 0);
    return written;
}

/**
 * @brief Bord droit sans découpe (0x005D7210).
 * @param setup Gradients du triangle.
 * @param edge Bord.
 * @param rows Reçoit les lignes.
 */
static void walk_textured(const TexturedSetup *setup, const EdgeInput *edge, TexturedRows *rows)
{
    rows->count = (edge->y1 >> 8) - (edge->y0 >> 8);
    if (rows->count != 0) {
        EdgeSlopes slopes = textured_slopes(edge);

        emit_textured_rows(setup, &slopes, rows->count, rows->rows);
    }
}

/**
 * @brief Bord gauche sans découpe (0x005D7240).
 * @param edge Bord.
 * @param rows Reçoit les lignes.
 */
static void walk_plain(const EdgeInput *edge, PlainRows *rows)
{
    rows->first_row = edge->y0 >> 8;
    rows->count = (edge->y1 >> 8) - rows->first_row;
    if (rows->count != 0) {
        EdgeSlopes slopes = plain_slopes(edge);

        emit_plain_rows(&slopes, rows->count, rows->x, 0, 0);
    }
}

/**
 * @brief Ramène une extrémité à la colonne de découpe le long du gradient de ligne (0x005D7693).
 * @param setup Gradients du triangle.
 * @param clip Découpe.
 * @param x Abscisse de l'extrémité, ramenée.
 * @param u Coordonnée u, ramenée.
 * @param v Coordonnée v, ramenée.
 */
static void slide_to_clip(const TexturedSetup *setup, const TexturedClip *clip, int32_t *x, int32_t *u, int32_t *v)
{
    int32_t beyond = sub32(*x, clip->max_x_fixed);

    *u = sub32(*u, mul_shift16(beyond, setup->gradient_u));
    *v = sub32(*v, mul_shift16(beyond, setup->gradient_v));
    *x = clip->max_x_fixed;
}

/**
 * @brief Découpe d'un bord droit (0x005D7530) : en haut et en bas, puis à droite. Si le bord ne sort qu'en
 *        partie à droite, il est coupé là et la fin d'origine est rendue dans saved.
 * @param setup Gradients du triangle.
 * @param clip Découpe.
 * @param edge Bord, découpé sur place.
 * @param saved Reçoit la fin d'origine du bord coupé.
 * @return 1 si le bord est coupé à droite, 0 sinon.
 */
static int clip_textured_edge(const TexturedSetup *setup, const TexturedClip *clip, EdgeInput *edge,
                              EdgeInput *saved)
{
    int split = 0;

    if (clip->min_y_fixed > edge->y0) {
        uint32_t t = divide_fraction((uint32_t)sub32(clip->min_y_fixed, edge->y0),
                                     (uint32_t)sub32(edge->y1, edge->y0)) >> 1;

        edge->v0 = add32(edge->v0, scaled_difference(sub32(edge->v1, edge->v0), t));
        edge->u0 = add32(edge->u0, scaled_difference(sub32(edge->u1, edge->u0), t));
        edge->x0 = add32(edge->x0, scaled_difference(sub32(edge->x1, edge->x0), t));
        edge->y0 = clip->min_y_fixed;
    }
    if (clip->max_y_fixed < edge->y1) {
        uint32_t t = divide_fraction((uint32_t)sub32(edge->y1, clip->max_y_fixed),
                                     (uint32_t)sub32(edge->y1, edge->y0)) >> 1;

        edge->v1 = sub32(edge->v1, scaled_difference(sub32(edge->v1, edge->v0), t));
        edge->u1 = sub32(edge->u1, scaled_difference(sub32(edge->u1, edge->u0), t));
        edge->x1 = sub32(edge->x1, scaled_difference(sub32(edge->x1, edge->x0), t));
        edge->y1 = clip->max_y_fixed;
    }
    if (edge->x0 > clip->max_x_fixed) {
        if (!(clip->max_x_fixed > edge->x1)) {
            slide_to_clip(setup, clip, &edge->x1, &edge->u1, &edge->v1);
        } else {
            uint32_t t = divide_fraction((uint32_t)sub32(clip->max_x_fixed, edge->x1),
                                         (uint32_t)sub32(edge->x0, edge->x1)) >> 1;

            split = 1;
            *saved = *edge;
            edge->u1 = sub32(edge->u1, scaled_difference(sub32(edge->u1, edge->u0), t));
            edge->v1 = sub32(edge->v1, scaled_difference(sub32(edge->v1, edge->v0), t));
            edge->y1 = sub32(edge->y1, scaled_difference(sub32(edge->y1, edge->y0), t));
            edge->x1 = clip->max_x_fixed;
        }
        slide_to_clip(setup, clip, &edge->x0, &edge->u0, &edge->v0);
    }
    if (edge->x1 > clip->max_x_fixed) {
        uint32_t beyond = (uint32_t)sub32(edge->x1, clip->max_x_fixed);
        uint32_t width = (uint32_t)sub32(edge->x1, edge->x0);
        uint32_t t = (beyond == width ? 0xFFFFFFFFu : divide_fraction(beyond, width)) >> 1;

        split = 1;
        *saved = *edge;
        edge->u1 = sub32(edge->u1, scaled_difference(sub32(edge->u1, edge->u0), t));
        edge->v1 = sub32(edge->v1, scaled_difference(sub32(edge->v1, edge->v0), t));
        edge->y1 = sub32(edge->y1, scaled_difference(sub32(edge->y1, edge->y0), t));
        edge->x1 = clip->max_x_fixed;
    }
    return split;
}

/**
 * @brief Découpe d'un bord gauche (0x005D78A0), comme clip_textured_edge sans coordonnées de texture.
 * @param clip Découpe.
 * @param edge Bord, découpé sur place.
 * @param saved Reçoit la fin d'origine du bord coupé.
 * @return 1 si le bord est coupé à droite, 0 sinon.
 */
static int clip_plain_edge(const TexturedClip *clip, EdgeInput *edge, EdgeInput *saved)
{
    int split = 0;

    if (clip->min_y_fixed > edge->y0) {
        uint32_t t = divide_fraction((uint32_t)sub32(clip->min_y_fixed, edge->y0),
                                     (uint32_t)sub32(edge->y1, edge->y0)) >> 1;

        edge->x0 = add32(edge->x0, scaled_difference(sub32(edge->x1, edge->x0), t));
        edge->y0 = clip->min_y_fixed;
    }
    if (clip->max_y_fixed < edge->y1) {
        uint32_t t = divide_fraction((uint32_t)sub32(edge->y1, clip->max_y_fixed),
                                     (uint32_t)sub32(edge->y1, edge->y0)) >> 1;

        edge->x1 = sub32(edge->x1, scaled_difference(sub32(edge->x1, edge->x0), t));
        edge->y1 = clip->max_y_fixed;
    }
    if (edge->x0 > clip->max_x_fixed) {
        if (!(clip->max_x_fixed > edge->x1)) {
            edge->x1 = clip->max_x_fixed;
        } else {
            uint32_t t = divide_fraction((uint32_t)sub32(clip->max_x_fixed, edge->x1),
                                         (uint32_t)sub32(edge->x0, edge->x1)) >> 1;

            split = 1;
            *saved = *edge;
            edge->y1 = sub32(edge->y1, scaled_difference(sub32(edge->y1, edge->y0), t));
            edge->x1 = clip->max_x_fixed;
        }
        edge->x0 = clip->max_x_fixed;
    }
    if (edge->x1 > clip->max_x_fixed) {
        uint32_t beyond = (uint32_t)sub32(edge->x1, clip->max_x_fixed);
        uint32_t width = (uint32_t)sub32(edge->x1, edge->x0);
        uint32_t t = (beyond == width ? 0xFFFFFFFFu : divide_fraction(beyond, width)) >> 1;

        split = 1;
        *saved = *edge;
        edge->y1 = sub32(edge->y1, scaled_difference(sub32(edge->y1, edge->y0), t));
        edge->x1 = clip->max_x_fixed;
    }
    return split;
}

/**
 * @brief Bord droit découpé (0x005D7270) : une ou deux portions, la seconde collée à la découpe.
 * @param setup Gradients du triangle.
 * @param clip Découpe.
 * @param edge Bord, découpé sur place.
 * @param rows Reçoit les lignes.
 */
static void walk_textured_clipped(const TexturedSetup *setup, const TexturedClip *clip, EdgeInput *edge,
                                  TexturedRows *rows)
{
    EdgeInput saved;
    TexturedRow *next = rows->rows;
    int32_t count;
    int split;

    if (!(clip->min_y_fixed < edge->y1) || !(clip->max_y_fixed > edge->y0)) {
        rows->count = 0;
        return;
    }
    split = clip_textured_edge(setup, clip, edge, &saved);
    count = (edge->y1 >> 8) - (edge->y0 >> 8);
    rows->count = count;
    if (count != 0) {
        EdgeSlopes slopes = textured_slopes(edge);

        next += emit_textured_rows(setup, &slopes, count, next);
    }
    if (!split) {
        return;
    }
    edge->x0 = edge->x1;
    edge->y0 = edge->y1;
    edge->u0 = edge->u1;
    edge->v0 = edge->v1;
    edge->x1 = saved.x1;
    edge->y1 = saved.y1;
    edge->u1 = saved.u1;
    edge->v1 = saved.v1;
    if (edge->x1 > clip->max_x_fixed) {
        slide_to_clip(setup, clip, &edge->x1, &edge->u1, &edge->v1);
    }
    count = (edge->y1 >> 8) - (edge->y0 >> 8);
    if (count != 0) {
        EdgeSlopes slopes = textured_slopes(edge);

        rows->count = add32(rows->count, count);
        emit_textured_rows(setup, &slopes, count, next);
    }
}

/**
 * @brief Bord gauche découpé (0x005D7380) : une ou deux portions, ramenées à la première colonne visible.
 * @param clip Découpe.
 * @param edge Bord, découpé sur place.
 * @param rows Reçoit les lignes.
 */
static void walk_plain_clipped(const TexturedClip *clip, EdgeInput *edge, PlainRows *rows)
{
    EdgeInput saved;
    int32_t *next = rows->x;
    int32_t count;
    int split;

    if (!(clip->min_y_fixed < edge->y1)) {
        rows->count = 0;
        rows->first_row = clip->min_y;
        return;
    }
    if (!(clip->max_y_fixed > edge->y0)) {
        rows->count = 0;
        rows->first_row = clip->end_y;
        return;
    }
    split = clip_plain_edge(clip, edge, &saved);
    rows->first_row = edge->y0 >> 8;
    count = (edge->y1 >> 8) - rows->first_row;
    rows->count = count;
    if (count != 0) {
        EdgeSlopes slopes = plain_slopes(edge);

        next += emit_plain_rows(&slopes, count, next, 1, clip->min_x);
    }
    if (!split) {
        return;
    }
    edge->x0 = edge->x1;
    edge->y0 = edge->y1;
    edge->x1 = saved.x1;
    edge->y1 = saved.y1;
    if (edge->x1 > clip->max_x_fixed) {
        edge->x1 = clip->max_x_fixed;
    }
    count = (edge->y1 >> 8) - (edge->y0 >> 8);
    if (count != 0) {
        EdgeSlopes slopes = plain_slopes(edge);

        rows->count = add32(rows->count, count);
        emit_plain_rows(&slopes, count, next, 1, clip->min_x);
    }
}

/**
 * @brief Lignes texturées (0x00455AD8, opaques ; 0x004559F0, mélangées) : de la colonne du bord droit
 *        (exclue) vers la gauche jusqu'à celle du bord gauche (comprise). u et v avancent ensemble dans un
 *        mot de 32 bits : la retenue de v passe dans la fraction de u, comme dans l'original. Mélangé,
 *        l'écran prend blend[texel × 256 + couleur à l'écran].
 * @param setup Gradients du triangle.
 * @param cursor Position dans les lignes des bords, avancée.
 * @param count Nombre de lignes.
 * @param pitch Longueur d'une ligne de l'image, en octets.
 */
static void draw_spans(const TexturedSetup *setup, SpanCursor *cursor, int32_t count, int32_t pitch)
{
    if (count <= 0) {
        return;
    }
    do {
        int32_t left = *cursor->plain;
        const TexturedRow *right = cursor->textured;
        int32_t width = sub32(right->x, left);

        if (width >= 0) {
            uint8_t *pixel = cursor->row + left + width;
            uint32_t walker = ((uint32_t)right->u << 16) | (((uint32_t)right->v >> 8) & 0xFFFFu);
            uint32_t column = ((uint32_t)right->u >> 16) & 0xFFu;
            uint32_t line = ((uint32_t)right->v >> 16) & 0xFFu;

            while (width-- > 0) {
                uint64_t sum = (uint64_t)walker + setup->span_step;

                uint8_t texel = setup->page[(line << 8) | column];

                --pixel;
                *pixel = setup->blend != NULL ? setup->blend[((uint32_t)texel << 8) | *pixel] : texel;
                walker = (uint32_t)sum;
                line = (walker >> 8) & 0xFFu;
                column = (column + setup->span_step_u_integer + (uint32_t)(sum >> 32)) & 0xFFu;
            }
        }
        cursor->row += pitch;
        ++cursor->plain;
        ++cursor->textured;
    } while (--count > 0);
}

/**
 * @brief Échange deux indices de sommet.
 * @param a Premier indice.
 * @param b Second indice.
 */
static void swap_index(int *a, int *b)
{
    int keep = *a;

    *a = *b;
    *b = keep;
}

/**
 * @brief Triangle texturé, opaque ou mélangé (0x00452930 et 0x00450090, identiques hors des lignes).
 * @param target Image et découpe.
 * @param xy Sommets (x, y en 256e de pixel).
 * @param uv Coordonnées de texture des sommets.
 * @param texture_page Page de texture.
 * @param blend_table Table de mélange, ou NULL pour un triangle opaque.
 */
static void draw_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], const int32_t uv[6],
                          const uint8_t *texture_page, const uint8_t *blend_table)
{
    TexturedClip clip;
    TexturedSetup setup;
    SpanCursor cursor;
    EdgeInput edge;
    int32_t vertex[12];
    int32_t min_x;
    int32_t max_x;
    int32_t middle_span;
    int a = 0;
    int b = 1;
    int c = 2;
    int inside;

    clip.min_y_fixed = shl32(target->clip_min_y, 8);
    clip.max_x_fixed = shl32(target->clip_max_x + 1, 8);
    clip.max_y_fixed = shl32(target->clip_max_y + 1, 8);
    clip.min_x = target->clip_min_x;
    clip.min_y = target->clip_min_y;
    clip.end_y = target->clip_max_y + 1;

    if (xy[0] > xy[2]) {
        max_x = xy[0];
        min_x = xy[2];
    } else {
        max_x = xy[2];
        min_x = xy[0];
    }
    if (xy[4] > max_x) {
        max_x = xy[4];
    } else if (min_x > xy[4]) {
        min_x = xy[4];
    }

    /* Tri de haut en bas, dans l'ordre exact de l'original (égalités comprises). */
    if (xy[5] < xy[1]) {
        swap_index(&a, &c);
    }
    if (xy[a * 2 + 1] > xy[3]) {
        b = a;
        a = 1;
    } else if (xy[c * 2 + 1] < xy[3]) {
        b = c;
        c = 1;
    }

    inside = (sub32(clip.max_y_fixed, xy[c * 2 + 1]) | sub32(clip.max_x_fixed, max_x) |
              sub32(xy[a * 2 + 1], clip.min_y_fixed) | sub32(min_x, shl32(target->clip_min_x, 8))) >= 0;
    if (!inside && (sub32(clip.max_x_fixed, min_x) | sub32(clip.max_y_fixed, xy[a * 2 + 1]) |
                    sub32(xy[c * 2 + 1], clip.min_y_fixed) | sub32(max_x, shl32(target->clip_min_x, 8))) < 0) {
        return;
    }

    vertex[0] = xy[a * 2];
    vertex[1] = xy[a * 2 + 1];
    vertex[2] = xy[b * 2];
    vertex[3] = xy[b * 2 + 1];
    vertex[4] = xy[c * 2];
    vertex[5] = xy[c * 2 + 1];
    vertex[6] = uv[a * 2];
    vertex[7] = uv[a * 2 + 1];
    vertex[8] = uv[b * 2];
    vertex[9] = uv[b * 2 + 1];
    vertex[10] = uv[c * 2];
    vertex[11] = uv[c * 2 + 1];
    middle_span = prepare_setup(&setup, vertex, texture_page);
    setup.blend = blend_table != NULL ? blend_table - ((uintptr_t)blend_table & 0xFFFFu) : NULL;

    if (middle_span > 0) {
        /* Bord long à droite : a vers b puis b vers c à gauche. */
        edge.x0 = vertex[0];
        edge.y0 = vertex[1];
        edge.x1 = vertex[2];
        edge.y1 = vertex[3];
        if (inside) {
            walk_plain(&edge, &s_plain_rows);
        } else {
            walk_plain_clipped(&clip, &edge, &s_plain_rows);
            edge.x0 = vertex[0];
            edge.y0 = vertex[1];
        }
        edge.x1 = vertex[4];
        edge.y1 = vertex[5];
        edge.u0 = vertex[6];
        edge.v0 = vertex[7];
        edge.u1 = vertex[10];
        edge.v1 = vertex[11];
        if (inside) {
            walk_textured(&setup, &edge, &s_textured_rows);
        } else {
            walk_textured_clipped(&setup, &clip, &edge, &s_textured_rows);
        }
        cursor.row = target->pixels + (ptrdiff_t)s_plain_rows.first_row * target->pitch;
        cursor.plain = s_plain_rows.x;
        cursor.textured = s_textured_rows.rows;
        draw_spans(&setup, &cursor, s_plain_rows.count, target->pitch);

        edge.x0 = vertex[2];
        edge.y0 = vertex[3];
        if (inside) {
            walk_plain(&edge, &s_plain_rows);
        } else {
            edge.x1 = vertex[4];
            edge.y1 = vertex[5];
            walk_plain_clipped(&clip, &edge, &s_plain_rows);
        }
        cursor.plain = s_plain_rows.x;
        draw_spans(&setup, &cursor, s_plain_rows.count, target->pitch);
    } else {
        /* Bord long à gauche : a vers b puis b vers c à droite. */
        edge.x0 = vertex[0];
        edge.y0 = vertex[1];
        edge.x1 = vertex[2];
        edge.y1 = vertex[3];
        edge.u0 = vertex[6];
        edge.v0 = vertex[7];
        edge.u1 = vertex[8];
        edge.v1 = vertex[9];
        if (inside) {
            walk_textured(&setup, &edge, &s_textured_rows);
        } else {
            walk_textured_clipped(&setup, &clip, &edge, &s_textured_rows);
            edge.x0 = vertex[0];
            edge.y0 = vertex[1];
        }
        edge.x1 = vertex[4];
        edge.y1 = vertex[5];
        if (inside) {
            walk_plain(&edge, &s_plain_rows);
        } else {
            walk_plain_clipped(&clip, &edge, &s_plain_rows);
        }
        cursor.row = target->pixels + (ptrdiff_t)s_plain_rows.first_row * target->pitch;
        cursor.plain = s_plain_rows.x;
        cursor.textured = s_textured_rows.rows;
        draw_spans(&setup, &cursor, s_textured_rows.count, target->pitch);

        edge.x0 = vertex[2];
        edge.y0 = vertex[3];
        edge.x1 = vertex[4];
        edge.y1 = vertex[5];
        edge.u0 = vertex[8];
        edge.v0 = vertex[9];
        edge.u1 = vertex[10];
        edge.v1 = vertex[11];
        if (inside) {
            walk_textured(&setup, &edge, &s_textured_rows);
        } else {
            walk_textured_clipped(&setup, &clip, &edge, &s_textured_rows);
        }
        cursor.textured = s_textured_rows.rows;
        draw_spans(&setup, &cursor, s_textured_rows.count, target->pitch);
    }
}

/**
 * @brief Trace un triangle texturé opaque (commande de type 17).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param uv Coordonnées de texture des sommets, en 256e de texel : u0, v0, u1, v1, u2, v2.
 * @param texture_page Page de texture de 256 × 256 octets ; seuls les 16 bits hauts de l'adresse
 * comptent (pages alignées sur 64 Ko).
 * @note Origine : 0x00452930. La texture s'applique linéairement à l'écran ; chaque ligne est
 * tracée de droite à gauche depuis le bord droit, la colonne de celui-ci exclue.
 */
void ft_render_draw_textured_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], const int32_t uv[6],
                                      const uint8_t *texture_page)
{
    draw_triangle(target, xy, uv, texture_page, NULL);
}

/**
 * @brief Trace un triangle texturé translucide (commande de type 18).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param uv Coordonnées de texture des sommets, en 256e de texel : u0, v0, u1, v1, u2, v2.
 * @param texture_page Page de texture (seuls les 16 bits hauts de l'adresse comptent).
 * @param blend_table Table de mélange de 64 Ko (seuls les 16 bits hauts de l'adresse comptent) :
 * l'écran prend blend_table[texel × 256 + couleur à l'écran].
 * @note Origine : 0x00450090. Mêmes bords et mêmes pixels que le type 17.
 */
void ft_render_draw_blended_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], const int32_t uv[6],
                                     const uint8_t *texture_page, const uint8_t *blend_table)
{
    draw_triangle(target, xy, uv, texture_page, blend_table);
}

/**
 * @brief Trace un triangle texturé opaque à coordonnées sur 14 bits (commande de type 22).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param uv Coordonnées de texture des sommets ; seuls leurs 14 bits bas comptent, en 64e de texel.
 * @param texture_page Page de texture (seuls les 16 bits hauts de l'adresse comptent).
 * @note Origine : 0x00452180. Comme le type 17 avec (uv & 0x3FFF) << 2.
 */
void ft_render_draw_masked_textured_triangle(const FtRenderFlatTarget *target, const int32_t xy[6],
                                             const int32_t uv[6], const uint8_t *texture_page)
{
    int32_t scaled[6];
    int k;

    for (k = 0; k < 6; ++k) {
        scaled[k] = (uv[k] & 0x3FFF) << 2;
    }
    draw_triangle(target, xy, scaled, texture_page, NULL);
}

/**
 * @brief Trace un sprite tourné et mis à l'échelle (commande de type 7) : deux triangles de type 18.
 * @param target Image et rectangle de découpe.
 * @param half_delta Demi-largeur et demi-hauteur du sprite, avant la matrice.
 * @param texture_rectangle Bords du sprite dans la page : gauche, haut, droite, bas (256e de texel).
 * @param matrix Matrice 2 × 2 en virgule fixe 16 bits (m0, m1, m2, m3).
 * @param center_x_fixed8 Centre à l'écran, abscisse en 256e de pixel.
 * @param center_y_fixed8 Centre à l'écran, ordonnée en 256e de pixel.
 * @param texture_page Page de texture.
 * @param blend_table Table de mélange.
 * @note Origine : 0x00455778. Coin haut gauche : centre − demi-tailles × matrice ; les autres coins
 * ajoutent la largeur (u) et la hauteur (v) de la texture passées par la matrice.
 */
void ft_render_draw_sprite_quad(const FtRenderFlatTarget *target, const int32_t half_delta[2],
                                const int32_t texture_rectangle[4], const int32_t matrix[4], int32_t center_x_fixed8,
                                int32_t center_y_fixed8, const uint8_t *texture_page, const uint8_t *blend_table)
{
    int32_t left = texture_rectangle[0];
    int32_t top = texture_rectangle[1];
    int32_t right = texture_rectangle[2];
    int32_t bottom = texture_rectangle[3];
    int32_t width = sub32(right, left);
    int32_t height = sub32(bottom, top);
    int32_t corner_x[4];
    int32_t corner_y[4];
    int32_t xy[6];
    int32_t uv[6];
    int k;

    /* Coins : 0 haut gauche, 1 haut droit, 2 bas gauche, 3 bas droit (0x00455778). */
    corner_x[0] = add32(mul_shift16(sub32(0, half_delta[0]), matrix[0]), mul_shift16(sub32(0, half_delta[1]), matrix[2]));
    corner_y[0] = add32(mul_shift16(sub32(0, half_delta[0]), matrix[1]), mul_shift16(sub32(0, half_delta[1]), matrix[3]));
    corner_x[1] = add32(mul_shift16(matrix[0], width), corner_x[0]);
    corner_y[1] = add32(mul_shift16(matrix[1], width), corner_y[0]);
    corner_x[2] = add32(mul_shift16(matrix[2], height), corner_x[0]);
    corner_y[2] = add32(mul_shift16(matrix[3], height), corner_y[0]);
    corner_x[3] = add32(corner_x[2], mul_shift16(matrix[0], width));
    corner_y[3] = add32(corner_y[2], mul_shift16(matrix[1], width));
    for (k = 0; k < 4; ++k) {
        corner_x[k] = add32(corner_x[k], center_x_fixed8);
        corner_y[k] = add32(corner_y[k], center_y_fixed8);
    }

    /* Haut gauche, haut droit, bas gauche. */
    xy[0] = corner_x[0];
    xy[1] = corner_y[0];
    xy[2] = corner_x[1];
    xy[3] = corner_y[1];
    xy[4] = corner_x[2];
    xy[5] = corner_y[2];
    uv[0] = left;
    uv[1] = top;
    uv[2] = right;
    uv[3] = top;
    uv[4] = left;
    uv[5] = bottom;
    draw_triangle(target, xy, uv, texture_page, blend_table);

    /* Haut droit, bas gauche, bas droit. */
    xy[0] = corner_x[1];
    xy[1] = corner_y[1];
    xy[2] = corner_x[2];
    xy[3] = corner_y[2];
    xy[4] = corner_x[3];
    xy[5] = corner_y[3];
    uv[0] = right;
    uv[1] = top;
    uv[2] = left;
    uv[3] = bottom;
    uv[4] = right;
    uv[5] = bottom;
    draw_triangle(target, xy, uv, texture_page, blend_table);
}

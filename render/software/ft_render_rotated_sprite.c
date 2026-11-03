/**
 * @file ft_render_rotated_sprite.c
 * @brief Sprite tourné ou mis à l'échelle en C, à l'identique de la chaîne d'origine.
 *
 * Origine (FUN_WIN.EXE) : noyau 0x00468DA0 (coins du sprite, deux triangles), tracé des triangles
 * 0x0045CB80 et sa version découpée 0x0045D2A0, pente 0x0045D8D0, noyaux d'arête 0x005D7A80-
 * 0x005D8597 et noyaux de ligne 0x0046804C-0x004680FC. Toute l'arithmétique est celle de
 * l'original : virgule fixe sur 32 bits qui déborde en boucle, produits pris sur 64 bits. Vérifié
 * contre l'assembleur d'origine par tests/units/rotated_sprite_test.c.
 *
 * Un triangle est tracé ligne par ligne. Ses trois arêtes sont d'abord parcourues : pour chaque
 * ligne, abscisse de l'arête et coordonnées (u, v) dans la page de texture. Côté droit, les
 * coordonnées gardent une fraction (et un léger tramage selon la fraction de l'abscisse) ; côté
 * gauche, elles sont arrondies au texel. Chaque ligne est ensuite remplie de droite à gauche en
 * avançant (u, v) d'un pas constant par pixel ; le pixel de l'arête gauche prend le texel de
 * l'arête. Chaque pixel passe par la table de mélange : pixel = table[texel × 256 + pixel].
 */
#include "render/software/ft_render_sprite.h"

#include <stddef.h>

/** Lignes d'un tampon d'arête (0x20D8 octets alloués par l'original). */
#define EDGE_ROW_CAPACITY 700

/** Une arête : extrémités en 256e de pixel et coordonnées de texture en 256e de texel. */
typedef struct Edge {
    int32_t x0, y0, x1, y1;
    int32_t u0, v0, u1, v1;
} Edge;

/** Une ligne d'une arête (même disposition que l'original : v, u, x). */
typedef struct EdgeRow {
    int32_t v;
    int32_t u;
    int32_t x;
} EdgeRow;

/** Arête parcourue ligne par ligne. */
typedef struct EdgeBuffer {
    int32_t first_row;
    int32_t row_count;
    EdgeRow rows[EDGE_ROW_CAPACITY];
} EdgeBuffer;

/** Avance d'une arête d'une ligne à la suivante, en 65536e. */
typedef struct EdgeStepper {
    int32_t u, v, x;
    int32_t u_step, v_step, x_step;
} EdgeStepper;

/** Triangle à tracer : sommets, coordonnées de texture, page et table de mélange. */
typedef struct Triangle {
    int32_t x[3], y[3];
    int32_t u[3], v[3];
    const uint8_t *page;
    const uint8_t *table;
} Triangle;

/** Image et découpe (bornes en pixels et en 256e de pixel). */
typedef struct Viewport {
    uint8_t *pixels;
    int32_t pitch;
    int32_t left, top, bottom;
    int32_t left_f8, top_f8, right_f8, bottom_f8;
} Viewport;

/** État partagé du triangle en cours (variables globales dans l'original). */
typedef struct Raster {
    Triangle t;           /**< Sommets triés de haut en bas. */
    int32_t min_x, max_x;
    int32_t u_per_x;      /**< Variation de u par 256e de pixel, en 65536e (0x004BAD9C). */
    int32_t v_per_x;      /**< Variation de v (0x004BADA0). */
    int32_t dither_u[8];  /**< Tramage de u selon la fraction de l'abscisse (0x004BADAC). */
    int32_t dither_v[8];  /**< Tramage de v (0x004BADCC). */
    uint32_t span_step;   /**< Pas de remplissage : u (16 bits hauts), v (16 bits bas). */
    uint8_t span_carry;   /**< Partie entière du pas de u. */
} Raster;

/* Les trois tampons gardent leur contenu d'un triangle à l'autre, comme dans l'original. */
static EdgeBuffer s_upper_edge;
static EdgeBuffer s_long_edge;
static EdgeBuffer s_lower_edge;

/**
 * @brief Addition sur 32 bits qui déborde en boucle (comme le processeur, sans comportement indéfini).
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
 * @brief Décalage à gauche sur 32 bits qui déborde en boucle.
 * @param a Valeur décalée.
 * @param n Nombre de bits.
 * @return a << n, modulo 2^32.
 */
static int32_t shl32(int32_t a, int n) { return (int32_t)((uint32_t)a << n); }

/**
 * @brief Mot haut du produit sur 64 bits (imul, résultat dans EDX).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return Les 32 bits hauts de a × b.
 */
static int32_t mul_high32(int32_t a, int32_t b)
{
    return (int32_t)(uint32_t)((uint64_t)((int64_t)a * b) >> 32);
}

/**
 * @brief Bits 16 à 47 du produit (imul puis mov ax, dx ; rol eax, 16).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return Les bits 16 à 47 de a × b.
 */
static int32_t mul_middle32(int32_t a, int32_t b)
{
    return (int32_t)(uint32_t)((uint64_t)((int64_t)a * b) >> 16);
}

/**
 * @brief Division signée sur 64 bits gardée sur 32 bits (idiv ; l'original s'arrête si elle déborde).
 * @param dividend Dividende.
 * @param divisor Diviseur.
 * @return Le quotient, modulo 2^32.
 */
static int32_t divide64(int64_t dividend, int32_t divisor)
{
    if (divisor == -1) {
        return (int32_t)(0u - (uint32_t)(uint64_t)dividend);
    }
    return (int32_t)(uint32_t)(uint64_t)(dividend / divisor);
}

/**
 * @brief Fraction numerator / denominator sur 31 bits (div non signée, puis shr 1).
 * @param numerator Numérateur.
 * @param denominator Dénominateur.
 * @return La fraction, 2^31 valant 1.
 */
static uint32_t ratio31(uint32_t numerator, uint32_t denominator)
{
    return (uint32_t)(((uint64_t)numerator << 32) / denominator) >> 1;
}

/**
 * @brief Ligne d'un tampon d'arête (lignes hors tampon : écrites nulle part, lues à zéro).
 * @param buffer Tampon d'arête.
 * @param row Rang de la ligne.
 * @return La ligne, ou une ligne de rebut hors du tampon.
 */
static EdgeRow *edge_row(EdgeBuffer *buffer, int64_t row)
{
    static EdgeRow s_outside;

    if (row < 0 || row >= EDGE_ROW_CAPACITY) {
        s_outside.u = s_outside.v = s_outside.x = 0;
        return &s_outside;
    }
    return &buffer->rows[row];
}

/**
 * @brief Gradients du triangle selon x et tramage (0x005D7A80).
 * @param r État du tracé, qui reçoit les gradients.
 */
static void begin_triangle(Raster *r)
{
    const Triangle *t = &r->t;
    int32_t dy1 = sub32(t->y[1], t->y[0]);
    int32_t dy2 = sub32(t->y[2], t->y[0]);
    uint32_t ratio;
    int32_t long_x;
    int32_t long_u;
    int32_t long_v;
    int32_t width;
    int32_t step;
    int k;

    /* Fraction de l'arête longue à la hauteur du sommet du milieu (y1 - y0) / (y2 - y0). */
    if (dy2 == dy1) {
        ratio = 0x7FFFFFFFu;
    } else {
        ratio = ratio31((uint32_t)dy1, dy2 == 0 ? 1u : (uint32_t)dy2);
    }
    long_x = mul_high32(shl32(sub32(t->x[2], t->x[0]), 1), (int32_t)ratio);
    long_u = mul_high32(shl32(sub32(t->u[2], t->u[0]), 1), (int32_t)ratio);
    long_v = mul_high32(shl32(sub32(t->v[2], t->v[0]), 1), (int32_t)ratio);
    /* Largeur du triangle à cette hauteur, jamais plus petite que 4/256 de pixel. */
    width = sub32(long_x, sub32(t->x[1], t->x[0]));
    if (width >= -2 && width <= 2) {
        width = width < 0 ? -4 : 4;
    }
    r->u_per_x = divide64((int64_t)add32(sub32(long_u, t->u[1]), t->u[0]) * 65536, width);
    r->v_per_x = divide64((int64_t)add32(sub32(long_v, t->v[1]), t->v[0]) * 65536, width);
    step = (int32_t)(0u - (uint32_t)r->u_per_x) >> 3;
    for (k = 0; k < 8; ++k) {
        r->dither_u[k] = mul32(step, k);
    }
    step = (int32_t)(0u - (uint32_t)r->v_per_x) >> 3;
    for (k = 0; k < 8; ++k) {
        r->dither_v[k] = mul32(step, k);
    }
}

/**
 * @brief Pas de remplissage des lignes (0x0046804C).
 * @param r État du tracé, qui reçoit le pas.
 */
static void configure_spans(Raster *r)
{
    uint32_t minus_u = 0u - (uint32_t)r->u_per_x;
    uint32_t minus_v = 0u - (uint32_t)r->v_per_x;

    r->span_step = (minus_u << 16) | ((minus_v >> 8) & 0xFFFFu);
    r->span_carry = (uint8_t)(minus_u >> 16);
}

/**
 * @brief Remplit des pixels de droite à gauche, en finissant en destination[0] (0x004680C7). La coordonnée u
 *        entière est dans l'octet bas de column, sa fraction dans les 8 bits hauts de accumulator ; v entière
 *        dans les bits 8 à 15 de accumulator.
 * @param r État du tracé.
 * @param destination Pixel de gauche de la ligne.
 * @param count Nombre de pixels.
 * @param accumulator Coordonnées de texture de départ (voir ci-dessus).
 * @param column Partie entière de u.
 */
static void fill_span(const Raster *r, uint8_t *destination, int32_t count, uint32_t accumulator,
                      uint8_t column)
{
    const uint8_t *page = r->t.page;
    const uint8_t *table = r->t.table;
    int32_t index;

    for (index = count - 1; index >= 0; --index) {
        uint32_t previous = accumulator;
        uint8_t texel;

        accumulator += r->span_step;
        column = (uint8_t)(column + r->span_carry + (accumulator < previous ? 1 : 0));
        texel = page[((accumulator & 0xFF00u)) | column];
        destination[index] = table[((uint32_t)texel << 8) | destination[index]];
    }
}

/**
 * @brief Ligne qui part de l'arête droite, sans pixel d'arête gauche (0x004680C7).
 * @param r État du tracé.
 * @param destination Pixel de gauche de la ligne.
 * @param count Nombre de pixels.
 * @param sample Ligne de l'arête droite.
 */
static void draw_span(const Raster *r, uint8_t *destination, int32_t count, const EdgeRow *sample)
{
    uint32_t accumulator = ((uint32_t)sample->v & 0xFFFFu) + ((uint32_t)sample->u << 24);

    if (count > 0) {
        fill_span(r, destination, count, accumulator, (uint8_t)(sample->u >> 8));
    }
}

/**
 * @brief Ligne entre l'arête gauche et l'arête droite (0x00468072).
 * @param r État du tracé.
 * @param destination Pixel de gauche de la ligne.
 * @param count Nombre de pixels.
 * @param sample Ligne de l'arête droite.
 * @param blend Ligne de l'arête gauche.
 */
static void draw_blended_span(const Raster *r, uint8_t *destination, int32_t count, const EdgeRow *sample,
                              const EdgeRow *blend)
{
    uint32_t accumulator = ((uint32_t)sample->v & 0xFFFFu) + ((uint32_t)sample->u << 24);
    /* Le texel de l'arête gauche est lu avant la ligne : coordonnées entières de l'arête. */
    uint8_t edge_texel = r->t.page[(((uint32_t)blend->v & 0xFFu) << 8) | ((uint32_t)blend->u & 0xFFu)];

    if (count > 0) {
        fill_span(r, destination, count, accumulator, (uint8_t)(sample->u >> 8));
    }
    if (count >= 0) {
        destination[-1] = r->t.table[((uint32_t)edge_texel << 8) | destination[-1]];
    }
}

/**
 * @brief Avance d'une arête : pas par ligne et départ au centre de la première ligne (0x005D84D0).
 * @param e Arête.
 * @return Le pas et le départ de l'arête.
 */
static EdgeStepper prepare_edge(const Edge *e)
{
    EdgeStepper s;
    uint32_t rows = (uint32_t)sub32(e->y1, e->y0);
    int32_t du = sub32(e->u1, e->u0);
    int32_t dv = sub32(e->v1, e->v0);
    int32_t fraction;

    /* Arêtes très courtes : le pas est divisé par une hauteur minimale. */
    if (rows <= 64u) {
        int32_t dx = sub32(e->x1, e->x0);
        uint32_t span = dx > 0 ? (uint32_t)dx : 0u - (uint32_t)dx;

        if (span <= 0x10000u) {
            rows = 65u;
        } else if (rows <= 3u) {
            rows = 3u;
        }
    }
    /* Pour u et v, l'original ne prolonge que le signe au-dessus du mot décalé de 16 bits. */
    s.v_step = divide64((int64_t)(((uint64_t)(uint32_t)(dv >> 31) << 32) | (uint32_t)shl32(dv, 16)),
                        (int32_t)rows);
    s.u_step = divide64((int64_t)(((uint64_t)(uint32_t)(du >> 31) << 32) | (uint32_t)shl32(du, 16)),
                        (int32_t)rows);
    s.x_step = divide64((int64_t)sub32(e->x1, e->x0) * 65536, (int32_t)rows);
    fraction = 0x100 - (e->y0 & 0xFF);
    s.u = add32(mul32(fraction, s.u_step) >> 8, shl32(e->u0, 8));
    s.v = add32(mul32(fraction, s.v_step) >> 8, shl32(e->v0, 8));
    s.x = add32(mul32(fraction, s.x_step >> 8), shl32(e->x0, 8));
    return s;
}

/**
 * @brief Écrit les lignes d'une arête : côté droit (sampled, 0x005D8220) avec fraction et tramage, côté
 *        gauche (0x005D81E0) arrondi au texel.
 * @param r État du tracé.
 * @param buffer Tampon d'arête.
 * @param first Première ligne écrite.
 * @param count Nombre de lignes.
 * @param s Avance de l'arête, mise à jour.
 * @param sampled Non nul pour le côté droit.
 * @return L'indice de la ligne qui suit.
 */
static int64_t step_edge_rows(const Raster *r, EdgeBuffer *buffer, int64_t first, int32_t count,
                              EdgeStepper *s, int sampled)
{
    int64_t row = first;
    /* Le côté gauche compte sur 16 bits (dec cx) ; les deux font au moins une ligne. */
    int64_t remaining = sampled ? count : (int16_t)(uint16_t)((uint32_t)count & 0xFFFFu);

    do {
        EdgeRow *out = edge_row(buffer, row);

        if (sampled) {
            int k = (int)(((uint32_t)s->x >> 13) & 7u);

            out->u = add32(r->dither_u[k], s->u) >> 8;
            out->v = add32(r->dither_v[k], s->v) >> 8;
        } else {
            out->u = s->u >> 16;
            out->v = s->v >> 16;
        }
        out->x = s->x >> 16;
        s->u = add32(s->u, s->u_step);
        s->v = add32(s->v, s->v_step);
        s->x = add32(s->x, s->x_step);
        ++row;
    } while (remaining-- > 1);
    return row;
}

/**
 * @brief Arête dans le triangle entièrement visible (0x005D7C00, 0x005D7C40).
 * @param r État du tracé.
 * @param buffer Tampon d'arête rempli.
 * @param e Arête.
 * @param sampled Non nul pour le côté droit.
 */
static void walk_edge(const Raster *r, EdgeBuffer *buffer, const Edge *e, int sampled)
{
    int32_t first = e->y0 >> 8;

    buffer->first_row = first;
    buffer->row_count = sub32(e->y1 >> 8, first);
    if (buffer->row_count != 0) {
        EdgeStepper s = prepare_edge(e);

        step_edge_rows(r, buffer, 0, buffer->row_count, &s, sampled);
    }
}

/**
 * @brief Ramène l'extrémité 1 sur le bord droit en suivant les gradients selon x (0x005D8489).
 * @param r État du tracé.
 * @param view Image et découpe.
 * @param e Arête modifiée.
 */
static void clip_end_to_right(const Raster *r, const Viewport *view, Edge *e)
{
    if (view->right_f8 < e->x1) {
        int32_t beyond = sub32(e->x1, view->right_f8);

        e->u1 = sub32(e->u1, mul_middle32(beyond, r->u_per_x));
        e->v1 = sub32(e->v1, mul_middle32(beyond, r->v_per_x));
        e->x1 = view->right_f8;
    }
}

/**
 * @brief Point de l'arête d'abscisse le bord droit : l'extrémité 1 y est ramenée le long de l'arête.
 * @param e Arête modifiée.
 * @param ratio Part de l'arête retirée, 2^31 valant 1.
 * @param right_f8 Bord droit, en 256e de pixel.
 */
static void move_end_along_edge(Edge *e, uint32_t ratio, int32_t right_f8)
{
    e->u1 = sub32(e->u1, mul_high32(shl32(sub32(e->u1, e->u0), 1), (int32_t)ratio));
    e->v1 = sub32(e->v1, mul_high32(shl32(sub32(e->v1, e->v0), 1), (int32_t)ratio));
    e->y1 = sub32(e->y1, mul_high32(shl32(sub32(e->y1, e->y0), 1), (int32_t)ratio));
    e->x1 = right_f8;
}

/**
 * @brief Découpe une arête en haut, en bas et à droite (0x005D8270).
 * @param r État du tracé.
 * @param view Image et découpe.
 * @param e Arête découpée sur place.
 * @param far_end Reçoit l'extrémité d'origine quand une partie reste à tracer après le bord droit.
 * @return 1 si une partie de l'arête reste à tracer après le bord droit, 0 sinon.
 */
static int clip_edge(const Raster *r, const Viewport *view, Edge *e, Edge *far_end)
{
    int split = 0;

    if (view->top_f8 > e->y0) {
        uint32_t ratio = ratio31((uint32_t)sub32(view->top_f8, e->y0), (uint32_t)sub32(e->y1, e->y0));

        e->v0 = add32(e->v0, mul_high32(shl32(sub32(e->v1, e->v0), 1), (int32_t)ratio));
        e->u0 = add32(e->u0, mul_high32(shl32(sub32(e->u1, e->u0), 1), (int32_t)ratio));
        e->x0 = add32(e->x0, mul_high32(shl32(sub32(e->x1, e->x0), 1), (int32_t)ratio));
        e->y0 = view->top_f8;
    }
    if (view->bottom_f8 < e->y1) {
        uint32_t ratio = ratio31((uint32_t)sub32(e->y1, view->bottom_f8), (uint32_t)sub32(e->y1, e->y0));

        e->v1 = sub32(e->v1, mul_high32(shl32(sub32(e->v1, e->v0), 1), (int32_t)ratio));
        e->u1 = sub32(e->u1, mul_high32(shl32(sub32(e->u1, e->u0), 1), (int32_t)ratio));
        e->x1 = sub32(e->x1, mul_high32(shl32(sub32(e->x1, e->x0), 1), (int32_t)ratio));
        e->y1 = view->bottom_f8;
    }
    if (view->right_f8 < e->x0) {
        int32_t beyond;

        if (view->right_f8 <= e->x1) {
            /* Arête entière au-delà du bord droit : collée au bord. */
            clip_end_to_right(r, view, e);
        } else {
            split = 1;
            *far_end = *e;
            move_end_along_edge(e, ratio31((uint32_t)sub32(view->right_f8, e->x1), (uint32_t)sub32(e->x0, e->x1)),
                                view->right_f8);
        }
        beyond = sub32(e->x0, view->right_f8);
        e->u0 = sub32(e->u0, mul_middle32(beyond, r->u_per_x));
        e->v0 = sub32(e->v0, mul_middle32(beyond, r->v_per_x));
        e->x0 = view->right_f8;
    }
    if (view->right_f8 < e->x1) {
        uint32_t beyond = (uint32_t)sub32(e->x1, view->right_f8);
        uint32_t length = (uint32_t)sub32(e->x1, e->x0);
        uint32_t ratio = beyond == length ? 0x7FFFFFFFu : ratio31(beyond, length);

        split = 1;
        *far_end = *e;
        move_end_along_edge(e, ratio, view->right_f8);
    }
    return split;
}

/**
 * @brief Arête dans un triangle qui déborde de la découpe (0x005D7FA0, 0x005D80C0).
 * @param r État du tracé.
 * @param view Image et découpe.
 * @param buffer Tampon d'arête rempli.
 * @param e Arête, découpée sur place.
 * @param sampled Non nul pour le côté droit.
 */
static void walk_clipped_edge(const Raster *r, const Viewport *view, EdgeBuffer *buffer, Edge *e, int sampled)
{
    Edge far_end;
    int64_t next_row = 0;
    int split;
    int32_t first;
    int32_t count;

    if (!(view->top_f8 < e->y1)) {
        buffer->row_count = 0;
        buffer->first_row = view->top;
        return;
    }
    if (!(view->bottom_f8 > e->y0)) {
        buffer->row_count = 0;
        buffer->first_row = view->bottom;
        return;
    }
    split = clip_edge(r, view, e, &far_end);
    first = e->y0 >> 8;
    buffer->first_row = first;
    buffer->row_count = sub32(e->y1 >> 8, first);
    if (buffer->row_count != 0) {
        EdgeStepper s = prepare_edge(e);

        next_row = step_edge_rows(r, buffer, 0, buffer->row_count, &s, sampled);
    }
    if (!split) {
        return;
    }
    /* Seconde partie : du point sur le bord droit à l'extrémité d'origine. */
    e->x0 = e->x1;
    e->y0 = e->y1;
    e->u0 = e->u1;
    e->v0 = e->v1;
    e->x1 = far_end.x1;
    e->y1 = far_end.y1;
    e->u1 = far_end.u1;
    e->v1 = far_end.v1;
    clip_end_to_right(r, view, e);
    count = sub32(e->y1 >> 8, e->y0 >> 8);
    if (count != 0) {
        EdgeStepper s;

        buffer->row_count = add32(buffer->row_count, count);
        s = prepare_edge(e);
        step_edge_rows(r, buffer, next_row, count, &s, sampled);
    }
}

/**
 * @brief Arête du sommet from au sommet to.
 * @param t Triangle.
 * @param from Sommet de départ.
 * @param to Sommet d'arrivée.
 * @return L'arête.
 */
static Edge make_edge(const Triangle *t, int from, int to)
{
    Edge e;

    e.x0 = t->x[from];
    e.y0 = t->y[from];
    e.x1 = t->x[to];
    e.y1 = t->y[to];
    e.u0 = t->u[from];
    e.v0 = t->v[from];
    e.u1 = t->u[to];
    e.v1 = t->v[to];
    return e;
}

/**
 * @brief Pente d'une arête en 256e de pixel par ligne (0x0045D8D0).
 * @param x0 Abscisse du premier point.
 * @param y0 Ordonnée du premier point.
 * @param x1 Abscisse du second point.
 * @param y1 Ordonnée du second point.
 * @return La pente ; pour une arête horizontale, la plus grande pente du signe de l'écart.
 */
static int32_t edge_slope(int32_t x0, int32_t y0, int32_t x1, int32_t y1)
{
    if (y1 == y0) {
        return x1 < x0 ? (int32_t)0x80010000u : (int32_t)0x7FFF0000u;
    }
    return divide64(shl32(sub32(x0, x1), 8), sub32(y0, y1));
}

/**
 * @brief Première ligne de l'image à remplir.
 * @param view Image.
 * @param row Rang de la ligne.
 * @return Le début de la ligne.
 */
static uint8_t *row_pointer(const Viewport *view, int32_t row)
{
    return view->pixels + (ptrdiff_t)row * view->pitch;
}

/**
 * @brief Triangle qui déborde de la découpe (0x0045D2A0).
 * @param r État du tracé.
 * @param view Image et découpe.
 */
static void rasterize_clipped_triangle(Raster *r, const Viewport *view)
{
    const Triangle *t = &r->t;
    EdgeBuffer *upper = &s_upper_edge;
    EdgeBuffer *longe = &s_long_edge;
    EdgeBuffer *lower = &s_lower_edge;
    EdgeBuffer *blend_first;
    EdgeBuffer *blend_second;
    EdgeBuffer *sample_first;
    EdgeBuffer *sample_second;
    int left_is_long;
    int32_t long_slope;
    int32_t short_slope;
    uint8_t *cursor;
    int64_t row;
    int64_t second;
    Edge e;

    if (t->y[2] < view->top_f8 || t->y[0] > view->bottom_f8 || r->min_x > view->right_f8 ||
        r->max_x < view->left_f8) {
        return;
    }
    begin_triangle(r);
    configure_spans(r);
    /* L'original compare ici la pente de l'arête basse à celle de l'arête haute. */
    long_slope = edge_slope(t->x[1], t->y[1], t->x[2], t->y[2]);
    short_slope = edge_slope(t->x[0], t->y[0], t->x[1], t->y[1]);
    left_is_long = !(long_slope > short_slope);
    e = make_edge(t, 0, 1);
    walk_clipped_edge(r, view, upper, &e, left_is_long);
    e = make_edge(t, 0, 2);
    walk_clipped_edge(r, view, longe, &e, !left_is_long);
    e = make_edge(t, 1, 2);
    walk_clipped_edge(r, view, lower, &e, left_is_long);
    if (!left_is_long) {
        blend_first = upper;
        blend_second = lower;
        sample_first = longe;
        sample_second = longe;
        cursor = row_pointer(view, upper->first_row);
    } else {
        blend_first = longe;
        blend_second = longe;
        sample_first = upper;
        sample_second = lower;
        cursor = row_pointer(view, longe->first_row);
    }
    /* Le côté gauche découpé ne garde pas son pixel d'arête : la ligne part du bord gauche. */
    for (row = 0; row < upper->row_count; ++row) {
        const EdgeRow *blend = edge_row(blend_first, row);
        const EdgeRow *sample = edge_row(sample_first, row);

        if (view->left > blend->x) {
            draw_span(r, cursor + view->left, sub32(sample->x, view->left), sample);
        } else {
            draw_blended_span(r, cursor + blend->x + 1, sub32(sub32(sample->x, blend->x), 1), sample, blend);
        }
        cursor += view->pitch;
    }
    for (second = 0; second < lower->row_count; ++second, ++row) {
        const EdgeRow *blend = edge_row(blend_second, left_is_long ? row : second);
        const EdgeRow *sample = edge_row(sample_second, left_is_long ? second : row);

        if (view->left > blend->x) {
            draw_span(r, cursor + view->left, sub32(sample->x, view->left), sample);
        } else {
            draw_blended_span(r, cursor + blend->x + 1, sub32(sub32(sample->x, blend->x), 1), sample, blend);
        }
        cursor += view->pitch;
    }
}

/**
 * @brief Échange deux sommets du triangle.
 * @param t Triangle.
 * @param a Premier sommet.
 * @param b Second sommet.
 */
static void swap_vertices(Triangle *t, int a, int b)
{
    int32_t keep;

    keep = t->x[a]; t->x[a] = t->x[b]; t->x[b] = keep;
    keep = t->y[a]; t->y[a] = t->y[b]; t->y[b] = keep;
    keep = t->u[a]; t->u[a] = t->u[b]; t->u[b] = keep;
    keep = t->v[a]; t->v[a] = t->v[b]; t->v[b] = keep;
}

/**
 * @brief Triangle texturé (0x0045CB80).
 * @param r État du tracé.
 * @param view Image et découpe.
 * @param triangle Triangle à tracer.
 */
static void rasterize_triangle(Raster *r, const Viewport *view, const Triangle *triangle)
{
    Triangle *t = &r->t;
    EdgeBuffer *upper = &s_upper_edge;
    EdgeBuffer *longe = &s_long_edge;
    EdgeBuffer *lower = &s_lower_edge;
    int left_is_long;
    int32_t long_slope;
    int32_t short_slope;
    uint8_t *cursor;
    int64_t row;
    int64_t second;
    Edge e;

    *t = *triangle;
    if (t->x[0] > t->x[1]) {
        r->max_x = t->x[0];
        r->min_x = t->x[1];
    } else {
        r->max_x = t->x[1];
        r->min_x = t->x[0];
    }
    if (t->x[2] > r->max_x) {
        r->max_x = t->x[2];
    } else if (t->x[2] < r->min_x) {
        r->min_x = t->x[2];
    }
    /* Tri des sommets de haut en bas. */
    if (t->y[0] > t->y[2]) {
        swap_vertices(t, 0, 2);
    }
    if (t->y[0] > t->y[1]) {
        swap_vertices(t, 0, 1);
    } else if (t->y[2] < t->y[1]) {
        swap_vertices(t, 1, 2);
    }
    if (view->top_f8 > t->y[0] || view->bottom_f8 < t->y[2] || view->right_f8 < r->max_x ||
        r->min_x < view->left_f8) {
        rasterize_clipped_triangle(r, view);
        return;
    }
    begin_triangle(r);
    configure_spans(r);
    long_slope = edge_slope(t->x[0], t->y[0], t->x[2], t->y[2]);
    short_slope = edge_slope(t->x[0], t->y[0], t->x[1], t->y[1]);
    /* Côté gauche : arêtes haute et basse, ou arête longue. */
    left_is_long = !(long_slope > short_slope);
    e = make_edge(t, 0, 1);
    walk_edge(r, upper, &e, left_is_long);
    e = make_edge(t, 0, 2);
    walk_edge(r, longe, &e, !left_is_long);
    e = make_edge(t, 1, 2);
    walk_edge(r, lower, &e, left_is_long);
    cursor = row_pointer(view, left_is_long ? longe->first_row : upper->first_row);
    for (row = 0; row < upper->row_count; ++row) {
        const EdgeRow *blend = edge_row(left_is_long ? longe : upper, row);
        const EdgeRow *sample = edge_row(left_is_long ? upper : longe, row);

        draw_blended_span(r, cursor + blend->x + 1, sub32(sub32(sample->x, blend->x), 1), sample, blend);
        cursor += view->pitch;
    }
    for (second = 0; second < lower->row_count; ++second, ++row) {
        const EdgeRow *blend = edge_row(left_is_long ? longe : lower, left_is_long ? row : second);
        const EdgeRow *sample = edge_row(left_is_long ? lower : longe, left_is_long ? second : row);

        draw_blended_span(r, cursor + blend->x + 1, sub32(sub32(sample->x, blend->x), 1), sample, blend);
        cursor += view->pitch;
    }
}

/**
 * @brief Copie un sprite tourné ou mis à l'échelle (deux triangles texturés), découpé à l'image.
 * @param target Image et rectangle de découpe.
 * @param x_fixed8 Position du point d'accroche, en 256e de pixel.
 * @param y_fixed8 Position verticale.
 * @param source Sprite.
 * @param matrix Matrice 2 × 2 en 65536e : x' = x·m0 + y·m2, y' = x·m1 + y·m3 (rotation et
 * échelle du jeu : cosinus, sinus, sinus, cosinus).
 * @note Origine : noyau 0x00468DA0 et tracé des triangles 0x0045CB80 (render/software/
 * ft_render_rotated_sprite.c).
 */
void ft_render_blit_rotated_sprite(const FtRenderSpriteTarget *target, int32_t x_fixed8, int32_t y_fixed8,
                                   const FtRenderSpriteSource *source, const int32_t matrix[4])
{
    Viewport view;
    Raster raster;
    Triangle triangle;
    int32_t corner[8];
    int32_t width = sub32(sub32(source->right_fixed8, 16), source->left_fixed8);
    int32_t height = sub32(sub32(source->bottom_fixed8, 16), source->top_fixed8);
    int32_t minus_hotspot_x = (int32_t)(0u - (uint32_t)source->hotspot_x_fixed8);
    int32_t minus_hotspot_y = (int32_t)(0u - (uint32_t)source->hotspot_y_fixed8);
    int32_t right_u = sub32(source->right_fixed8, 16);
    int32_t bottom_v = sub32(source->bottom_fixed8, 16);
    const uint8_t *page = (const uint8_t *)((uintptr_t)source->page & ~(uintptr_t)0xFFFF);
    const uint8_t *table = (const uint8_t *)((uintptr_t)source->blend_table & ~(uintptr_t)0xFFFF);
    int k;

    view.pixels = target->pixels;
    view.pitch = target->pitch;
    view.left = target->left;
    view.top = target->top;
    view.bottom = target->bottom;
    view.left_f8 = shl32(target->left, 8);
    view.top_f8 = shl32(target->top, 8);
    view.right_f8 = shl32(target->right, 8);
    view.bottom_f8 = shl32(target->bottom, 8);

    /* Quatre coins (haut gauche, haut droit, bas gauche, bas droit), par la matrice depuis le
     * point d'accroche ; le bord droit et le bas sont rentrés d'un seizième de texel. */
    corner[0] = add32(mul_middle32(minus_hotspot_x, matrix[0]), mul_middle32(minus_hotspot_y, matrix[2]));
    corner[1] = add32(mul_middle32(minus_hotspot_x, matrix[1]), mul_middle32(minus_hotspot_y, matrix[3]));
    corner[2] = add32(mul_middle32(width, matrix[0]), corner[0]);
    corner[3] = add32(mul_middle32(width, matrix[1]), corner[1]);
    corner[4] = add32(mul_middle32(height, matrix[2]), corner[0]);
    corner[5] = add32(mul_middle32(height, matrix[3]), corner[1]);
    corner[6] = add32(corner[4], sub32(corner[2], corner[0]));
    corner[7] = add32(corner[5], sub32(corner[3], corner[1]));
    for (k = 0; k < 8; k += 2) {
        corner[k] = add32(corner[k], x_fixed8);
        corner[k + 1] = add32(corner[k + 1], y_fixed8);
    }

    triangle.page = page;
    triangle.table = table;
    /* Premier triangle : haut gauche, haut droit, bas gauche. */
    triangle.x[0] = corner[0]; triangle.y[0] = corner[1];
    triangle.x[1] = corner[2]; triangle.y[1] = corner[3];
    triangle.x[2] = corner[4]; triangle.y[2] = corner[5];
    triangle.u[0] = source->left_fixed8; triangle.v[0] = source->top_fixed8;
    triangle.u[1] = right_u;             triangle.v[1] = source->top_fixed8;
    triangle.u[2] = source->left_fixed8; triangle.v[2] = bottom_v;
    rasterize_triangle(&raster, &view, &triangle);
    /* Second triangle : haut droit, bas gauche, bas droit. */
    triangle.x[0] = corner[2]; triangle.y[0] = corner[3];
    triangle.x[1] = corner[4]; triangle.y[1] = corner[5];
    triangle.x[2] = corner[6]; triangle.y[2] = corner[7];
    triangle.u[0] = right_u;             triangle.v[0] = source->top_fixed8;
    triangle.u[1] = source->left_fixed8; triangle.v[1] = bottom_v;
    triangle.u[2] = right_u;             triangle.v[2] = bottom_v;
    rasterize_triangle(&raster, &view, &triangle);
}

/**
 * @file ft_render_gouraud.c
 * @brief Triangle dégradé, en C, à l'identique du noyau d'origine (voir ft_render_gouraud.h).
 *
 * Origine : FUN_WIN.EXE `ft_raster_command_16` (bloc 0x00452930-0x0045390C). Vérifié contre l'assembleur
 * d'origine dans le jeu 32 bits (FT_RASTER_VERIFY, software_rasterizer_command_list.c).
 *
 * Le triangle est tracé en deux parties, du sommet haut au sommet du milieu puis de celui-ci au sommet
 * bas, chacune lignes de ses deux sommets comprises (la ligne du milieu est tracée deux fois). Chaque
 * bord avance en 65536e de pixel ; ses pas viennent d'une table d'inverses (65536 / (k + 1) - 1). Le
 * noyau range un bord sur six octets : 16 bits de fraction puis 32 bits d'entier, et l'avance par une
 * addition de 32 bits sur les quatre premiers : la retenue s'arrête au 16e bit de l'entier, et l'entier
 * est relu sans ses 16 bits hauts (remis à zéro au début de chaque partie). Une ligne se trace de droite
 * à gauche ; l'ombre y est tournée de 8 bits et avance par une addition avec retenue, la retenue d'un
 * pixel passant au suivant.
 */
#include "render/software/ft_render_gouraud.h"

#include <stddef.h>

/** Plus grande abscisse ou ordonnée d'un sommet, en pixels (et plus petite, au signe près). */
#define MAX_COORDINATE 16000
/** Plus grande hauteur tracée, en lignes. */
#define MAX_HEIGHT 15000

/** Bord rangé comme dans le noyau : 16 bits de fraction, puis l'entier sur 32 bits. */
typedef struct EdgeX {
    uint16_t fraction;
    uint32_t whole;
} EdgeX;

/** Une partie du triangle : bords gauche et droit et leurs ombres, sur rows + 1 lignes. */
typedef struct GouraudPart {
    int32_t top;              /**< Première ligne. */
    int32_t rows;             /**< Nombre de lignes moins un. */
    EdgeX left;               /**< Abscisse du bord gauche. */
    EdgeX right;              /**< Abscisse du bord droit. */
    int32_t left_step;        /**< Pas du bord gauche par ligne. */
    int32_t right_step;       /**< Pas du bord droit par ligne. */
    int32_t left_shade;       /**< Ombre du bord gauche (× 256). */
    int32_t right_shade;      /**< Ombre du bord droit (× 256). */
    int32_t left_shade_step;  /**< Pas de l'ombre gauche par ligne. */
    int32_t right_shade_step; /**< Pas de l'ombre droite par ligne. */
} GouraudPart;

/** Sommet ramené aux bornes : x et y en pixels, ombre. */
typedef struct GouraudVertex {
    int32_t x;
    int32_t y;
    int32_t shade;
} GouraudVertex;

/**
 * @brief Multiplication sur 32 bits qui déborde en boucle (sans comportement indéfini).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return a × b, modulo 2^32.
 */
static int32_t mul32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }

/**
 * @brief Entrée de la table des inverses du noyau (0x0049D3A0, remplie par 0x0044F1A0).
 * @param index Rang dans la table.
 * @return 65536 / (index + 1) - 1.
 */
static int32_t reciprocal(int32_t index) { return 65536 / (index + 1) - 1; }

/**
 * @brief Avance un bord par l'addition de 32 bits du noyau (fraction et 16 bits bas de l'entier).
 * @param edge Bord.
 * @param step Pas.
 */
static void edge_add(EdgeX *edge, int32_t step)
{
    uint32_t low = ((edge->whole & 0xFFFFu) << 16) | edge->fraction;

    low += (uint32_t)step;
    edge->fraction = (uint16_t)low;
    edge->whole = (edge->whole & 0xFFFF0000u) | (low >> 16);
}

/**
 * @brief Pas d'un bord : (écart ± 1) × inverse, la fraction de départ valant 0 ou 0xFFFF selon le signe.
 *        Le noyau n'ajoute le premier pas au bord que d'un côté : quand add_when_positive vaut 1, si
 *        l'écart est positif (ou nul avec zero_is_positive) ; sinon, quand il est négatif.
 * @param edge Bord dont la fraction est posée (et parfois avancée d'un pas).
 * @param delta Écart en x entre les deux sommets du bord.
 * @param inverse Entrée de la table des inverses.
 * @param zero_is_positive Non nul : un écart nul compte comme positif.
 * @param add_when_positive Non nul : le pas est ajouté si l'écart est positif ; sinon s'il est négatif.
 * @return Le pas.
 */
static int32_t edge_step(EdgeX *edge, int32_t delta, int32_t inverse, int zero_is_positive, int add_when_positive)
{
    int is_positive = zero_is_positive ? delta >= 0 : delta > 0;
    int32_t step = mul32(is_positive ? delta + 1 : delta - 1, inverse);

    edge->fraction = is_positive ? 0 : 0xFFFFu;
    if (is_positive == (add_when_positive != 0)) {
        edge_add(edge, step);
    }
    return step;
}

/**
 * @brief Pas d'une ombre : écart × inverse, décalé de 8 bits.
 * @param delta Écart d'ombre.
 * @param inverse Entrée de la table des inverses.
 * @return Le pas.
 */
static int32_t shade_step(int32_t delta, int32_t inverse) { return mul32(delta, inverse) >> 8; }

/** Une ligne prête à tracer : décalage depuis la ligne précédente, largeur moins un, ombre et pas. */
typedef struct GouraudSpan {
    uint32_t offset;
    uint32_t width;
    uint32_t shade;
    uint32_t step;
} GouraudSpan;

/**
 * @brief Trace une partie (0x004536DB) : découpe en haut et en bas, lignes découpées à gauche et à
 *        droite, puis tracé des lignes.
 * @param target Image et découpe.
 * @param part Partie.
 * @param row_base Ligne de la table d'ombrage.
 * @param spans Lignes (MAX_HEIGHT + 1 au plus).
 */
static void draw_part(const FtRenderFlatTarget *target, GouraudPart *part, const uint8_t *row_base,
                      GouraudSpan *spans)
{
    int32_t clip_min_x = (int16_t)target->clip_min_x;
    int32_t clip_max_x = (int16_t)target->clip_max_x;
    uint32_t previous = 0;
    uint32_t row_offset;
    int32_t count = 0;
    int32_t index;
    int32_t y = part->top;

    part->left.whole &= 0xFFFFu;
    part->right.whole &= 0xFFFFu;
    if (y < target->clip_min_y) {
        int32_t skipped = target->clip_min_y - y;

        part->rows -= skipped;
        if (part->rows < 0) {
            return;
        }
        edge_add(&part->right, mul32(part->right_step, skipped));
        edge_add(&part->left, mul32(part->left_step, skipped));
        part->left_shade += mul32(part->left_shade_step, skipped);
        part->right_shade += mul32(part->right_shade_step, skipped);
        y = target->clip_min_y;
    }
    if (y + part->rows > target->clip_max_y) {
        part->rows -= y + part->rows - target->clip_max_y;
        if (part->rows < 0) {
            return;
        }
    }
    row_offset = (uint32_t)mul32(y, target->pitch);
    do {
        uint32_t left = part->left.whole;
        uint32_t right = part->right.whole;
        int32_t step_or_shade = part->right_shade;
        GouraudSpan *span = &spans[count];

        /* Ligne d'un pixel : le noyau laisse le pas d'avant, qui ne sert pas (un seul pixel). */
        span->shade = (uint32_t)part->right_shade;
        span->step = 0;
        if (right != left) {
            step_or_shade = (part->left_shade - part->right_shade) / (int32_t)(right - left);
            span->step = (uint32_t)step_or_shade;
        }
        if ((int16_t)left < clip_min_x) {
            if ((int16_t)right < clip_min_x) {
                goto next_row;
            }
            left = (uint32_t)target->clip_min_x;
        }
        if ((int16_t)right > clip_max_x) {
            if ((int16_t)left > clip_max_x) {
                goto next_row;
            }
            span->shade += (uint32_t)mul32(step_or_shade, (int32_t)(right - (uint32_t)target->clip_max_x));
            right = (uint32_t)target->clip_max_x;
        }
        span->width = right - left;
        span->offset = left + row_offset - previous;
        previous = left + row_offset;
        ++count;
    next_row:
        row_offset += (uint32_t)target->pitch;
        part->left_shade += part->left_shade_step;
        part->right_shade += part->right_shade_step;
        edge_add(&part->right, part->right_step);
        edge_add(&part->left, part->left_step);
    } while (--part->rows >= 0);

    {
        uint8_t *line = target->pixels;

        for (index = 0; index < count; ++index) {
            const GouraudSpan *span = &spans[index];
            uint32_t shade = (span->shade >> 8) | (span->shade << 24);
            uint32_t step = (span->step >> 8) | (span->step << 24);
            uint32_t carry = 0;
            int16_t column = (int16_t)span->width;

            line += (int32_t)span->offset;
            do {
                uint8_t color = row_base[(shade >> 8) & 0xFFu];
                uint64_t sum = (uint64_t)shade + step + carry;

                shade = (uint32_t)sum;
                carry = (uint32_t)(sum >> 32);
                line[(uint32_t)(((span->width & 0xFFFF0000u) | (uint16_t)column))] = color;
                --column;
            } while (column >= 0);
        }
    }
}

/** @brief Trace un triangle dégradé (voir ft_render_gouraud.h). */
void ft_render_draw_shaded_triangle(const FtRenderFlatTarget *target, const FtRenderCommandShadedTriangle *command,
                                    const uint8_t *shade_table)
{
    static GouraudSpan spans[MAX_HEIGHT + 1];
    GouraudVertex vertices[3];
    const GouraudVertex *top;
    const GouraudVertex *middle;
    const GouraudVertex *bottom;
    const GouraudVertex *swap;
    const uint8_t *row_base = shade_table + ((command->shade_row & 0xFFu) << 8);
    GouraudPart part;
    int index;

    for (index = 0; index < 3; ++index) {
        int32_t x = command->vertices[index].position.x_fixed8 >> 8;
        int32_t y = command->vertices[index].position.y_fixed8 >> 8;

        vertices[index].x = x < -MAX_COORDINATE ? -MAX_COORDINATE : x > MAX_COORDINATE ? MAX_COORDINATE : x;
        vertices[index].y = y < -MAX_COORDINATE ? -MAX_COORDINATE : y > MAX_COORDINATE ? MAX_COORDINATE : y;
        vertices[index].shade = command->vertices[index].shade;
    }

    /* Tri par ordonnée, dans l'ordre des échanges du noyau. */
    top = &vertices[0];
    middle = &vertices[1];
    bottom = &vertices[2];
    if (middle->y < top->y) {
        swap = middle, middle = top, top = swap;
        if (!(bottom->y > middle->y)) {
            swap = bottom, bottom = middle, middle = swap;
            if (!(middle->y > top->y)) {
                swap = middle, middle = top, top = swap;
            }
        }
    } else if (!(middle->y < bottom->y)) {
        swap = bottom, bottom = middle, middle = swap;
        if (!(top->y < middle->y)) {
            swap = middle, middle = top, top = swap;
        }
    }
    if (bottom->y - top->y > MAX_HEIGHT) {
        return;
    }

    if (top->y == bottom->y) {
        /* Une seule ligne : des trois sommets, le plus à gauche et le plus à droite. */
        const GouraudVertex *left = top;
        const GouraudVertex *right = middle;
        const GouraudVertex *other = bottom;
        int32_t right_x;
        int32_t right_shade;

        if (left->x > right->x) {
            swap = right, right = left, left = swap;
        }
        right_x = other->x;
        right_shade = other->shade;
        if (!(right_x > right->x)) {
            if (!(right_x > left->x)) {
                left = other;
            }
            right_x = right->x;
            right_shade = right->shade;
        }
        part.right.whole = (uint32_t)right_x;
        part.left.whole = (uint32_t)left->x;
        part.top = left->y;
        part.rows = 0;
        part.left_shade = left->shade << 8;
        part.right_shade = right_shade << 8;
        /* Une ligne : fractions et pas sans effet. */
        part.left.fraction = 0;
        part.right.fraction = 0;
        part.left_step = part.right_step = part.left_shade_step = part.right_shade_step = 0;
        draw_part(target, &part, row_base, spans);
        return;
    }
    if (top->y == middle->y) {
        /* Haut plat : top à gauche, middle à droite. */
        int32_t inverse;

        if (top->x > middle->x) {
            swap = middle, middle = top, top = swap;
        }
        part.top = top->y;
        part.rows = bottom->y - top->y;
        part.left_shade = top->shade << 8;
        part.right_shade = middle->shade << 8;
        part.left.whole = (uint32_t)top->x;
        part.right.whole = (uint32_t)middle->x;
        inverse = reciprocal(part.rows);
        part.right_step = edge_step(&part.right, bottom->x - middle->x, inverse, 0, 1);
        part.left_step = edge_step(&part.left, bottom->x - top->x, inverse, 1, 0);
        part.left_shade_step = shade_step(bottom->shade - top->shade, inverse);
        part.right_shade_step = shade_step(bottom->shade - middle->shade, inverse);
        draw_part(target, &part, row_base, spans);
        return;
    }
    if (middle->y == bottom->y) {
        /* Bas plat : middle à gauche, bottom à droite. */
        int32_t inverse;

        if (middle->x > bottom->x) {
            swap = bottom, bottom = middle, middle = swap;
        }
        part.left_shade = part.right_shade = top->shade << 8;
        part.top = top->y;
        part.rows = bottom->y - top->y;
        part.left.whole = part.right.whole = (uint32_t)top->x;
        inverse = reciprocal(part.rows);
        part.right_step = edge_step(&part.right, bottom->x - top->x, inverse, 0, 1);
        part.left_step = edge_step(&part.left, middle->x - top->x, inverse, 1, 0);
        part.left_shade_step = shade_step(middle->shade - top->shade, inverse);
        part.right_shade_step = shade_step(bottom->shade - top->shade, inverse);
        draw_part(target, &part, row_base, spans);
        return;
    }

    {
        /* Cas général : le grand bord (haut → bas) à gauche ou à droite du sommet du milieu. */
        int32_t upper_rows = middle->y - top->y;
        int32_t lower_rows = bottom->y - middle->y;
        int32_t long_rows = bottom->y - top->y;
        int32_t long_inverse = reciprocal(long_rows);
        int32_t long_shade_inverse = reciprocal(long_rows - 1);
        int32_t upper_inverse = reciprocal(upper_rows);
        int32_t lower_inverse = reciprocal(lower_rows);
        int32_t long_x_at_middle =
            ((mul32(mul32(bottom->x - top->x, long_inverse), upper_rows) + 0x8000) >> 16) + top->x;
        GouraudPart lower;

        part.top = top->y;
        part.rows = upper_rows;
        part.left.whole = part.right.whole = (uint32_t)top->x;
        part.left_shade = part.right_shade = top->shade << 8;
        lower.top = middle->y;
        lower.rows = lower_rows;
        if (long_x_at_middle < middle->x) {
            /* Grand bord à gauche. */
            lower.left.whole = (uint32_t)long_x_at_middle;
            lower.left_shade =
                (mul32(mul32(bottom->shade - top->shade, long_shade_inverse), upper_rows) >> 8) + (top->shade << 8);
            part.left_step = edge_step(&part.left, bottom->x - top->x, long_inverse, 0, 0);
            lower.left_step = edge_step(&lower.left, bottom->x - top->x, long_inverse, 0, 0);
            part.left_shade_step = lower.left_shade_step =
                shade_step(bottom->shade - top->shade, long_shade_inverse);
            part.right_step = edge_step(&part.right, middle->x - top->x, upper_inverse, 1, 1);
            part.right_shade_step = shade_step(middle->shade - top->shade, reciprocal(upper_rows - 1));
            lower.right_shade = middle->shade << 8;
            lower.right.whole = (uint32_t)middle->x;
            lower.right_step = edge_step(&lower.right, bottom->x - middle->x, lower_inverse, 0, 1);
            lower.right_shade_step = shade_step(bottom->shade - middle->shade, reciprocal(lower_rows - 1));
        } else {
            /* Grand bord à droite. */
            lower.right.whole = (uint32_t)long_x_at_middle;
            lower.right_shade =
                (mul32(mul32(bottom->shade - top->shade, long_inverse), upper_rows) >> 8) + (top->shade << 8);
            part.right_step = edge_step(&part.right, bottom->x - top->x, long_inverse, 1, 1);
            lower.right_step = edge_step(&lower.right, bottom->x - top->x, long_inverse, 1, 1);
            part.right_shade_step = lower.right_shade_step =
                shade_step(bottom->shade - top->shade, long_shade_inverse);
            part.left_step = edge_step(&part.left, middle->x - top->x, upper_inverse, 0, 0);
            part.left_shade_step = shade_step(middle->shade - top->shade, reciprocal(upper_rows - 1));
            lower.left_shade = middle->shade << 8;
            lower.left.whole = (uint32_t)middle->x;
            lower.left_step = edge_step(&lower.left, bottom->x - middle->x, lower_inverse, 1, 0);
            lower.left_shade_step = shade_step(bottom->shade - middle->shade, reciprocal(lower_rows - 1));
        }
        draw_part(target, &part, row_base, spans);
        draw_part(target, &lower, row_base, spans);
    }
}

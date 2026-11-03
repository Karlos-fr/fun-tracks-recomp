/**
 * @file ft_render_tint.c
 * @brief Pixel et triangle qui teintent l'image, en C, à l'identique des noyaux d'origine.
 *
 * Origine : FUN_WIN.EXE 0x004538C0 (type 2) et 0x00454730-0x00454AAF (type 19). Vérifié contre
 * l'assembleur d'origine dans le jeu 32 bits (FT_RASTER_VERIFY, software_rasterizer_command_list.c).
 *
 * Le triangle est tracé ligne par ligne en deux parties : du sommet haut au sommet du milieu, puis
 * jusqu'au sommet bas, la ligne du sommet bas exclue. Chaque bord avance en 65536e de pixel ; une
 * ligne va de l'abscisse du bord gauche à celle du bord droit, celle-ci exclue.
 */
#include "render/software/ft_render_tint.h"

#include <stddef.h>

/** Plus grande abscisse admise, en 256e de pixel (et plus grande ordonnée du sommet bas). */
#define MAX_COORDINATE (32000 * 256)

/** Un bord : position (entier dans les 16 bits hauts) et pas par ligne. */
typedef struct TintEdge {
    uint32_t position;
    int32_t step;
} TintEdge;

/**
 * @brief Multiplication sur 32 bits qui déborde en boucle (sans comportement indéfini).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return a × b, modulo 2^32.
 */
static int32_t mul32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }

/**
 * @brief Ligne de la table de teinte : 16 bits hauts de l'adresse, ligne dans l'octet 1.
 * @param tint_table Table de teinte.
 * @param tint_row Rang de la ligne.
 * @return Le début de la ligne.
 */
static const uint8_t *tint_row_base(const uint8_t *tint_table, uint32_t tint_row)
{
    return tint_table - ((uintptr_t)tint_table & 0xFFFFu) + ((tint_row & 0xFFu) << 8);
}

/**
 * @brief Un bord, de from à to (0x004549F0, 0x00454A56) : pas en 65536e de pixel par ligne, puis position à
 *        la première ligne entière.
 * @param from Point de départ (x, y en 256e de pixel).
 * @param to Point d'arrivée.
 * @return Le bord prêt à parcourir.
 */
static TintEdge tint_edge(const int32_t from[2], const int32_t to[2])
{
    TintEdge edge;
    uint32_t rows = (uint32_t)to[1] - (uint32_t)from[1];
    int32_t dx = (int32_t)((uint32_t)to[0] - (uint32_t)from[0]);
    uint32_t magnitude = dx > 0 ? (uint32_t)dx : 0u - (uint32_t)dx;

    /* Bord presque horizontal : la hauteur est relevée (division par 65, ou par 3). */
    if (rows <= 64u) {
        if (magnitude <= 0x10000u) {
            rows = 65u;
        } else if (rows <= 3u) {
            rows = 3u;
        }
    }
    edge.step = (int32_t)(uint32_t)(((int64_t)dx * 65536) / (int64_t)(int32_t)rows);
    edge.position = (uint32_t)mul32(256 - (from[1] & 0xFF), edge.step >> 8) + ((uint32_t)from[0] << 8);
    return edge;
}

/**
 * @brief Lignes d'une partie (0x004548F8).
 * @param target Image et découpe.
 * @param table Ligne de la table de teinte.
 * @param left Bord gauche.
 * @param right Bord droit.
 * @param row Première ligne.
 * @param count Nombre de lignes.
 */
static void tint_rows(const FtRenderFlatTarget *target, const uint8_t *table, TintEdge left, TintEdge right,
                      int32_t row, int32_t count)
{
    int32_t clip_end_x = target->clip_max_x + 1;
    int32_t clip_end_y = target->clip_max_y + 1;
    uint8_t *line;

    if (row < target->clip_min_y) {
        int32_t skipped = (int32_t)((uint32_t)target->clip_min_y - (uint32_t)row);

        if (count <= skipped) {
            return;
        }
        count -= skipped;
        left.position += (uint32_t)mul32(skipped, left.step);
        right.position += (uint32_t)mul32(skipped, right.step);
        row = target->clip_min_y;
    }
    if (clip_end_y - row < count) {
        if (row > clip_end_y || clip_end_y - row == 0) {
            return;
        }
        count = clip_end_y - row;
    }
    line = target->pixels + (ptrdiff_t)row * target->pitch;
    do {
        int32_t x_left = (int32_t)left.position >> 16;
        int32_t x_right = (int32_t)right.position >> 16;

        if (x_left < target->clip_min_x) {
            if (x_right < target->clip_min_x) {
                goto next_row;
            }
            x_left = target->clip_min_x;
        }
        if (x_right > clip_end_x) {
            if (x_left > clip_end_x) {
                goto next_row;
            }
            x_right = clip_end_x;
        }
        for (; x_left < x_right; ++x_left) {
            line[x_left] = table[line[x_left]];
        }
next_row:
        left.position += (uint32_t)left.step;
        right.position += (uint32_t)right.step;
        line += target->pitch;
    } while (--count != 0);
}

/**
 * @brief Teinte un pixel (commande de type 2).
 * @param target Image et rectangle de découpe.
 * @param x_fixed8 Abscisse en 256e de pixel.
 * @param y_fixed8 Ordonnée en 256e de pixel.
 * @param tint_table Table de teinte (64 Ko ; seuls ses 16 bits hauts d'adresse comptent).
 * @param tint_row Octet bas : ligne de la table.
 * @note Origine : 0x004538C0. Rien n'est tracé hors du rectangle de découpe.
 */
void ft_render_tint_pixel(const FtRenderFlatTarget *target, int32_t x_fixed8, int32_t y_fixed8,
                          const uint8_t *tint_table, uint32_t tint_row)
{
    uint8_t *pixel;

    /* Bornes en 256e de pixel : la dernière colonne et la dernière ligne sont comprises. */
    if (x_fixed8 < target->clip_min_x * 256 || x_fixed8 > target->clip_max_x * 256 + 255 ||
        y_fixed8 < target->clip_min_y * 256 || y_fixed8 > target->clip_max_y * 256 + 255) {
        return;
    }
    pixel = target->pixels + (ptrdiff_t)(y_fixed8 >> 8) * target->pitch + (x_fixed8 >> 8);
    *pixel = tint_row_base(tint_table, tint_row)[*pixel];
}

/**
 * @brief Échange deux sommets (le noyau échange ses pointeurs de sommet).
 * @param a Premier sommet.
 * @param b Second sommet.
 */
static void swap_points(const int32_t **a, const int32_t **b)
{
    const int32_t *keep = *a;

    *a = *b;
    *b = keep;
}

/**
 * @brief Teinte un triangle (commande de type 19).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets dans n'importe quel ordre, en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param tint_table Table de teinte (64 Ko ; seuls ses 16 bits hauts d'adresse comptent).
 * @param tint_row Octet bas : ligne de la table.
 * @note Origine : 0x00454730. Les bords avancent en 65536e de pixel ; la dernière ligne et la
 * dernière colonne d'un triangle ne sont pas tracées. Rien n'est tracé si une abscisse sort de
 * ±0x7D0000 ou si l'ordonnée du bas dépasse 0x7D0000.
 */
void ft_render_tint_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], const uint8_t *tint_table,
                             uint32_t tint_row)
{
    const int32_t *top = xy;
    const int32_t *middle = xy + 2;
    const int32_t *bottom = xy + 4;
    const uint8_t *table = tint_row_base(tint_table, tint_row);
    int32_t rows;

    /* Tri de haut en bas, dans l'ordre exact des échanges de l'original (égalités comprises). */
    if (middle[1] < top[1]) {
        swap_points(&middle, &top);
        if (!(bottom[1] > middle[1])) {
            swap_points(&bottom, &middle);
            if (!(middle[1] > top[1])) {
                swap_points(&middle, &top);
            }
        }
    } else if (!(middle[1] < bottom[1])) {
        swap_points(&bottom, &middle);
        if (!(top[1] < middle[1])) {
            swap_points(&middle, &top);
        }
    }
    if (top[0] < -MAX_COORDINATE || top[0] > MAX_COORDINATE || middle[0] < -MAX_COORDINATE ||
        middle[0] > MAX_COORDINATE || bottom[0] < -MAX_COORDINATE || bottom[0] > MAX_COORDINATE ||
        bottom[1] > MAX_COORDINATE) {
        return;
    }

    /* Partie haute : bord court (haut vers milieu) et bord long (haut vers bas). */
    rows = (middle[1] >> 8) - (top[1] >> 8);
    if (rows != 0) {
        TintEdge short_edge = tint_edge(top, middle);
        TintEdge long_edge = tint_edge(top, bottom);

        if (short_edge.step > long_edge.step) {
            tint_rows(target, table, long_edge, short_edge, top[1] >> 8, rows);
        } else {
            tint_rows(target, table, short_edge, long_edge, top[1] >> 8, rows);
        }
    }

    /* Partie basse : bord long avancé jusqu'à la ligne du milieu, et bord du milieu vers le bas. */
    rows = (bottom[1] >> 8) - (middle[1] >> 8);
    if (rows != 0) {
        TintEdge long_edge = tint_edge(top, bottom);
        TintEdge short_edge = tint_edge(middle, bottom);

        long_edge.position += (uint32_t)mul32((middle[1] >> 8) - (top[1] >> 8), long_edge.step);
        if (long_edge.step < short_edge.step) {
            tint_rows(target, table, short_edge, long_edge, middle[1] >> 8, rows);
        } else {
            tint_rows(target, table, long_edge, short_edge, middle[1] >> 8, rows);
        }
    }
}

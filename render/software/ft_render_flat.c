/**
 * @file ft_render_flat.c
 * @brief Remplissage et triangle d'une couleur en C, à l'identique des noyaux d'origine.
 *
 * Origine : FUN_WIN.EXE 0x00454678 (type 0) et 0x004507C3-0x004510B1 (type 15). Vérifié contre
 * l'assembleur d'origine par tests/units/flat_test.c.
 *
 * Le triangle est rempli ligne par ligne, du haut vers le bas, en deux parties : du sommet haut au
 * sommet du milieu (ligne du milieu comprise), puis jusqu'au sommet bas. Chaque bord avance en
 * 65536e de pixel : abscisse entière dans les 16 bits hauts d'un mot, fraction dans les 16 bits
 * bas. Une ligne va de l'abscisse du bord gauche à celle du bord droit, bornes comprises.
 */
#include "render/software/ft_render_flat.h"

#include <stddef.h>
#include <string.h>

/** Plus grande hauteur tracée, en lignes. */
#define MAX_TRIANGLE_ROWS 15000
/** Abscisses ramenées dans [-MAX_ABSCISSA, MAX_ABSCISSA] pixels. */
#define MAX_ABSCISSA 32000

/** Un bord : position (entier dans les 16 bits hauts) et pas par ligne. */
typedef struct FlatEdge {
    uint32_t position;
    int32_t step;
} FlatEdge;

/** Une partie du triangle : bords gauche et droit, première ligne et lignes après elle. */
typedef struct FlatPart {
    FlatEdge left;
    FlatEdge right;
    int32_t first_row;
    int32_t extra_rows;
} FlatPart;

/**
 * @brief Soustraction sur 32 bits qui déborde en boucle (sans comportement indéfini).
 * @param a Premier terme.
 * @param b Terme retranché.
 * @return a - b, modulo 2^32.
 */
static int32_t sub32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }
/**
 * @brief Multiplication sur 32 bits qui déborde en boucle (sans comportement indéfini).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return a × b, modulo 2^32.
 */
static int32_t mul32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }

/**
 * @brief Inverse d'une hauteur, tel que la table du rastériseur le donne (0x0044F1A0).
 * @param rows Hauteur, en lignes.
 * @return 65536 / (rows + 1) - 1.
 */
static int32_t reciprocal(int32_t rows)
{
    return (int32_t)(65536u / ((uint32_t)rows + 1u)) - 1;
}

/**
 * @brief Pas d'un bord : écart des abscisses, éloigné de 1 de zéro, fois l'inverse de la hauteur.
 * @param dx Écart des abscisses.
 * @param is_positive Non nul pour un bord qui avance vers la droite.
 * @param rows Hauteur du bord, en lignes.
 * @return Le pas, en 65536e de pixel par ligne.
 */
static int32_t edge_step(int32_t dx, int is_positive, int32_t rows)
{
    return mul32(is_positive ? dx + 1 : dx - 1, reciprocal(rows));
}

/**
 * @brief Départ d'un bord : abscisse x, fraction 0 (avance positive) ou 0xFFFF (négative). L'original avance
 *        déjà d'une ligne certains bords, selon le côté et le sens de la pente.
 * @param x Abscisse de départ, en pixels.
 * @param step Pas du bord.
 * @param is_positive Non nul pour un bord qui avance vers la droite.
 * @param pre_step Non nul pour avancer le bord d'une ligne dès le départ.
 * @return Le bord prêt à parcourir.
 */
static FlatEdge edge_start(int32_t x, int32_t step, int is_positive, int pre_step)
{
    FlatEdge edge;

    edge.position = ((uint32_t)x << 16) | (is_positive ? 0u : 0xFFFFu);
    if (pre_step) {
        edge.position += (uint32_t)step;
    }
    edge.step = step;
    return edge;
}

/**
 * @brief Ligne de l'image, de l'abscisse de left à celle de right, découpée en x (0x00450B8D).
 * @param target Image et découpe.
 * @param row Début de la ligne dans l'image.
 * @param left Bord gauche (abscisse dans les 16 bits hauts).
 * @param right Bord droit (abscisse dans les 16 bits hauts).
 * @param color Couleur de remplissage.
 */
static void fill_row(const FtRenderFlatTarget *target, uint8_t *row, uint32_t left, uint32_t right, uint8_t color)
{
    /* Les abscisses sont lues sur 16 bits et comparées à la découpe sur 16 bits. */
    uint32_t x_left = left >> 16;
    uint32_t x_right = right >> 16;
    int16_t clip_min = (int16_t)(uint16_t)((uint32_t)target->clip_min_x & 0xFFFFu);
    int16_t clip_max = (int16_t)(uint16_t)((uint32_t)target->clip_max_x & 0xFFFFu);
    uint32_t span;

    if ((int16_t)(uint16_t)x_left < clip_min) {
        if ((int16_t)(uint16_t)x_right < clip_min) {
            return;
        }
        x_left = (uint32_t)target->clip_min_x;
        if ((int16_t)(uint16_t)x_right > clip_max) {
            if ((int16_t)(uint16_t)(x_left & 0xFFFFu) > clip_max) {
                return;
            }
            x_right = (uint32_t)target->clip_max_x;
        }
    } else if ((int16_t)(uint16_t)x_right > clip_max) {
        if ((int16_t)(uint16_t)x_left > clip_max) {
            return;
        }
        x_right = (uint32_t)target->clip_max_x;
    }
    span = x_right - x_left;
    if ((int16_t)(uint16_t)(span & 0xFFFFu) < 0 || (int32_t)span < 0) {
        return;
    }
    memset(row + (int32_t)x_left, color, (size_t)span + 1);
}

/**
 * @brief Lignes d'une partie du triangle (0x00450B14, 0x00450F63). Avec advance_first, les bords avancent
 *        avant chaque ligne (seconde partie), sinon après.
 * @param target Image et découpe.
 * @param part Partie : lignes et bords, avancés sur place.
 * @param advance_first Non nul pour avancer les bords avant chaque ligne.
 * @param color Couleur de remplissage.
 */
static void fill_part(const FtRenderFlatTarget *target, FlatPart *part, int advance_first, uint8_t color)
{
    uint8_t *row;

    if (part->first_row < target->clip_min_y) {
        int32_t skipped = sub32(target->clip_min_y, part->first_row);

        part->extra_rows = sub32(part->extra_rows, skipped);
        if (part->extra_rows < 0) {
            return;
        }
        part->left.position += (uint32_t)mul32(part->left.step, skipped);
        part->right.position += (uint32_t)mul32(part->right.step, skipped);
        part->first_row = target->clip_min_y;
    }
    if (part->first_row + part->extra_rows > target->clip_max_y) {
        part->extra_rows = sub32(part->extra_rows, part->first_row + part->extra_rows - target->clip_max_y);
        if (part->extra_rows < 0) {
            return;
        }
    }
    row = target->pixels + (ptrdiff_t)part->first_row * target->pitch;
    do {
        if (advance_first) {
            part->right.position += (uint32_t)part->right.step;
            part->left.position += (uint32_t)part->left.step;
        }
        fill_row(target, row, part->left.position, part->right.position, color);
        if (!advance_first) {
            part->right.position += (uint32_t)part->right.step;
            part->left.position += (uint32_t)part->left.step;
        }
        row += target->pitch;
    } while (--part->extra_rows >= 0);
}

/**
 * @brief Couleur d'une commande d'une couleur, lue dans la table d'ombrage.
 * @param shade_table Table d'ombrage de la liste (64 Ko).
 * @param shade_row Octet bas : ligne de la table (la couleur).
 * @param shade_column Octet 1 : colonne de la table (le niveau d'ombre).
 * @return La couleur de palette.
 * @note Origine : 0x00450B14 (type 15) ; le type 0 ajoute aussi l'octet 3 de shade_column à
 * l'adresse (ft_render_fill_shade_color).
 */
uint8_t ft_render_flat_shade_color(const uint8_t *shade_table, uint32_t shade_row, uint32_t shade_column)
{
    return shade_table[((shade_row & 0xFFu) << 8) | ((shade_column >> 8) & 0xFFu)];
}

/**
 * @brief Couleur d'une commande de remplissage (type 0), lue dans la table d'ombrage.
 * @param shade_table Table d'ombrage de la liste.
 * @param shade_row Octet bas : ligne de la table.
 * @param shade_column_fixed8 Octet 1 : colonne ; l'octet 3 s'ajoute à l'adresse (nul dans le jeu).
 * @return La couleur de palette. Origine : 0x00454678.
 */
uint8_t ft_render_fill_shade_color(const uint8_t *shade_table, uint32_t shade_row, uint32_t shade_column_fixed8)
{
    return shade_table[((shade_column_fixed8 >> 8) & 0xFFFF00FFu) | ((shade_row & 0xFFu) << 8)];
}

/**
 * @brief Remplit tout le rectangle de découpe d'une couleur (commande de type 0).
 * @param target Image et rectangle.
 * @param color Couleur de palette.
 * @note Origine : 0x00454678. L'original boucle sans fin sur un rectangle de moins de 16
 * colonnes ; ici il est rempli.
 */
void ft_render_fill_clip_rectangle(const FtRenderFlatTarget *target, uint8_t color)
{
    int32_t width = target->clip_max_x - target->clip_min_x + 1;
    int32_t rows = target->clip_max_y - target->clip_min_y + 1;
    uint8_t *row = target->pixels + (ptrdiff_t)target->clip_min_y * target->pitch + target->clip_min_x;
    int32_t index;

    for (index = 0; index < rows && width > 0; ++index) {
        memset(row, color, (size_t)width);
        row += target->pitch;
    }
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
 * @brief Trace un triangle d'une couleur (commande de type 15), découpé au rectangle.
 * @param target Image et rectangle.
 * @param xy Sommets dans n'importe quel ordre, en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param color Couleur de palette.
 * @note Origine : 0x004507C3. Les arêtes avancent en 65536e de pixel ; les pentes viennent de
 * la table des inverses du rastériseur (65536 / (n + 1) - 1). Rien n'est tracé si le triangle
 * fait plus de 15 000 lignes ; les abscisses sont ramenées entre -32 000 et 32 000.
 */
void ft_render_draw_flat_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], uint8_t color)
{
    const int32_t *top = xy;
    const int32_t *middle = xy + 2;
    const int32_t *bottom = xy + 4;
    int32_t point[3][2];
    int32_t *a = point[0];
    int32_t *b = point[1];
    int32_t *c = point[2];
    FlatPart part;
    int k;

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
    a[0] = top[0] >> 8;
    a[1] = top[1] >> 8;
    b[0] = middle[0] >> 8;
    b[1] = middle[1] >> 8;
    c[0] = bottom[0] >> 8;
    c[1] = bottom[1] >> 8;
    if (sub32(c[1], a[1]) > MAX_TRIANGLE_ROWS) {
        return;
    }
    for (k = 0; k < 3; ++k) {
        if (point[k][0] < -MAX_ABSCISSA) {
            point[k][0] = -MAX_ABSCISSA;
        } else if (point[k][0] > MAX_ABSCISSA) {
            point[k][0] = MAX_ABSCISSA;
        }
    }

    if (a[1] == c[1]) {
        /* Une seule ligne, de la plus petite à la plus grande abscisse (0x00450DDD). */
        int32_t right;
        int32_t *keep;

        if (a[0] > b[0]) {
            keep = a; a = b; b = keep;
        }
        if (c[0] > b[0]) {
            right = c[0];
        } else {
            if (!(c[0] > a[0])) {
                keep = c; c = a; a = keep;
            }
            right = b[0];
        }
        part.left = edge_start(a[0], 0, 1, 0);
        part.right = edge_start(right, 0, 1, 0);
        part.first_row = a[1];
        part.extra_rows = 0;
        fill_part(target, &part, 0, color);
        return;
    }
    if (a[1] == b[1]) {
        /* Haut plat (0x00450E16). */
        int32_t rows;
        int32_t dx;
        int32_t *keep;

        if (a[0] > b[0]) {
            keep = a; a = b; b = keep;
        }
        rows = sub32(c[1], a[1]);
        dx = sub32(c[0], b[0]);
        part.right = edge_start(b[0], edge_step(dx, dx > 0, rows), dx > 0, dx > 0);
        dx = sub32(c[0], a[0]);
        part.left = edge_start(a[0], edge_step(dx, dx >= 0, rows), dx >= 0, dx < 0);
        part.first_row = a[1];
        part.extra_rows = rows;
        fill_part(target, &part, 0, color);
        return;
    }
    if (b[1] == c[1]) {
        /* Bas plat (0x00450EBF). */
        int32_t rows;
        int32_t dx;
        int32_t *keep;

        if (b[0] > c[0]) {
            keep = b; b = c; c = keep;
        }
        rows = sub32(c[1], a[1]);
        dx = sub32(c[0], a[0]);
        part.right = edge_start(a[0], edge_step(dx, dx > 0, rows), dx > 0, dx > 0);
        dx = sub32(b[0], a[0]);
        part.left = edge_start(a[0], edge_step(dx, dx >= 0, rows), dx >= 0, dx < 0);
        part.first_row = a[1];
        part.extra_rows = rows;
        fill_part(target, &part, 0, color);
        return;
    }
    {
        /* Cas général : l'arête longue (haut vers bas) est à gauche ou à droite du sommet du
         * milieu ; son abscisse à la ligne du milieu sépare les deux parties (0x0045090B). */
        int32_t upper_rows = sub32(b[1], a[1]);
        int32_t lower_rows = sub32(c[1], b[1]);
        int32_t long_dx = sub32(c[0], a[0]);
        int32_t long_reciprocal = reciprocal(sub32(c[1], a[1]));
        int32_t middle_x = ((int32_t)((uint32_t)mul32(mul32(long_dx, long_reciprocal), upper_rows) + 0x8000u) >> 16) +
                           a[0];
        FlatPart lower;
        int32_t dx;

        if (middle_x < b[0]) {
            int is_positive = long_dx > 0;
            int32_t step = mul32(is_positive ? long_dx + 1 : long_dx - 1, long_reciprocal);

            part.left = edge_start(a[0], step, is_positive, !is_positive);
            lower.left = edge_start(middle_x, step, is_positive, !is_positive);
            dx = sub32(b[0], a[0]);
            part.right = edge_start(a[0], edge_step(dx, dx >= 0, upper_rows), dx >= 0, dx >= 0);
            dx = sub32(c[0], b[0]);
            lower.right = edge_start(b[0], edge_step(dx, dx > 0, lower_rows), dx > 0, dx > 0);
        } else {
            int is_positive = long_dx >= 0;
            int32_t step = mul32(is_positive ? long_dx + 1 : long_dx - 1, long_reciprocal);

            part.right = edge_start(a[0], step, is_positive, is_positive);
            lower.right = edge_start(middle_x, step, is_positive, is_positive);
            dx = sub32(b[0], a[0]);
            part.left = edge_start(a[0], edge_step(dx, dx > 0, upper_rows), dx > 0, !(dx > 0));
            dx = sub32(c[0], b[0]);
            lower.left = edge_start(b[0], edge_step(dx, dx >= 0, lower_rows), dx >= 0, !(dx >= 0));
        }
        part.first_row = a[1];
        part.extra_rows = upper_rows;
        lower.first_row = b[1] + 1;
        lower.extra_rows = lower_rows - 1;
        fill_part(target, &part, 0, color);
        fill_part(target, &lower, 1, color);
    }
}

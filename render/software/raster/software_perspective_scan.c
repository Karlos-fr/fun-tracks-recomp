/**
 * @file software_perspective_scan.c
 * @brief Lignes des triangles texturés avec perspective (commandes de type 20 et 21), en C.
 *
 * Origine : FUN_WIN.EXE 0x0045390C-0x00454676. Vérifié contre l'assembleur d'origine dans le jeu
 * 32 bits (FT_RASTER_VERIFY, software_rasterizer_command_list.c).
 *
 * Pour chaque ligne, les deux bords donnent l'abscisse, u, v et la profondeur (z) ; la texture est
 * ensuite parcourue de droite à gauche. La perspective est recalculée tous les 16 pixels
 * (t = k / (k × (1 − z_g / z_d) + largeur × z_g / z_d), k étant la distance au bord droit) et
 * u, v sont interpolés linéairement entre deux calculs.
 *
 * Calcul flottant : l'original règle le coprocesseur en simple précision (24 bits de mantisse)
 * pendant tout le tracé ; chaque opération y est arrondie une fois au flottant le plus proche
 * (pair en cas d'égalité), même quand un opérande est un entier de 32 bits. Les fonctions x87_*
 * reproduisent cet arrondi unique : le calcul se fait en double, et l'erreur exacte de
 * l'opération (fma, somme de Knuth) départage le seul cas où arrondir le double au flottant
 * différerait (double exactement au milieu de deux flottants). Elles supposent des doubles
 * IEEE (SSE, ou x87 réglé en double précision, ce que fait le distributeur).
 *
 * Écart connu (type 21, jamais vu dans les scénarios du harnais) : après la première ligne
 * mélangée, l'original recharge son mot de contrôle d'entrée (précision étendue) au lieu de la
 * simple précision ; les lignes suivantes y sont calculées en 64 bits de mantisse. Le C garde la
 * simple précision.
 */
#include "render/software/raster/software_perspective_scan.h"

#include <math.h>
#include <stddef.h>
#include <string.h>

#include "game/data/kernel_workspaces.h"

FtPerspectiveScanTarget g_raster_perspective_target;

/* Mots de la zone de travail (octets), noms d'après leur emploi par le noyau. */
#define WS_INT(offset) (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + (offset)))
#define WS_FLOAT(offset) (*(float *)(g_raster_triangle_scan_workspace.bytes + (offset)))

#define REMAINING_TO_LEFT WS_INT(0)    /* Distance du dernier bloc au bord gauche (256e de pixel). */
#define BLOCK_COUNTDOWN WS_INT(4)      /* Blocs de 16 pixels restant à tracer. */
#define BLOCK_STEP WS_FLOAT(8)         /* 4096 : 16 pixels en 256e de pixel. */
#define TARGET_UV WS_INT(12)           /* u et v (16 bits chacun) à la fin du bloc en cours. */
#define START_U WS_INT(16)             /* u au bord droit, puis au premier pixel tracé. */
#define START_V WS_INT(20)             /* v au même point. */
#define ROUNDING_MAGIC WS_INT(32)      /* 1,5 × 2^23 : ajouté, il arrondit un flottant à l'entier. */
#define TAIL_PIXELS WS_INT(60)         /* Pixels après les blocs de 16 (1 à 16). */
#define SPAN_DU WS_INT(64)             /* u à gauche moins u à droite. */
#define SPAN_DV WS_INT(68)             /* v à gauche moins v à droite. */
#define LAST_LONG_ROW WS_INT(72)       /* Dernière ordonnée du bord court (256e de pixel). */
#define LONG_ROW WS_INT(76)            /* Ordonnée sur le bord long, depuis son sommet. */
#define LONG_LENGTH WS_FLOAT(80)       /* Longueur parcourue sur le bord long. */
#define LONG_LENGTH_STEP WS_FLOAT(84)  /* Longueur du bord long par 256e de pixel. */
#define SHORT_ROW WS_INT(88)           /* Ordonnée sur le bord court, depuis son sommet. */
#define SHORT_LENGTH WS_FLOAT(92)      /* Longueur parcourue sur le bord court. */
#define SHORT_LENGTH_STEP WS_FLOAT(96) /* Longueur du bord court par 256e de pixel. */
#define SHORT_X WS_INT(100)            /* Sommet du bord court : x, y, z, u, v. */
#define SHORT_Z WS_INT(108)
#define SHORT_U WS_INT(112)
#define SHORT_V WS_INT(116)
#define RIGHT_U WS_INT(120)            /* u et v au bord droit de la ligne. */
#define RIGHT_V WS_INT(124)
#define LONG_SLOPE WS_FLOAT(128)       /* Abscisse par 256e de pixel d'ordonnée, bord long. */
#define SHORT_SLOPE WS_FLOAT(132)      /* Même chose, bord court. */
#define LONG_LENGTH_Z WS_FLOAT(136)    /* Longueur × z du sommet bas / z du sommet haut, bord long. */
#define LONG_NEG_DZ WS_FLOAT(140)      /* −(z bas − z haut) / z haut, bord long. */
#define SHORT_LENGTH_Z WS_FLOAT(144)
#define SHORT_NEG_DZ WS_FLOAT(148)
#define LONG_DU WS_INT(152)            /* Écarts u, v, z le long des bords. */
#define LONG_DV WS_INT(156)
#define SHORT_DU WS_INT(160)
#define SHORT_DV WS_INT(164)
#define LONG_DZ WS_INT(168)
#define SHORT_DZ WS_INT(172)
#define LONG_EDGE_ON_RIGHT WS_INT(176) /* 1 : le bord long est à droite. */
#define IS_BLENDED WS_INT(188)         /* Bit 0 : triangle mélangé (type 21). */
#define LONG_X WS_INT(192)             /* Sommet du bord long : x, y, z, u, v. */
#define LONG_Y WS_INT(196)
#define LONG_Z WS_INT(200)
#define LONG_U WS_INT(204)
#define LONG_V WS_INT(208)
#define LEFT_U WS_INT(212)             /* u et v au bord gauche. */
#define LEFT_V WS_INT(216)
#define CURRENT_UV WS_INT(220)         /* u et v (16 bits chacun) au pixel en cours. */
#define START_X WS_INT(236)            /* Bord droit (256e de pixel), puis premier pixel tracé. */
#define SPAN_PIXELS WS_INT(244)        /* Pixels de la ligne. */
#define START_FRACTION WS_INT(256)     /* Distance du bord droit au premier pixel tracé. */
#define SPAN_LENGTH WS_INT(260)        /* Distance du bord droit au bord gauche visible. */
#define RIGHT_Z WS_INT(264)
#define LEFT_Z WS_INT(268)
#define LEFT_X WS_INT(280)             /* Bord gauche (256e de pixel). */
#define SPAN_WIDTH WS_INT(288)         /* Bord droit moins bord gauche. */
#define DEPTH_WIDTH WS_FLOAT(292)      /* Largeur × z gauche / z droit. */
#define DEPTH_SLOPE WS_FLOAT(296)      /* 1 − z gauche / z droit. */
#define SPAN_DZ WS_INT(300)

/** Une valeur du coprocesseur ; toujours un flottant simple précision exact, porté en double. */
typedef double X87;

/**
 * @brief Arrondit au flottant simple le plus proche value + error, error étant l'erreur exacte de value.
 * @param value Valeur calculée en double.
 * @param error Erreur exacte de value.
 * @return La valeur arrondie en simple précision, comme le coprocesseur réglé en 24 bits.
 */
static X87 round_single(double value, double error)
{
    float rounded = (float)value;
    float other;
    double middle;

    if (error == 0.0 || (double)rounded == value || value != value) {
        return rounded;
    }
    other = value > (double)rounded ? nextafterf(rounded, INFINITY) : nextafterf(rounded, -INFINITY);
    middle = ((double)rounded + (double)other) * 0.5;
    if (value != middle) {
        return rounded;
    }
    /* Égalité apparente : la valeur exacte est du côté de son erreur. */
    if (error > 0.0) {
        return rounded > other ? rounded : other;
    }
    return rounded < other ? rounded : other;
}

/**
 * @brief Addition du coprocesseur (fadd, fiadd).
 * @param a Premier terme.
 * @param b Second terme.
 * @return La somme, arrondie comme le coprocesseur.
 */
static X87 x87_add(X87 a, X87 b)
{
    double sum = a + b;
    double b_part = sum - a;
    double error = (a - (sum - b_part)) + (b - b_part);

    return round_single(sum, error);
}

/**
 * @brief Multiplication du coprocesseur (fmul, fimul).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return Le produit, arrondi comme le coprocesseur.
 */
static X87 x87_mul(X87 a, X87 b)
{
    double product = a * b;

    return round_single(product, fma(a, b, -product));
}

/**
 * @brief Division du coprocesseur (fdiv, fidiv).
 * @param a Dividende.
 * @param b Diviseur.
 * @return Le quotient, arrondi comme le coprocesseur.
 */
static X87 x87_div(X87 a, X87 b)
{
    double quotient = a / b;
    double remainder;

    if (b == 0.0 || quotient != quotient || quotient == INFINITY || quotient == -INFINITY) {
        return (float)quotient;
    }
    remainder = fma(-quotient, b, a);
    return round_single(quotient, b > 0.0 ? remainder : -remainder);
}

/**
 * @brief Entier le plus proche, pair en cas d'égalité (fistp).
 * @param value Valeur convertie.
 * @return L'entier ; hors limites : 0x80000000.
 */
static int32_t x87_to_int(X87 value)
{
    double nearest = nearbyint(value);

    if (!(nearest >= -2147483648.0 && nearest <= 2147483647.0)) {
        return (int32_t)0x80000000u;
    }
    return (int32_t)nearest;
}

/**
 * @brief Bits du flottant rangé en mémoire (fstp dword).
 * @param value Valeur rangée.
 * @return Les 32 bits du flottant simple.
 */
static uint32_t x87_bits(X87 value)
{
    float stored = (float)value;
    uint32_t bits;

    memcpy(&bits, &stored, sizeof(bits));
    return bits;
}

/**
 * @brief 1 / n en simple précision, n de 1 à 16 (table de ft_raster_initialize_triangle_scan).
 * @param n Diviseur.
 * @return L'inverse, ou 0 hors de 1 à 16.
 */
static X87 reciprocal(int32_t n)
{
    return n > 0 && n <= 16 ? (float)(1.0 / (double)n) : 0.0;
}

/**
 * @brief Valeur entière chargée dans le coprocesseur (fild).
 * @param value Entier.
 * @return Sa valeur.
 */
static X87 x87_int(int32_t value)
{
    return (double)value;
}

/**
 * @brief Pas de perspective t = k / (k × DEPTH_SLOPE + DEPTH_WIDTH).
 * @param k Position le long de la ligne.
 * @return Le pas t.
 */
static X87 perspective(X87 k)
{
    return x87_div(k, x87_add(x87_mul(k, DEPTH_SLOPE), DEPTH_WIDTH));
}

/**
 * @brief Pixels à pas constant (0x004541D4, opaques) : u porté par u_integer et l'octet haut de position, v
 *        par les 16 bits bas de position ; la retenue de la fraction de u passe dans u_integer.
 * @param pixel Pixel de droite, les suivants vers la gauche.
 * @param count Nombre de pixels.
 * @param page Page de texture.
 * @param position Coordonnées de départ (voir ci-dessus).
 * @param step Pas de position par pixel.
 * @param u_integer Partie entière de u.
 * @param u_step_integer Partie entière du pas de u.
 */
static void opaque_constant_pixels(uint8_t *pixel, int32_t count, const uint8_t *page, uint32_t position,
                                   uint32_t step, uint8_t u_integer, uint8_t u_step_integer)
{
    const uint8_t *page_base = page - ((uintptr_t)page & 0xFFFFu);
    uint8_t v_integer = (uint8_t)(position >> 8);

    while (count-- > 0) {
        uint64_t sum = (uint64_t)position + step;

        *pixel-- = page_base[((uint32_t)v_integer << 8) | u_integer];
        position = (uint32_t)sum;
        u_integer = (uint8_t)(u_integer + u_step_integer + (uint8_t)(sum >> 32));
        v_integer = (uint8_t)(position >> 8);
    }
}

/**
 * @brief Pixels à pas constant mélangés (0x0045457C) : u et v en 8.8 dans les deux moitiés de position.
 * @param pixel Pixel de droite, les suivants vers la gauche.
 * @param count Nombre de pixels.
 * @param page Page de texture.
 * @param blend Table de mélange.
 * @param position Coordonnées de départ.
 * @param step Pas de position par pixel.
 */
static void blended_constant_pixels(uint8_t *pixel, int32_t count, const uint8_t *page, const uint8_t *blend,
                                    uint32_t position, uint32_t step)
{
    while (count-- > 0) {
        uint32_t texel_index = ((position >> 24) & 0xFFu) | (position & 0xFF00u);
        uint8_t texel = page[texel_index];

        position += step;
        *pixel = blend[((uint32_t)texel << 8) | *pixel];
        --pixel;
    }
}

/**
 * @brief Seize pixels entre deux calculs de perspective (0x00453ED0, 0x00454308) : u (16 bits hauts) et v (16
 *        bits bas) avancent d'un seizième de l'écart. Le texel d'un pixel prend u avant le pas et v après, v
 *        étant d'abord reculé d'un pas.
 * @param pixel Pixel de droite, les suivants vers la gauche.
 * @param current Coordonnées de départ.
 * @param step Pas par pixel.
 * @param page Page de texture.
 * @param blend Table de mélange, ou NULL pour des pixels opaques.
 */
static void sixteen_pixels(uint8_t *pixel, uint32_t current, uint32_t step, const uint8_t *page, const uint8_t *blend)
{
    uint32_t walker = (current & 0xFFFF0000u) | ((current - step) & 0xFFFFu);
    int i;

    for (i = 0; i < 16; ++i) {
        uint32_t next = walker + step;
        uint8_t texel = page[(next & 0xFF00u) | (walker >> 24)];

        *pixel = blend != NULL ? blend[((uint32_t)texel << 8) | *pixel] : texel;
        --pixel;
        walker = next;
    }
}

/**
 * @brief Une ligne en perspective, du pixel de droite vers la gauche (0x00453DF8 opaque, 0x00454234
 *        mélangée).
 * @param first_pixel Pixel de droite de la ligne.
 */
static void draw_span(uint8_t *first_pixel)
{
    const FtPerspectiveScanTarget *target = &g_raster_perspective_target;
    const uint8_t *page = target->texture_page;
    const uint8_t *blend = (IS_BLENDED & 1) != 0 ? target->blend_table : NULL;
    int32_t count = SPAN_PIXELS;
    uint8_t *pixel = first_pixel;

    if (count <= 16) {
        /* Ligne courte (0x004540F3, 0x004545A3) : un seul calcul de perspective, au bord gauche. */
        X87 t = perspective(x87_int(SPAN_LENGTH));
        int32_t du;
        int32_t dv;

        SPAN_DU = x87_to_int(x87_mul(x87_int(SPAN_DU), t)) + (RIGHT_U - START_U);
        SPAN_DV = x87_to_int(x87_mul(x87_int(SPAN_DV), t)) + (RIGHT_V - START_V);
        du = x87_to_int(x87_mul(x87_int(SPAN_DU), reciprocal(count)));
        dv = x87_to_int(x87_mul(x87_int(SPAN_DV), reciprocal(count)));
        if (blend != NULL) {
            blended_constant_pixels(pixel, count, page, blend, (uint32_t)CURRENT_UV,
                                    ((uint32_t)du << 16) | ((uint32_t)dv & 0xFFFFu));
        } else {
            uint32_t uv = (uint32_t)CURRENT_UV;

            opaque_constant_pixels(pixel, count, page, ((uv << 8) & 0xFF000000u) | (uv & 0xFFFFu),
                                   ((uint32_t)du << 24) | ((uint32_t)dv & 0xFFFFu), (uint8_t)(uv >> 24),
                                   (uint8_t)((uint32_t)du >> 8));
        }
        return;
    }

    {
        /* Ligne longue : blocs de 16 pixels, puis le reste. */
        X87 k = x87_add(x87_int(START_FRACTION), BLOCK_STEP);
        X87 t = perspective(k);
        int32_t target_u = x87_to_int(x87_mul(t, x87_int(SPAN_DU))) + RIGHT_U;
        int32_t target_v = x87_to_int(x87_mul(t, x87_int(SPAN_DV))) + RIGHT_V;
        uint32_t current = (uint32_t)CURRENT_UV;
        X87 magic = x87_int(ROUNDING_MAGIC);
        X87 span_du = x87_int(SPAN_DU);
        X87 span_dv = x87_int(SPAN_DV);
        int32_t du;
        int32_t dv;

        BLOCK_COUNTDOWN = (int32_t)((uint32_t)(count - 1) >> 4);
        TAIL_PIXELS = ((count - 1) & 15) + 1;
        REMAINING_TO_LEFT = SPAN_LENGTH - (int32_t)(((uint32_t)BLOCK_COUNTDOWN << 12) + (uint32_t)START_FRACTION);
        for (;;) {
            uint32_t step;

            --BLOCK_COUNTDOWN;
            if (BLOCK_COUNTDOWN > 0) {
                k = x87_add(k, BLOCK_STEP);
            } else if (BLOCK_COUNTDOWN == 0) {
                k = x87_add(k, x87_int(REMAINING_TO_LEFT));
            } else {
                break;
            }
            TARGET_UV = (int32_t)(((uint32_t)target_u << 16) | ((uint32_t)target_v & 0xFFFFu));
            du = (int32_t)((uint32_t)target_u - (current >> 16)) >> 4;
            dv = (int32_t)((uint32_t)target_v - (current & 0xFFFFu)) >> 4;
            step = ((uint32_t)du << 16) | ((uint32_t)dv & 0xFFFFu);
            sixteen_pixels(pixel, current, step, page, blend);
            pixel -= 16;

            /* Perspective au bout du bloc suivant ; u et v arrondis par le nombre magique. */
            t = perspective(k);
            target_u = (int32_t)(x87_bits(x87_add(x87_mul(t, span_du), magic)) + (uint32_t)RIGHT_U);
            target_v = (int32_t)(x87_bits(x87_add(x87_mul(t, span_dv), magic)) + (uint32_t)RIGHT_V);
            current = (uint32_t)TARGET_UV;
        }

        CURRENT_UV = (int32_t)current;
        SPAN_DU = (int32_t)(((uint32_t)target_u & 0xFFFFu) - (current >> 16));
        SPAN_DV = (int32_t)(((uint32_t)target_v & 0xFFFFu) - (current & 0xFFFFu));
        count = TAIL_PIXELS;
        if (blend != NULL) {
            du = x87_to_int(x87_mul(x87_int(SPAN_DU), reciprocal(count)));
            dv = x87_to_int(x87_mul(x87_int(SPAN_DV), reciprocal(count)));
            blended_constant_pixels(pixel, count, page, blend, current,
                                    ((uint32_t)du << 16) | ((uint32_t)dv & 0xFFFFu));
        } else {
            uint32_t du_bits = x87_bits(x87_add(x87_mul(x87_int(SPAN_DU), reciprocal(count)), magic));
            uint32_t dv_bits = x87_bits(x87_add(x87_mul(x87_int(SPAN_DV), reciprocal(count)), magic));

            opaque_constant_pixels(pixel, count, page, ((current << 8) & 0xFFFF0000u) | (current & 0xFFFFu),
                                   (du_bits << 24) | (dv_bits & 0xFFFFu), (uint8_t)(current >> 24),
                                   (uint8_t)(du_bits >> 8));
        }
    }
}

/**
 * Trace les lignes d'une moitié de triangle préparée dans la zone de travail (0x0045390C).
 * Les calculs suivent ceux du coprocesseur réglé en simple précision par l'original.
 */
void ft_raster_scan_perspective_rows(void)
{
    const FtRenderFlatTarget *image = &g_raster_perspective_target.image;
    int32_t clip_min_x_fixed = (int32_t)((uint32_t)image->clip_min_x << 8);
    int32_t clip_max_x_fixed = (int32_t)((uint32_t)(image->clip_max_x + 1) << 8);
    uint8_t *row;

    if (SHORT_ROW > LAST_LONG_ROW) {
        return;
    }
    /* L'original part de la ligne au-dessus de la première ordonnée. */
    row = image->pixels + (size_t)(((uint32_t)(LONG_ROW + LONG_Y) >> 8) * (uint32_t)image->pitch) - image->pitch;
    for (;;) {
        X87 long_length = LONG_LENGTH;
        X87 r;
        int skip;

        START_X = x87_to_int(x87_add(x87_mul(x87_int(LONG_ROW), LONG_SLOPE), x87_int(LONG_X)));
        LEFT_X = x87_to_int(x87_add(x87_mul(x87_int(SHORT_ROW), SHORT_SLOPE), x87_int(SHORT_X)));
        r = x87_div(long_length, x87_add(x87_mul(long_length, LONG_NEG_DZ), LONG_LENGTH_Z));
        if (LONG_EDGE_ON_RIGHT == 0) {
            skip = START_X >= clip_max_x_fixed || clip_min_x_fixed > LEFT_X;
        } else {
            skip = START_X < clip_min_x_fixed || clip_max_x_fixed <= LEFT_X;
        }
        if (!skip && (START_X >> 8) - (LEFT_X >> 8) != 0) {
            X87 short_length = SHORT_LENGTH;
            X87 r_short;
            X87 depth_ratio;
            X87 t;
            int32_t edge;

            /* u, v, z sur le bord long puis sur le bord court. */
            START_U = x87_to_int(x87_add(x87_mul(x87_int(LONG_DU), r), x87_int(LONG_U)));
            START_V = x87_to_int(x87_add(x87_int(LONG_V), x87_mul(x87_int(LONG_DV), r)));
            RIGHT_Z = x87_to_int(x87_add(x87_int(LONG_Z), x87_mul(x87_int(LONG_DZ), r)));
            r_short = x87_div(short_length, x87_add(x87_mul(short_length, SHORT_NEG_DZ), SHORT_LENGTH_Z));
            LEFT_U = x87_to_int(x87_add(x87_mul(x87_int(SHORT_DU), r_short), x87_int(SHORT_U)));
            LEFT_V = x87_to_int(x87_add(x87_int(SHORT_V), x87_mul(x87_int(SHORT_DV), r_short)));
            LEFT_Z = x87_to_int(x87_add(x87_int(SHORT_Z), x87_mul(x87_int(SHORT_DZ), r_short)));
            if (LONG_EDGE_ON_RIGHT == 0) {
                int32_t keep;

                keep = RIGHT_Z; RIGHT_Z = LEFT_Z; LEFT_Z = keep;
                keep = START_X; START_X = LEFT_X; LEFT_X = keep;
                keep = START_U; START_U = LEFT_U; LEFT_U = keep;
                keep = START_V; START_V = LEFT_V; LEFT_V = keep;
            }

            /* Ligne : du bord droit (START_X) au bord gauche (LEFT_X), ramené dans la découpe. */
            SPAN_WIDTH = START_X - LEFT_X;
            RIGHT_U = START_U;
            RIGHT_V = START_V;
            depth_ratio = x87_div(x87_int(LEFT_Z), x87_int(RIGHT_Z));
            SPAN_DU = LEFT_U - START_U;
            SPAN_DV = LEFT_V - START_V;
            SPAN_DZ = LEFT_Z - RIGHT_Z;
            edge = LEFT_X;
            if (!(edge > clip_min_x_fixed)) {
                edge = clip_min_x_fixed + 16;
            }
            LEFT_X = edge;
            SPAN_LENGTH = START_X - (int32_t)(((uint32_t)edge & 0xFFFFFF00u) + 0x100u);
            DEPTH_WIDTH = (float)x87_mul(depth_ratio, x87_int(SPAN_WIDTH));
            DEPTH_SLOPE = (float)x87_add(-depth_ratio, 1.0);
            START_FRACTION = START_X & 0xFF;
            if (START_X >= clip_max_x_fixed) {
                int32_t right = START_X;

                START_X = clip_max_x_fixed;
                START_FRACTION = right - (int32_t)((uint32_t)clip_max_x_fixed & 0xFFFFFF00u);
            }
            t = perspective(x87_int(START_FRACTION));
            SPAN_PIXELS = (int32_t)(((uint32_t)START_X >> 8) - ((uint32_t)LEFT_X >> 8));
            if (SPAN_PIXELS > 0) {
                START_X = (int32_t)(((uint32_t)START_X & 0xFFFFFF00u) - 0x100u);
                START_U = x87_to_int(x87_add(x87_int(RIGHT_U), x87_mul(x87_int(SPAN_DU), t)));
                START_V = x87_to_int(x87_add(x87_int(RIGHT_V), x87_mul(x87_int(SPAN_DV), t)));
                CURRENT_UV = (int32_t)(((uint32_t)START_U << 16) | ((uint32_t)START_V & 0xFFFFu));
                if (!(START_X > clip_max_x_fixed) && !(SPAN_PIXELS > image->pitch)) {
                    draw_span(row + ((uint32_t)START_X >> 8));
                }
            }
        }

        /* Ligne suivante (0x00453AE7). */
        LONG_ROW += 0x100;
        SHORT_ROW += 0x100;
        LONG_LENGTH = (float)x87_mul(x87_int(LONG_ROW), LONG_LENGTH_STEP);
        SHORT_LENGTH = (float)x87_mul(x87_int(SHORT_ROW), SHORT_LENGTH_STEP);
        if (SHORT_ROW > LAST_LONG_ROW) {
            return;
        }
        row += image->pitch;
    }
}

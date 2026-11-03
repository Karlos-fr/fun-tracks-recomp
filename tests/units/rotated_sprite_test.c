/**
 * @file rotated_sprite_test.c
 * @brief Banc d'essai : sprites tournés en C (render/software) contre la chaîne d'origine.
 *
 * Référence : noyau de copie 0x00465CE5 (chemin avec transformation), noyau des coins 0x00468DA0,
 * tracé des triangles 0x0045CB80 et 0x0045D2A0 (C du decomp, render/software/
 * software_lookup_rasterization.c), noyaux d'arête 0x005D7A80-0x005D8597 et de ligne 0x0046804C
 * (assembleur du decomp, octets identiques à l'original après relocation).
 */
#include "render/software/ft_render_sprite.h"
#include "tests/units/unit_test.h"

#include <excpt.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Variables lues par la chaîne d'origine (définies dans software_renderer.c et
 * software_renderer_resource.c dans le jeu ; l'image et la découpe en pixels sont dans
 * sprite_blit_test.c). */
extern uint32_t g_render_mirror_pitch;
extern int32_t g_render_mirror_viewport_left;
extern int32_t g_render_mirror_viewport_top;
extern int32_t g_render_mirror_viewport_right;
extern int32_t g_render_mirror_viewport_bottom;
extern uint32_t g_render_mirror_buffer;
uint32_t g_render_mirror_viewport_left_fixed8;
uint32_t g_render_mirror_viewport_top_fixed8;
uint32_t g_render_mirror_viewport_right_fixed8;
uint32_t g_render_mirror_viewport_bottom_fixed8;
uint8_t *g_render_lookup_upper_edge;
uint8_t *g_render_lookup_long_edge;
uint8_t *g_render_lookup_lower_edge;
int32_t g_render_lookup_cleared_word;

/* Entrée des arêtes du tracé découpé : écrite seulement quand un triangle déborde. */
extern int32_t g_render_lookup_clipped_edge_input[10];

extern void ft_render_initialize_lookup_edge_buffers(void);
extern void ft_raster_blit_kernel(void);

/** Commande lue par le noyau (ESI) : mode, position, sprite, matrice. */
typedef struct KernelBlitCommand {
    uint32_t mode;
    const int32_t *position;
    const FtRenderSpriteSource *source;
    const int32_t *matrix;
} KernelBlitCommand;

/**
 * @brief Appelle le noyau d'origine (ESI = commande ; il garde tous les registres).
 * @param command Commande de copie.
 */
static void blit_with_kernel(const KernelBlitCommand *command)
{
    __asm {
        push esi
        mov esi, command
        call ft_raster_blit_kernel
        pop esi
    }
}

/**
 * @brief Même appel, protégé.
 * @param command Commande de copie.
 * @return 1, ou 0 si l'original lève une exception (division qui déborde).
 */
static int try_blit_with_kernel(const KernelBlitCommand *command)
{
    __try {
        blit_with_kernel(command);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    return 1;
}

/** Nombre de sprites essayés. */
#define TRIAL_COUNT 100000
/** Image d'essai : marge de 16 lignes et 16 colonnes autour de la zone 320 × 200. */
#define IMAGE_PITCH 352
#define IMAGE_ROWS 240
#define IMAGE_ORIGIN (16 * IMAGE_PITCH + 16)

/** @brief Banc des sprites tournés (voir unit_test.h). */
int ft_unit_test_rotated_sprite(void)
{
    uint8_t *page_allocation = (uint8_t *)malloc(4 * 65536 + 65536);
    uint8_t *table_allocation = (uint8_t *)malloc(65536 + 65536);
    uint8_t *page = (uint8_t *)(((uintptr_t)page_allocation + 0xFFFFu) & ~(uintptr_t)0xFFFFu);
    uint8_t *table = (uint8_t *)(((uintptr_t)table_allocation + 0xFFFFu) & ~(uintptr_t)0xFFFFu);
    static uint8_t image_kernel[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t image_c[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t image_before[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t background[IMAGE_PITCH * IMAGE_ROWS + 65536];
    int trial;
    int failures = 0;
    int skipped = 0;
    int clipped = 0;
    int drawn = 0;
    int index;

    for (index = 0; index < 4 * 65536; ++index) {
        page[index] = (uint8_t)ft_unit_random();
    }
    for (index = 0; index < 65536; ++index) {
        table[index] = (uint8_t)ft_unit_random();
    }
    for (index = 0; index < (int)sizeof(background); ++index) {
        background[index] = (uint8_t)ft_unit_random();
    }
    /* Tampons d'arête de l'original, mis à zéro comme ceux du C. */
    ft_render_initialize_lookup_edge_buffers();
    memset((void *)g_render_lookup_upper_edge, 0, 0x20D8);
    memset((void *)g_render_lookup_long_edge, 0, 0x20D8);
    memset((void *)g_render_lookup_lower_edge, 0, 0x20D8);

    for (trial = 0; trial < TRIAL_COUNT && failures < 5; ++trial) {
        FtRenderSpriteTarget target;
        FtRenderSpriteSource source;
        KernelBlitCommand command;
        int32_t position[2];
        int32_t matrix[4];
        int32_t left = (int32_t)(ft_unit_random() % 200);
        int32_t top = (int32_t)(ft_unit_random() % 200);
        int32_t width = 1 + (int32_t)(ft_unit_random() % 56);
        int32_t height = 1 + (int32_t)(ft_unit_random() % 56);
        double angle = (double)(ft_unit_random() % 62832) / 10000.0;
        double scale = 0.25 + (double)(ft_unit_random() % 3750) / 1000.0;
        int fractions = (ft_unit_random() % 4) == 0;

        /* Fond tiré une fois, pris à un décalage différent à chaque essai. */
        memcpy(image_kernel, background + ft_unit_random() % 65536, sizeof(image_kernel));
        memcpy(image_c, image_kernel, sizeof(image_c));
        memcpy(image_before, image_kernel, sizeof(image_before));
        target.pixels = image_c + IMAGE_ORIGIN;
        target.pitch = IMAGE_PITCH;
        target.left = (int32_t)(ft_unit_random() % 40);
        target.top = (int32_t)(ft_unit_random() % 30);
        target.right = 320 - (int32_t)(ft_unit_random() % 40);
        target.bottom = 200 - (int32_t)(ft_unit_random() % 30);
        /* Rectangle de la page : en texels entiers dans le jeu, fractions tirées parfois. */
        source.left_fixed8 = (left << 8) | (fractions ? (int32_t)(ft_unit_random() & 0xFF) : 0);
        source.top_fixed8 = (top << 8) | (fractions ? (int32_t)(ft_unit_random() & 0xFF) : 0);
        source.right_fixed8 = ((left + width) << 8) | (fractions ? (int32_t)(ft_unit_random() & 0xFF) : 0);
        source.bottom_fixed8 = ((top + height) << 8) | (fractions ? (int32_t)(ft_unit_random() & 0xFF) : 0);
        source.hotspot_x_fixed8 = (int32_t)(ft_unit_random() % ((uint32_t)width << 8));
        source.hotspot_y_fixed8 = (int32_t)(ft_unit_random() % ((uint32_t)height << 8));
        source.page = page + 65536 * (ft_unit_random() % 3);
        source.blend_table = table;
        position[0] = (int32_t)(ft_unit_random() % (440 << 8)) - (60 << 8);
        position[1] = (int32_t)(ft_unit_random() % (320 << 8)) - (60 << 8);
        /* Matrice du jeu (cosinus, sinus, sinus, cosinus) ; une fois sur deux, une rotation. */
        matrix[0] = (int32_t)(cos(angle) * scale * 65536.0);
        matrix[1] = (int32_t)(sin(angle) * scale * 65536.0);
        matrix[2] = (trial & 1) ? matrix[1] : -matrix[1];
        matrix[3] = matrix[0];

        g_render_mirror_buffer = (uint32_t)(uintptr_t)(image_kernel + IMAGE_ORIGIN);
        g_render_mirror_pitch = IMAGE_PITCH;
        g_render_mirror_viewport_left = target.left;
        g_render_mirror_viewport_top = target.top;
        g_render_mirror_viewport_right = target.right;
        g_render_mirror_viewport_bottom = target.bottom;
        g_render_mirror_viewport_left_fixed8 = (uint32_t)target.left << 8;
        g_render_mirror_viewport_top_fixed8 = (uint32_t)target.top << 8;
        g_render_mirror_viewport_right_fixed8 = (uint32_t)target.right << 8;
        g_render_mirror_viewport_bottom_fixed8 = (uint32_t)target.bottom << 8;
        memset(g_render_lookup_clipped_edge_input, 0, sizeof(g_render_lookup_clipped_edge_input));
        command.mode = 0;
        command.position = position;
        command.source = &source;
        command.matrix = matrix;
        if (!try_blit_with_kernel(&command)) {
            ++skipped;
            continue;
        }
        ft_render_blit_rotated_sprite(&target, position[0], position[1], &source, matrix);
        if (memcmp(image_before, image_kernel, sizeof(image_before)) != 0) {
            ++drawn;
        }
        if (g_render_lookup_clipped_edge_input[1] != 0) {
            ++clipped;
        }
        if (memcmp(image_kernel, image_c, sizeof(image_c)) != 0) {
            ft_unit_report("sprites tournés", trial, "sprite %ldx%ld en (%ld, %ld), matrice %ld %ld %ld %ld",
                           (long)width, (long)height, (long)(position[0] >> 8), (long)(position[1] >> 8),
                           (long)matrix[0], (long)matrix[1], (long)matrix[2], (long)matrix[3]);
            ++failures;
        }
    }
    free(page_allocation);
    free(table_allocation);
    if (skipped != 0) {
        ft_unit_report("sprites tournés", trial, "%d essais écartés : l'original lève une exception", skipped);
    }
    printf("  sprites tournés : %d tracés, %d triangles découpés\n", drawn, clipped);
    return ft_unit_summary("sprites tournés", trial, failures);
}

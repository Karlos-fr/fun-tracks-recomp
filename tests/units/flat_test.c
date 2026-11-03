/**
 * @file flat_test.c
 * @brief Banc d'essai : remplissage et triangle d'une couleur en C (render/software/ft_render_flat)
 * contre les noyaux d'origine des commandes de type 0 et 15 (tests/units/
 * flat_kernels_reference_asm.asm).
 */
#include "render/software/ft_render_flat.h"
#include "tests/units/unit_test.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Variables des noyaux d'origine (définies dans flat_kernels_reference_asm.asm). */
extern uint32_t g_raster_framebuffer;
extern uint32_t g_raster_shade_table;
extern int32_t g_raster_clip_min_x;
extern int32_t g_raster_clip_min_y;
extern int32_t g_raster_clip_max_x;
extern int32_t g_raster_clip_max_y;
extern uint32_t g_raster_framebuffer_pitch;
extern uint32_t g_raster_scanline_offsets[600];
extern uint32_t g_raster_reciprocal_table[0x3A9A];

extern void ft_raster_initialize_dispatch_entries(void);
extern void ft_bench_run_flat_command(const void *command);

/** Commande de type 15, telle que le noyau la lit. */
typedef struct FlatTriangleCommand {
    uint32_t type;
    int32_t vertices[3][3]; /* x, y (256e de pixel), mot non lu */
    uint32_t shade_row;
    uint32_t shade_column;
} FlatTriangleCommand;

/** Commande de type 0. */
typedef struct FillCommand {
    uint32_t type;
    uint32_t shade_row;
    uint32_t shade_column_fixed8;
} FillCommand;

/** Nombre d'essais par commande. */
#define TRIAL_COUNT 100000
#define IMAGE_PITCH 352
#define IMAGE_ROWS 240
#define IMAGE_ORIGIN (16 * IMAGE_PITCH + 16)

/**
 * @brief Ordonnée d'un sommet : souvent prise dans quelques valeurs, pour les côtés plats.
 * @return L'ordonnée.
 */
static int32_t random_ordinate(void)
{
    static const int32_t shared[4] = {40, 90, 91, 150};

    if (ft_unit_random() % 3 == 0) {
        return (shared[ft_unit_random() % 4] << 8) | (int32_t)(ft_unit_random() & 0xFF);
    }
    return (int32_t)(ft_unit_random() % (400u << 8)) - (100 << 8);
}

/** @brief Banc des tracés d'une couleur (voir unit_test.h). */
int ft_unit_test_flat(void)
{
    static uint8_t image_kernel[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t image_c[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t image_before[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t background[IMAGE_PITCH * IMAGE_ROWS + 65536];
    static uint8_t shade[65536 * 2];
    int trial;
    int failures = 0;
    int drawn = 0;
    int index;

    for (index = 0; index < (int)sizeof(shade); ++index) {
        shade[index] = (uint8_t)ft_unit_random();
    }
    for (index = 0; index < (int)sizeof(background); ++index) {
        background[index] = (uint8_t)ft_unit_random();
    }
    for (index = 0; index < 0x3A9A; ++index) {
        g_raster_reciprocal_table[index] = 0x10000u / (uint32_t)(index + 1) - 1u;
    }
    for (index = 0; index < 600; ++index) {
        g_raster_scanline_offsets[index] = (uint32_t)index * IMAGE_PITCH;
    }
    ft_raster_initialize_dispatch_entries();
    g_raster_framebuffer_pitch = IMAGE_PITCH;
    g_raster_framebuffer = (uint32_t)(uintptr_t)(image_kernel + IMAGE_ORIGIN);
    g_raster_shade_table = (uint32_t)(uintptr_t)shade;

    for (trial = 0; trial < 2 * TRIAL_COUNT && failures < 5; ++trial) {
        FtRenderFlatTarget target;
        int is_fill = trial >= TRIAL_COUNT;

        memcpy(image_kernel, background + ft_unit_random() % 65536, sizeof(image_kernel));
        memcpy(image_c, image_kernel, sizeof(image_c));
        memcpy(image_before, image_kernel, sizeof(image_before));
        target.pixels = image_c + IMAGE_ORIGIN;
        target.pitch = IMAGE_PITCH;
        target.clip_min_x = (int32_t)(ft_unit_random() % 60);
        target.clip_min_y = (int32_t)(ft_unit_random() % 60);
        target.clip_max_x = 319 - (int32_t)(ft_unit_random() % 60);
        target.clip_max_y = 199 - (int32_t)(ft_unit_random() % 60);
        g_raster_clip_min_x = target.clip_min_x;
        g_raster_clip_min_y = target.clip_min_y;
        g_raster_clip_max_x = target.clip_max_x;
        g_raster_clip_max_y = target.clip_max_y;
        if (is_fill) {
            FillCommand command;

            command.type = 0;
            command.shade_row = ft_unit_random();
            /* Octets 1 et 2 seulement : l'octet 3 sortirait de la table (nul dans le jeu). */
            command.shade_column_fixed8 = ft_unit_random() & 0x00FFFFFFu;
            if (ft_unit_random() % 2 == 0) {
                command.shade_column_fixed8 &= 0xFFFFu;
            }
            ft_bench_run_flat_command(&command);
            ft_render_fill_clip_rectangle(&target, ft_render_fill_shade_color(shade, command.shade_row,
                                                                              command.shade_column_fixed8));
        } else {
            FlatTriangleCommand command;
            int32_t xy[6];
            int vertex;

            command.type = 15;
            for (vertex = 0; vertex < 3; ++vertex) {
                command.vertices[vertex][0] = (int32_t)(ft_unit_random() % (520u << 8)) - (100 << 8);
                command.vertices[vertex][1] = random_ordinate();
                command.vertices[vertex][2] = 0;
                xy[vertex * 2] = command.vertices[vertex][0];
                xy[vertex * 2 + 1] = command.vertices[vertex][1];
            }
            command.shade_row = ft_unit_random();
            command.shade_column = ft_unit_random();
            ft_bench_run_flat_command(&command);
            ft_render_draw_flat_triangle(&target, xy,
                                         ft_render_flat_shade_color(shade, command.shade_row, command.shade_column));
        }
        if (memcmp(image_kernel, image_c, sizeof(image_c)) != 0) {
            ft_unit_report(is_fill ? "remplissage" : "triangles d'une couleur", trial, "découpe %ld,%ld-%ld,%ld",
                           (long)target.clip_min_x, (long)target.clip_min_y, (long)target.clip_max_x,
                           (long)target.clip_max_y);
            ++failures;
        } else if (!is_fill && memcmp(image_kernel, image_before, sizeof(image_before)) != 0) {
            ++drawn;
        }
    }
    printf("  triangles d'une couleur : %d tracés sur %d\n", drawn, TRIAL_COUNT);
    return ft_unit_summary("remplissage et triangles d'une couleur", trial, failures);
}

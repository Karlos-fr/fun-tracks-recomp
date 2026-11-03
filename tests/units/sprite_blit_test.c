/**
 * @file sprite_blit_test.c
 * @brief Banc d'essai : copie de sprites en C (render/software) contre le noyau assembleur d'origine.
 *
 * Origine de la référence : FUN_WIN.EXE 0x00465CE5 (render/software/
 * software_renderer_blit_runtime_asm.asm, octets identiques à l'original après relocation),
 * chemin sans transformation. Le noyau lit l'image et la découpe dans des variables globales du
 * moteur, définies ici.
 */
#include "render/software/ft_render_sprite.h"
#include "tests/units/unit_test.h"

#include <stdlib.h>
#include <string.h>

/* Variables lues par le noyau (définies dans software_renderer.c dans le jeu). */
uint32_t g_render_mirror_pitch;
int32_t g_render_mirror_viewport_left;
int32_t g_render_mirror_viewport_top;
int32_t g_render_mirror_viewport_right;
int32_t g_render_mirror_viewport_bottom;
uint32_t g_render_mirror_buffer;

/* Routine nommée par le module (préparation jamais appelée). */
void ft_render_initialize_sample_edge_buffers(void) { abort(); }

/** Commande lue par le noyau (ESI) : mode, position, sprite, transformation. */
typedef struct KernelBlitCommand {
    uint32_t mode;
    const int32_t *position;
    const FtRenderSpriteSource *source; /* Même disposition que les paramètres du jeu en 32 bits. */
    const void *transform;
} KernelBlitCommand;

extern void ft_raster_blit_kernel(void);

/**
 * @brief Appelle le noyau d'origine (ESI = commande).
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

/** Nombre de sprites essayés. */
#define TRIAL_COUNT 100000
/** Image d'essai : 320 × 200 avec une marge, pas de 352. */
#define IMAGE_PITCH 352
#define IMAGE_ROWS 240

/** @brief Banc des copies de sprites (voir unit_test.h). */
int ft_unit_test_sprite_blit(void)
{
    uint8_t *page_allocation = (uint8_t *)malloc(4 * 65536 + 65536);
    uint8_t *table_allocation = (uint8_t *)malloc(65536 + 65536);
    uint8_t *page = (uint8_t *)(((uintptr_t)page_allocation + 0xFFFFu) & ~(uintptr_t)0xFFFFu);
    uint8_t *table = (uint8_t *)(((uintptr_t)table_allocation + 0xFFFFu) & ~(uintptr_t)0xFFFFu);
    static uint8_t image_kernel[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t image_c[IMAGE_PITCH * IMAGE_ROWS];
    static uint8_t background[IMAGE_PITCH * IMAGE_ROWS + 65536];
    int trial;
    int failures = 0;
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
    for (trial = 0; trial < TRIAL_COUNT && failures < 5; ++trial) {
        FtRenderSpriteTarget target;
        FtRenderSpriteSource source;
        KernelBlitCommand command;
        int32_t position[2];
        int32_t left = (int32_t)(ft_unit_random() % 256);
        int32_t top = (int32_t)(ft_unit_random() % 200);
        int32_t width = 1 + (int32_t)(ft_unit_random() % 120);
        int32_t height = 1 + (int32_t)(ft_unit_random() % 56);

        /* Fond tiré une fois, pris à un décalage différent à chaque essai. */
        memcpy(image_kernel, background + ft_unit_random() % 65536, sizeof(image_kernel));
        memcpy(image_c, image_kernel, sizeof(image_c));
        /* Découpe tirée dans l'image (parfois réduite). */
        target.pixels = image_c;
        target.pitch = IMAGE_PITCH;
        target.left = (int32_t)(ft_unit_random() % 40);
        target.top = (int32_t)(ft_unit_random() % 30);
        target.right = 320 - (int32_t)(ft_unit_random() % 40);
        target.bottom = 200 - (int32_t)(ft_unit_random() % 30);
        /* Rectangle de la page : fractions tirées aussi (l'original n'en garde que les octets 1). */
        source.left_fixed8 = (left << 8) | (int32_t)(ft_unit_random() & 0xFF);
        source.top_fixed8 = top << 8;
        source.right_fixed8 = ((left + width) << 8) | (int32_t)(ft_unit_random() & 0xFF);
        source.bottom_fixed8 = ((top + height) << 8) | (int32_t)(ft_unit_random() & 0xFF);
        source.hotspot_x_fixed8 = (int32_t)(ft_unit_random() % (64 << 8)) - (32 << 8);
        source.hotspot_y_fixed8 = (int32_t)(ft_unit_random() % (64 << 8)) - (32 << 8);
        source.page = page + 65536 * (ft_unit_random() % 3);
        source.blend_table = table;
        position[0] = (int32_t)(ft_unit_random() % (420 << 8)) - (60 << 8);
        position[1] = (int32_t)(ft_unit_random() % (300 << 8)) - (60 << 8);

        g_render_mirror_buffer = (uint32_t)(uintptr_t)image_kernel;
        g_render_mirror_pitch = IMAGE_PITCH;
        g_render_mirror_viewport_left = target.left;
        g_render_mirror_viewport_top = target.top;
        g_render_mirror_viewport_right = target.right;
        g_render_mirror_viewport_bottom = target.bottom;
        command.mode = 0;
        command.position = position;
        command.source = &source;
        command.transform = NULL;
        blit_with_kernel(&command);
        ft_render_blit_sprite(&target, position[0], position[1], &source);
        if (memcmp(image_kernel, image_c, sizeof(image_c)) != 0) {
            ft_unit_report("copie de sprites", trial, "sprite %ldx%ld en (%ld, %ld)", (long)width, (long)height,
                           (long)(position[0] >> 8), (long)(position[1] >> 8));
            ++failures;
        }
    }
    free(page_allocation);
    free(table_allocation);
    return ft_unit_summary("copie de sprites", trial, failures);
}

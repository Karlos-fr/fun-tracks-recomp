/**
 * @file software_rasterizer_state64.c
 * @brief État du rastériseur en 64 bits (étape 8.6) : ce que l'assembleur d'origine définit et
 * prépare en 32 bits.
 *
 * En 32 bits, ces variables sont dans le module assembleur du distributeur
 * (software_rasterizer_command_dispatcher_asm.asm) : ft_raster_initialize_kernels (0x0044F1A0) pose
 * le pas et la hauteur de l'image, et chaque liste de commandes pose sa découpe. En 64 bits, le
 * module n'est pas construit ; ce fichier tient les mêmes valeurs pour le code en C.
 */
#include "game/data/kernel_workspaces.h"
#include "render/software/raster/software_rasterizer_command_list.h"
#include "render/world/world_scene.h"

/** Octets d'une ligne de l'image du rastériseur. */
int32_t g_raster_framebuffer_pitch;
/** Hauteur de l'image du rastériseur, en lignes (600 au plus). */
int32_t g_raster_framebuffer_height;
/** Bord gauche de la découpe (× 256). */
int32_t g_raster_clip_min_x_fixed;
/** Bord haut de la découpe (× 256). */
int32_t g_raster_clip_min_y_fixed;
/** Bord droit de la découpe, plus un (× 256). */
int32_t g_raster_clip_max_x_fixed;
/** Bord bas de la découpe, plus un (× 256). */
int32_t g_raster_clip_max_y_fixed;
/** Zone de travail des triangles en perspective (0x004B6308), avec ses mots initiaux : 1,5 × 2^23
 *  en +32 (nombre magique d'arrondi), 0x000F0000 en +48 et 0x00100000 en +52 ; 4096,0 en +8,
 *  posé en 32 bits par ft_raster_initialize_triangle_scan. */
FtTriangleScanWorkspace g_raster_triangle_scan_workspace = {{
    0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x80, 0x45, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x00, 0x00, 0xC0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x10, 0x00}};

/**
 * @brief Prépare le rastériseur pour une image (1 400 × 600 au plus) : noyau assembleur 0x0044F1A0 en 32
 *        bits, qui prend ses arguments dans EAX, EBX et ESI et remplit ses tables
 *        (voir software_rasterizer_command_list.h).
 */
void ft_raster_initialize_kernels(uint32_t width, uint32_t height, uint8_t *context)
{
    (void)context;
    if (width > 0x578u || height > 0x258u) {
        return;
    }
    g_raster_framebuffer_pitch = (int32_t)width;
    g_raster_framebuffer_height = (int32_t)height;
}

/**
 * @brief 64 bits : pose la découpe d'une liste de commandes, comme l'entrée du distributeur d'origine
 *        (0x0044F219) (voir software_rasterizer_command_list.h).
 */
void ft_raster_set_list_clip(int32_t min_x, int32_t min_y, int32_t max_x, int32_t max_y)
{
    g_raster_clip_min_x_fixed = min_x << 8;
    g_raster_clip_min_y_fixed = min_y << 8;
    g_raster_clip_max_x_fixed = (max_x + 1) << 8;
    g_raster_clip_max_y_fixed = (max_y + 1) << 8;
}

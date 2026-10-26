#ifndef FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H
#define FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H

#include "game/base_types.h"
#include "render/software/resource_memory.h"
#include "render/software/sprite_descriptor.h"

/** Nombre de poignées d'images du rendu logiciel. */
#define FT_SOFTWARE_RENDERER_HANDLE_COUNT 2000

/** Poignée d'une image du rendu logiciel : descripteur rangé (indice) et point d'origine. */
struct FtSoftwareRendererResourceHandle {
    uint32_t resource_id;            /**< Indice du descripteur (ft_render_manage_renderer_resource_descriptor), 0 si vide. */
    int32_t origin_x;            /**< Point d'origine de l'image, en 1/256 de pixel (0 pour un glyphe LFT). */
    int32_t origin_y;
};

int32_t ft_render_initialize_software_renderer_resource_handle_pool(void);
FtSoftwareRendererResourceHandle *ft_render_manage_software_renderer_resource_handle(
    const FtSpriteDescriptor *descriptor,
    FtSoftwareRendererResourceHandle *handle);

extern void ft_raster_configure_lookup_sampling_kernel(void);

/** Tampons d'arête (haut, longue, bas) du rasteriseur « lookup », voir software_lookup_rasterization.h. */
extern uint8_t *g_render_lookup_upper_edge;
extern uint8_t *g_render_lookup_long_edge;
extern uint8_t *g_render_lookup_lower_edge;
/** Tampons d'arête (haut, longue, bas) du rasteriseur « sample ». Origine : 0x0051AA5C, 0x0051AA60, 0x0051AA64. */
extern uint8_t *g_render_sample_upper_edge;
extern uint8_t *g_render_sample_long_edge;
extern uint8_t *g_render_sample_lower_edge;
extern int32_t g_render_lookup_edges_allocated;
extern int32_t g_render_sample_edges_allocated;
extern int32_t g_render_lookup_cleared_word;
/** Remis à zéro par ft_render_initialize_sample_edge_buffers ; aucune routine ne le lit. Origine : 0x0051AA50. */
extern int32_t g_render_sample_cleared_word;
/** Pile des poignées libres (les g_software_renderer_resource_free_handle_count premières). */
extern FtSoftwareRendererResourceHandle *g_software_renderer_resource_free_handles[FT_SOFTWARE_RENDERER_HANDLE_COUNT];
extern int32_t g_software_renderer_resource_free_handle_count;
/** Descripteur de travail rempli à chaque rangement d'image. */
extern struct FtRendererResourceDescriptor g_software_renderer_resource_descriptor_scratch;
extern FtSoftwareRendererResourceHandle g_software_renderer_resource_handles[FT_SOFTWARE_RENDERER_HANDLE_COUNT];

/** État du noyau de tracé de ligne « lookup » (données de software_rasterizer_lookup_span_runtime.asm) : retenue, pas, source et table. */
extern unsigned char g_render_lookup_span_carry;
extern uint32_t g_render_lookup_span_step;
extern uint8_t *g_render_lookup_span_source;
extern uint8_t *g_render_lookup_span_table;
#endif

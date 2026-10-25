#ifndef FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H
#define FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H

#include "base_types.h"

typedef struct FtSoftwareRendererResourceHandle {
    unsigned long resource_id;
    unsigned long descriptor_word_6;  /**< Mot 6 du descripteur d'image (0 pour un glyphe LFT). */
    unsigned long descriptor_word_7;  /**< Mot 7 du descripteur d'image. */
} FtSoftwareRendererResourceHandle;

long ft_render_initialize_software_renderer_resource_handle_pool(void);
FtSoftwareRendererResourceHandle *ft_render_manage_software_renderer_resource_handle(
    const unsigned long *descriptor,
    FtSoftwareRendererResourceHandle *handle);
int ft_render_manage_software_renderer_resource_descriptor(
    const void *descriptor,
    int index);
long ft_render_copy_software_renderer_resource_descriptor_deep(
    void *destination,
    long index);
long ft_render_release_software_renderer_resource_descriptor_copy(void *descriptor);
long ft_render_copy_software_renderer_resource_descriptor(
    unsigned long *destination,
    long index);
int ft_render_forward_resource_callback(unsigned int value);

/* External renderer and rasterizer dependencies. */
extern void ft_render_copy_renderer_resource_descriptor_by_index(
    unsigned long *destination,
    long index);
extern void ft_render_release_copied_renderer_resource_descriptor_allocations(
    void *descriptor);
extern long ft_render_manage_renderer_resource_descriptor(
    const void *descriptor,
    long index);
extern void ft_render_copy_renderer_resource_descriptor_deep_by_index(
    void *destination,
    long index);
long ft_render_resource_callback_returns_zero(
    unsigned long value);
extern void FtRuntimeConfigureSoftwareRasterizerLookupSamplingKernel(void);

/** Tampons d'arête (haut, longue, bas) du rasteriseur « lookup », voir software_lookup_rasterization.h. */
extern FtAddress32 g_render_lookup_upper_edge;
extern FtAddress32 g_render_lookup_long_edge;
extern FtAddress32 g_render_lookup_lower_edge;
/** Tampons d'arête (haut, longue, bas) du rasteriseur « sample ». Origine : 0x0051AA5C, 0x0051AA60, 0x0051AA64. */
extern FtAddress32 g_render_sample_upper_edge;
extern FtAddress32 g_render_sample_long_edge;
extern FtAddress32 g_render_sample_lower_edge;
extern long g_render_lookup_edges_allocated;
extern long g_render_sample_edges_allocated;
extern long g_render_lookup_cleared_word;
/** Remis à zéro par ft_render_initialize_sample_edge_buffers ; aucune routine ne le lit. Origine : 0x0051AA50. */
extern long g_render_sample_cleared_word;
extern FtAddress32 g_software_renderer_resource_free_slot_table_anchor[2000];
extern FtAddress32 g_software_renderer_resource_free_slot_cursor;
extern unsigned long g_software_renderer_resource_handle_pool_anchor[6000];

/** État du noyau de tracé de ligne « lookup » (données de software_rasterizer_lookup_span_runtime.asm) : retenue, pas, source et table. */
extern unsigned char g_render_lookup_span_carry;
extern unsigned long g_render_lookup_span_step;
extern FtAddress32 g_render_lookup_span_source;
extern FtAddress32 g_render_lookup_span_table;
#endif

/* World code of the original: scene, memory pools, spatial grid, indexed
 * texture preparation, renderer geometry and renderer commands, one source
 * file, bodies 0x00446800-0x0044F19D in address order.
 * Proof (2026-10-22/23): the uninitialized zone of the original .data
 * (0x004BCC40-0x00525BF0) holds the .bss sections of the objects in LINK pull
 * order, one object per block, then the COMMON symbols (0x00525E58-0x005C80A8).
 * MSVC 4.2 puts only uninitialized `static` variables in .bss (a zero
 * initializer goes to .data, an uninitialized extern becomes COMMON), so every
 * datum of the block 0x004CDBA8-0x0050DE0C is a file static; it is read and
 * written only by the routines below (scene: palette table 0x004CDD18 and
 * sampler accumulator 0x0050DD4C; geometry and commands: the rest, interleaved
 * at 4-byte granularity) and is bounded by race_render_runtime's statics
 * (0x004CD8A8+768) and directinput_backend's (0x0050DE10). The constant pool
 * 0x0047ADC0-0x0047AEBF holds each value once, in first-use order of these
 * routines. The sampler 0x00448A40, referenced by nothing, is placed by LINK
 * with its object after ft_scene_find_nearest_palette_color_index.
 * MSVC 4.2 orders a file's .bss statics by name, not by declaration (measured
 * on this toolchain), so the static block below is declared in original
 * address order for reading and compared member by member.
 * MSVC 4.2 /O2 /G5. */
#include <math.h>
#include "reconstruction/global_data_links.h"
#include "renderer/software_render_parameters.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "renderer/world_scene.h"
#include "render/ft_render_scene.h"
#include "platform/ft_fs.h"

/*
 * Variables static de fichier du bloc .bss d'origine 0x004CDBA8-0x0050DE0C, dans l'ordre des
 * adresses d'origine. Chaque émetteur de triangles de commandes garde ses intermédiaires dans
 * ses propres variables (comme l'original) ; le préfixe nomme la routine :
 *   s_plain17_       ft_scene_emit_triangle_command_bucket_payloads (type 17, détail fixe) ;
 *   s_detail17_      ft_scene_emit_type17_triangle_command_buckets (type 17, détail calculé) ;
 *   s_texel17_       ft_scene_rasterize_world_renderer_triangle_variant_dd_90 (type 17 ou 22) ;
 *   s_depth17_       ft_scene_emit_depth_interpolated_type17_triangle_command_buckets (20 ou 17) ;
 *   s_texel_depth17_ ft_scene_emit_resource_detail_interpolated_triangle_commands ;
 *   s_depth21_       ft_scene_process_renderer_opcode21 (seau rapproché de 80) ;
 *   s_texel_depth21_ ft_scene_emit_biased_resource_detail_triangle_commands (seau rapproché de 80).
 * Le suffixe dit le rôle : vertices (copie de la table des sommets projetés), first_offset,
 * second_offset, third_offset (indices x3 des sommets du triangle), clip_extent (extrême courant
 * du test de découpe ; plain17, detail17 et texel17 y rangent ensuite l'aire signée),
 * orientation (aire signée après le masque d'orientation), bucket (seau de profondeur, somme des
 * profondeurs / 16 bornée à 0..5999), screen_area (aire écran x1,5 en 1/256), detail_slot
 * (indice -5 à -2 de la ressource de détail, choisi par comparaison des aires écran et texture),
 * world_kind (mot +30 de l'enregistrement du monde), average_depth et depth_factor (rapprochement
 * des profondeurs vers leur moyenne, facteur (720 - seau) / 240), third_depth, payload (charge
 * utile en cours), texel_column et texel_row (u >> 14 et v >> 14 du premier sommet, type 22).
 * Les s_view_ servent à la projection et au rejet par la pyramide de vue.
 */
/* Origine : 0x004CDBA8 g_FtObservedAbsoluteData_004CDBA8+0x0. */
static int32_t s_texel_depth17_detail_slot;
/* Origine : 0x004CDBAC g_FtObservedAbsoluteData_004CDBA8+0x4. */
static int32_t s_texel_depth21_orientation;
/* Origine : 0x004CDBB0 g_FtObservedAbsoluteData_004CDBA8+0x8. */
static int32_t s_depth17_third_depth;
/* Origine : 0x004CDBB4 g_FtObservedAbsoluteData_004CDBA8+0xc. */
static int32_t s_texel_depth17_second_offset;
/* Origine : 0x004CDBBC g_FtObservedAbsoluteData_004CDBBC. */
static int32_t s_view_center_x_fixed8;
/* Origine : 0x004CDBC0 g_FtObservedAbsoluteData_004CDBC0. */
static int32_t s_depth17_second_offset;
/* Origine : 0x004CDBC4 g_FtObservedAbsoluteData_004CDBC4. */
static int32_t s_depth17_first_offset;
/* Origine : 0x004CDBC8 g_FtObservedAbsoluteData_004CDBC8. */
static int32_t s_detail17_bucket;
/* Origine : 0x004CDBCC g_FtObservedAbsoluteData_004CDBCC. */
static int32_t s_texel_depth21_vertices;
/* Origine : 0x004CDBD0 g_FtObservedAbsoluteData_004CDBD0. */
static int32_t s_texel_depth17_average_depth;
/* Origine : 0x004CDBD4 g_FtObservedAbsoluteData_004CDBD4. */
static int32_t s_detail17_second_offset;
/* Origine : 0x004CDBD8 g_FtObservedAbsoluteData_004CDBD8. */
static int32_t s_plain17_first_offset;
/* Origine : 0x004CDBDC g_FtObservedAbsoluteData_004CDBDC. */
static int32_t s_texel_depth21_texel_row;
/* Origine : 0x004CDBE0 g_FtObservedAbsoluteData_004CDBE0. */
static int32_t s_plain17_third_offset;
/* Origine : 0x004CDBE4 g_FtObservedAbsoluteData_004CDBE4. */
static int32_t s_depth17_vertices;
/* Origine : 0x004CDBE8 g_FtObservedAbsoluteData_004CDBE8. */
static int32_t s_view_center_y_fixed8;
/* Origine : 0x004CDBEC g_FtObservedAbsoluteData_004CDBEC. */
static int32_t s_texel_depth17_vertices;
/* Origine : 0x004CDBF0 g_FtObservedAbsoluteData_004CDBF0. */
static int32_t s_texel_depth21_third_depth;
/* Origine : 0x004CDBF4 g_FtObservedAbsoluteData_004CDBF4. */
static int32_t s_depth17_average_depth;
/* Origine : 0x004CDC1C g_FtObservedAbsoluteData_004CDC1C. */
static int32_t s_plain17_vertices;
/* Origine : 0x004CDC20 g_FtObservedAbsoluteData_004CDC20. */
static int32_t s_view_cache_scale_y;
/* Origine : 0x004CDC24 g_FtObservedAbsoluteData_004CDC24. */
static int32_t s_view_cache_clip_max_y;
/* Origine : 0x004CDC28 g_FtRendererCurrentResourceData. */
static FtAddress32 g_render_current_resource_data;
/* Origine : 0x004CDC2C g_FtObservedAbsoluteData_004CDC2C. */
static int32_t s_texel17_bucket;
/* Origine : 0x004CDC30 g_FtObservedAbsoluteData_004CDC30. */
static int32_t s_texel17_first_offset;
/* Origine : 0x004CDC34 g_FtObservedAbsoluteData_004CDC34. */
static int32_t s_depth17_clip_extent;
/* Origine : 0x004CDC38 g_FtObservedAbsoluteData_004CDC38. */
static int32_t s_texel_depth21_detail_slot;
/* Origine : 0x004CDC3C g_FtObservedAbsoluteData_004CDC3C. */
static int32_t s_depth21_vertices;
/* Origine : 0x004CDC40 g_FtObservedAbsoluteData_004CDC40. */
static int32_t s_texel17_second_offset;
/* Origine : 0x004CDC44 g_FtObservedAbsoluteData_004CDC44. */
static int32_t s_depth21_bucket;
/* Origine : 0x004CDC48 g_FtObservedAbsoluteData_004CDC48. */
static int32_t s_detail17_third_offset;
/* Origine : 0x004CDC4C g_FtObservedAbsoluteData_004CDC4C. */
static int32_t s_depth21_clip_extent;
/* Origine : 0x004CDC50 g_FtObservedAbsoluteData_004CDC50. */
static int32_t s_texel_depth21_first_offset;
/* Origine : 0x004CDC54 g_FtObservedAbsoluteData_004CDC54. */
static int32_t s_texel_depth17_clip_extent;
/* Origine : 0x004CDC58 g_FtObservedAbsoluteData_004CDC58. */
static int32_t s_texel_depth21_screen_area;
/* Origine : 0x004CDC5C g_FtObservedAbsoluteData_004CDC5C. */
static int32_t s_depth17_screen_area;
/* Fixed-point 3x3 rotation coefficients of the polygon projection. */
/* Origine : 0x004CDC60 g_FtObservedAbsoluteData_004CDC60. */
static int32_t s_view_fixed_matrix[9];
/* Origine : 0x004CDC84 g_FtRendererBucketNodeAllocationCursor. */
static FtAddress32 g_render_bucket_node_allocation_cursor;
/* Origine : 0x004CDC88 g_FtObservedAbsoluteData_004CDC88+0x0. */
static int32_t s_depth21_third_offset;
/* Origine : 0x004CDC8C g_FtObservedAbsoluteData_004CDC88+0x4. */
static int32_t s_detail17_first_offset;
/* Origine : 0x004CDC90 g_FtObservedAbsoluteData_004CDC88+0x8. */
static int32_t s_texel_depth17_third_depth;
/* Origine : 0x004CDC94 g_FtObservedAbsoluteData_004CDC88+0xc. */
static int32_t s_detail17_clip_extent;
/* Origine : 0x004CDC98 g_FtObservedAbsoluteData_004CDC88+0x10. */
static int32_t s_depth21_world_kind;
/* Origine : 0x004CDC9C g_FtObservedAbsoluteData_004CDC88+0x14. */
static int32_t s_texel_depth21_clip_extent;/* Normales des quatre plans latéraux de la pyramide de vue (x 262144), puis le point d'origine (cinquième vecteur), en repère caméra ; les deux derniers éléments ne servent que de borne à la boucle de rotation. Origine : 0x004CDCA0 g_FtObservedAbsoluteData_004CDC88+0x18. */
static float s_view_plane_vectors[17];
/* Origine : 0x004CDCDC g_FtObservedAbsoluteData_004CDC88+0x54. */
static int32_t s_texel_depth21_world_kind;
/* Origine : 0x004CDCE0 g_FtObservedAbsoluteData_004CDC88+0x58. */
static int32_t s_texel_depth21_second_offset;/* Matrice de rotation 3x3 de la caméra en flottants (mise à l'échelle de la projection pour le tracé des polygones). Origine : 0x004CDCE8 g_FtObservedAbsoluteData_004CDCE8+0x0. */
static float s_view_rotation[9];
/* Origine : 0x004CDD0C g_FtObservedAbsoluteData_004CDCE8+0x24. */
static int32_t s_detail17_vertices;
/* Origine : 0x004CDD10 g_FtObservedAbsoluteData_004CDCE8+0x28. */
static int32_t s_depth21_first_offset;
/* Origine : 0x004CDD18 g_FtPaletteConversionTable. */
static uint8_t g_palette_conversion_table[262144];
/* Origine : 0x0050DD18 g_FtObservedAbsoluteData_0050DD18+0x0. */
static float s_depth17_depth_factor;
/* Origine : 0x0050DD1C g_FtObservedAbsoluteData_0050DD18+0x4. */
static int32_t s_depth17_bucket;
/* Origine : 0x0050DD20 g_FtObservedAbsoluteData_0050DD18+0x8. */
static int32_t s_depth21_third_depth;
/* Origine : 0x0050DD24 g_FtObservedAbsoluteData_0050DD18+0xc. */
static int32_t s_depth17_world_kind;
/* Origine : 0x0050DD28 g_FtRendererCurrentWorldRecord. */
static FtAddress32 g_render_current_world_record;
/* Origine : 0x0050DD2C g_FtObservedAbsoluteData_0050DD2C. */
static int32_t s_view_cache_clip_min_y;
/* Origine : 0x0050DD30 g_FtObservedAbsoluteData_0050DD30. */
static int32_t s_detail17_detail_slot;
/* Origine : 0x0050DD34 g_FtObservedAbsoluteData_0050DD34. */
static int32_t s_texel17_third_offset;
/* Origine : 0x0050DD38 g_FtObservedAbsoluteData_0050DD38. */
static int32_t s_texel_depth17_texel_column;
/* Origine : 0x0050DD3C g_FtObservedAbsoluteData_0050DD3C. */
static int32_t s_depth17_orientation;
/* Origine : 0x0050DD40 g_FtObservedAbsoluteData_0050DD40. */
static int32_t s_texel17_clip_extent;
/* Origine : 0x0050DD44 g_FtObservedAbsoluteData_0050DD44. */
static float s_texel_depth17_depth_factor;
/* Origine : 0x0050DD48 g_FtObservedAbsoluteData_0050DD48. */
static int32_t s_depth17_detail_slot;
/* Origine : 0x0050DD4C g_FtRandomMemorySampleAccumulator. */
static int32_t g_scene_random_memory_sample_accumulator;
/* Origine : 0x0050DD50 g_FtObservedAbsoluteData_0050DD50+0x0. */
static int32_t s_texel_depth17_screen_area;
/* Origine : 0x0050DD54 g_FtObservedAbsoluteData_0050DD50+0x4. */
static int32_t s_texel_depth21_average_depth;
/* Origine : 0x0050DD58 g_FtObservedAbsoluteData_0050DD50+0x8. */
static int32_t s_texel_depth17_bucket;
/* Origine : 0x0050DD60 g_FtObservedAbsoluteData_0050DD60+0x0. */
static int32_t s_texel_depth21_texel_column;
/* Origine : 0x0050DD64 g_FtObservedAbsoluteData_0050DD60+0x4. */
static int32_t s_depth21_average_depth;
/* Origine : 0x0050DD68 g_FtObservedAbsoluteData_0050DD60+0x8. */
static int32_t s_view_cache_clip_max_x;
/* Origine : 0x0050DD6C g_FtRasterizerFlagByOffset50DD6C. */
static int32_t s_command_list_remaining;
/* Origine : 0x0050DD70 g_FtObservedAbsoluteData_0050DD70+0x0. */
static int32_t s_texel17_screen_area;
/* Origine : 0x0050DD74 g_FtObservedAbsoluteData_0050DD70+0x4. */
static int32_t s_texel_depth17_world_kind;
/* Origine : 0x0050DD78 g_FtObservedAbsoluteData_0050DD70+0x8. */
static int32_t s_plain17_payload;
/* Origine : 0x0050DD7C g_FtObservedAbsoluteData_0050DD70+0xc. */
static int32_t s_texel_depth17_first_offset;
/* Origine : 0x0050DD80 g_FtObservedAbsoluteData_0050DD70+0x10. */
static int32_t s_texel17_texel_column;
/* Origine : 0x0050DD84 g_FtObservedAbsoluteData_0050DD70+0x14. */
static int32_t s_depth21_screen_area;
/* Origine : 0x0050DD88 g_FtObservedAbsoluteData_0050DD70+0x18. */
static int32_t s_view_cache_clip_min_x;
/* Origine : 0x0050DD8C g_FtRendererCurrentTripletTableBase. */
static FtAddress32 g_render_current_triplet_table_base;
/* Origine : 0x0050DD90 g_FtObservedAbsoluteData_0050DD90+0x0. */
static int32_t s_plain17_clip_extent;
/* Origine : 0x0050DD94 g_FtObservedAbsoluteData_0050DD90+0x4. */
static int32_t s_plain17_second_offset;
/* Origine : 0x0050DD98 g_FtObservedAbsoluteData_0050DD90+0x8. */
static float s_texel_depth21_depth_factor;
/* Origine : 0x0050DD9C g_FtObservedAbsoluteData_0050DD90+0xc. */
static int32_t s_depth21_second_offset;
/* Origine : 0x0050DDA0 g_FtObservedAbsoluteData_0050DD90+0x10. */
static int32_t s_texel17_detail_slot;
/* Origine : 0x0050DDA4 g_FtObservedAbsoluteData_0050DD90+0x14. */
static int32_t s_view_cache_scale_x;
/* Origine : 0x0050DDA8 g_FtObservedAbsoluteData_0050DD90+0x18. */
static int32_t s_depth17_third_offset;
/* Origine : 0x0050DDAC g_FtObservedAbsoluteData_0050DD90+0x1c. */
static int32_t s_depth21_detail_slot;
/* Origine : 0x0050DDB0 g_FtObservedAbsoluteData_0050DD90+0x20. */
static int32_t s_detail17_payload;
/* Origine : 0x0050DDB4 g_FtObservedAbsoluteData_0050DD90+0x24. */
static int32_t s_plain17_bucket;
/* Origine : 0x0050DDB8 g_FtObservedAbsoluteData_0050DD90+0x28. */
static int32_t s_texel_depth21_bucket;
/* Origine : 0x0050DDBC g_FtObservedAbsoluteData_0050DD90+0x2c. */
static int32_t s_detail17_screen_area;
/* Origine : 0x0050DDC0 g_FtObservedAbsoluteData_0050DD90+0x30. */
static int32_t s_texel_depth17_payload;
/* Origine : 0x0050DDC4 g_FtObservedAbsoluteData_0050DD90+0x34. */
static int32_t s_texel_depth21_third_offset;
/* Origine : 0x0050DDC8 g_FtObservedAbsoluteData_0050DD90+0x38. */
static int32_t s_view_translation_x;
/* Origine : 0x0050DDCC g_FtObservedAbsoluteData_0050DD90+0x3c. */
static int32_t s_depth21_orientation;
/* Origine : 0x0050DDD0 g_FtObservedAbsoluteData_0050DD90+0x40. */
static int32_t s_texel17_payload;
/* Origine : 0x0050DDD8 g_FtObservedAbsoluteData_0050DDD8. */
static int32_t s_texel_depth17_orientation;
/* Origine : 0x0050DDDC g_FtRendererCurrentCommandCursor. */
static FtAddress32 g_render_current_command_cursor;
/* Origine : 0x0050DDE0 g_FtObservedAbsoluteData_0050DDE0+0x0. */
static int32_t s_view_translation_y;
/* Origine : 0x0050DDE4 g_FtObservedAbsoluteData_0050DDE0+0x4. */
static int32_t s_texel17_vertices;
/* Origine : 0x0050DDE8 g_FtObservedAbsoluteData_0050DDE0+0x8. */
static float s_depth21_depth_factor;
/* Origine : 0x0050DDEC g_FtObservedAbsoluteData_0050DDE0+0xc. */
static int32_t s_texel_depth17_texel_row;
/* Origine : 0x0050DDF0 g_FtObservedAbsoluteData_0050DDE0+0x10. */
static int32_t s_depth21_payload;
/* Origine : 0x0050DDF4 g_FtObservedAbsoluteData_0050DDE0+0x14. */
static int32_t s_texel_depth21_payload;
/* Origine : 0x0050DDF8 g_FtObservedAbsoluteData_0050DDE0+0x18. */
static int32_t s_depth17_payload;
/* Origine : 0x0050DDFC g_FtObservedAbsoluteData_0050DDE0+0x1c. */
static int32_t s_view_depth_bias;
/* Origine : 0x0050DE00 g_FtObservedAbsoluteData_0050DDE0+0x20. */
static int32_t s_texel_depth17_third_offset;
/* Origine : 0x0050DE04 g_FtObservedAbsoluteData_0050DDE0+0x24. */
static int32_t s_view_translation_z;
/* Origine : 0x0050DE08 g_FtObservedAbsoluteData_0050DDE0+0x28. */
static int32_t s_texel17_texel_row;

/* World scene, memory pools and spatial grid. */

/* Origine : 0x00446800 RenderCurrentWorldScene. */
/*
 * Updates fixed clipping limits, runs the enabled world-renderer stages, flushes
 * spatial bucket payloads, and advances the random memory sampler counter.
 *
 * Parameters: none.
 * Returns: current world record output pool base.
 */
FtAddress32 ft_scene_render_current_world_scene(void)
{
    int32_t *renderer_state;
    int32_t bucket_index;
    int32_t *bucket_head;
    FtRendererBucketNodeForScene *node;
    int32_t output_index;
    int32_t descriptor_index;
    int32_t region_count;
    int32_t iteration_count;
    signed char *region_base;
    int32_t region_size;

    g_raster_clip_min_x_fixed = g_software_render_parameters.viewport_left << 8;
    g_raster_clip_min_y_fixed = g_software_render_parameters.viewport_top << 8;
    g_raster_clip_max_x_fixed = (g_software_render_parameters.viewport_right + 1) << 8;
    g_raster_clip_max_y_fixed = (g_software_render_parameters.viewport_bottom + 1) << 8;

    renderer_state = (int32_t *)g_world_renderer_state;
    if (renderer_state[14] != 0) {
        ft_scene_update_orientation_angles();
        renderer_state = (int32_t *)g_world_renderer_state;
    }
    if (renderer_state[15] != 0) {
        ft_scene_build_world_renderer_view_transform();
        renderer_state = (int32_t *)g_world_renderer_state;
    }
    if (renderer_state[16] != 0) {
        ft_scene_build_world_renderer_polygon_commands();
        renderer_state = (int32_t *)g_world_renderer_state;
    }
    if (renderer_state[20] != 0) {
        ft_scene_dispatch_world_renderer_command_lists();
        renderer_state = (int32_t *)g_world_renderer_state;
    }

    output_index = 0;
    if (renderer_state[21] != 0) {
        bucket_index = 5999;
        bucket_head = (int32_t *)g_gfx_spatial_bucket_head_table_base + 5999;
        do {
            node = (FtRendererBucketNodeForScene *)*bucket_head;
            if (node != 0) {
                ((FtAddress32 *)g_world_record_pool_base)[output_index++] = node->payload;
                while (node->next != 0) {
                    node = (FtRendererBucketNodeForScene *)node->next;
                    ((FtAddress32 *)g_world_record_pool_base)[output_index++] = node->payload;
                }
            }
            *bucket_head = 0;
            bucket_head--;
            bucket_index--;
        } while (bucket_index >= 0);
        ((FtAddress32 *)g_world_record_pool_base)[output_index] = 0;
    }

    /* Sample random bytes of the world memory regions: 40 rounds during
     * the first frames, then 2 per frame. */
    if (g_scene_memory_sample_frame != 0) {
        if (g_scene_memory_sample_frame < 10) {
            region_count = g_world_memory_pool_descriptor_count / 2;
            if (region_count > 0) {
                iteration_count = 40;
                do {
                    descriptor_index = rand() % region_count;
                    region_base = (signed char *)g_world_memory_region_descriptors[descriptor_index].base;
                    region_size = g_world_memory_region_descriptors[descriptor_index].size;
                    g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
                    g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
                    g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
                } while (--iteration_count != 0);
            }
        } else {
            region_count = g_world_memory_pool_descriptor_count / 2;
            if (region_count > 0) {
                iteration_count = 2;
                do {
                    descriptor_index = rand() % region_count;
                    region_base = (signed char *)g_world_memory_region_descriptors[descriptor_index].base;
                    region_size = g_world_memory_region_descriptors[descriptor_index].size;
                    g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
                    g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
                    g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
                } while (--iteration_count != 0);
            }
        }
        g_scene_memory_sample_frame++;
    }

    if (g_scene_memory_sample_frame == 100) {
        g_scene_memory_sample_frame = 0;
    }

    return g_world_record_pool_base;
}


/* Origine : 0x00446A00 InitializeWorldMemoryPools. */
/* Allocate the shared pools, register owned allocations, set defaults and build
 * 8100 sine samples. No parameters; return the renderer state, or zero. */
void *__cdecl ft_scene_initialize_world_memory_pools(void)
{
    FtAddress32 *owned;
    FtAddress32 *regions;
    uint32_t *state;
    float *sines;
    FtAddress32 sine_allocation, renderer_allocation, twelve_allocation, thousand_allocation;
    int32_t angle, descriptor_slot, owned_count;

    g_world_owned_allocation_table=(FtAddress32)calloc(5000,4);
    g_world_owned_allocation_count=0;
    g_world_dword_pool1500=(FtAddress32)calloc(1500,4);
    g_world_dword_pool3000=(FtAddress32)calloc(3000,4);
    {
        FtAddress32 bucket_allocation;
        bucket_allocation = (FtAddress32)calloc(6200,4);
        descriptor_slot=g_world_memory_pool_descriptor_count;
        ++descriptor_slot;
        ++descriptor_slot;
        g_gfx_spatial_bucket_head_table_base = bucket_allocation;
        g_world_memory_pool_descriptor_count=descriptor_slot;
        regions=(FtAddress32 *)g_world_memory_region_descriptors;
        regions[descriptor_slot-2]=bucket_allocation;
        regions[descriptor_slot-1]=6800;
        memset((void *)bucket_allocation,0,6000*4);
    }
    g_world_renderer_state=(FtAddress32)calloc(1,168);
    g_world_twelve_byte_record_pool=(FtAddress32)calloc(20000,12);
    g_world_eight_byte_record_pool=(FtAddress32)calloc(14000,8);
    thousand_allocation=(FtAddress32)calloc(1000,4);
    descriptor_slot=g_world_memory_pool_descriptor_count;
    regions[descriptor_slot]=thousand_allocation;
    ++descriptor_slot;
    g_world_dword_pool1000=thousand_allocation;
    regions[descriptor_slot]=4000;
    ++descriptor_slot;
    g_world_memory_pool_descriptor_count=descriptor_slot;
    g_world_record_pool_base=g_world_twelve_byte_record_pool;
    g_render_command_write_cursor=(FtAddress32)calloc(150000,4);
    sine_allocation=(FtAddress32)calloc(8100,4);
    g_world_sine_table_base=sine_allocation;
    descriptor_slot=g_world_memory_pool_descriptor_count;
    ++descriptor_slot;
    /* Capture registration state after all allocations, before publishing
     * the final descriptor pair; these arrays cannot alias the globals. */
    owned_count=g_world_owned_allocation_count;
    ++descriptor_slot;
    owned=(FtAddress32 *)g_world_owned_allocation_table;
    regions[descriptor_slot-2]=sine_allocation;
    regions[descriptor_slot-1]=10800;
    g_world_memory_pool_descriptor_count=descriptor_slot;
    owned[owned_count++]=g_world_dword_pool1500;
    owned[owned_count++]=g_world_dword_pool3000;
    owned[owned_count++]=g_gfx_spatial_bucket_head_table_base;
    owned[owned_count++]=(renderer_allocation=g_world_renderer_state);
    owned[owned_count++]=(twelve_allocation=g_world_twelve_byte_record_pool);
    owned[owned_count++]=g_world_eight_byte_record_pool;
    owned[owned_count++]=(thousand_allocation=
        g_world_dword_pool1000);
    owned[owned_count++]=g_render_command_write_cursor;
    owned[owned_count++]=sine_allocation;
    g_world_owned_allocation_count=owned_count;

    /* L ASM conserve le dernier calloc dans EDX et republie cette base entre les tests. */
    if(!renderer_allocation) return 0;
    g_world_sine_table_base=sine_allocation;
    if(!twelve_allocation) return 0;
    g_world_sine_table_base=sine_allocation;
    if(!g_world_eight_byte_record_pool) return 0;
    g_world_sine_table_base=sine_allocation;
    if(!g_world_dword_pool1500) return 0;
    g_world_sine_table_base=sine_allocation;
    if(!g_render_command_write_cursor) return 0;
    g_world_sine_table_base=sine_allocation;
    if(!g_gfx_spatial_bucket_head_table_base) return 0;
    g_world_sine_table_base=sine_allocation;
    if(!sine_allocation) return 0;
    g_world_sine_table_base=sine_allocation;
    if(!thousand_allocation) return 0;
    g_world_sine_table_base=sine_allocation;

    /* This legacy slot view preserves the separated low/high writes at +0x30.
     * A natural double store emits an additional noncontiguous constant pool;
     * a typed extern store also regresses code and exact neighbors (summary).
     * Recovering a typed initializer with the original schedule remains open. */
    state=(uint32_t *)renderer_allocation;
    state[14]=1; state[15]=1; state[16]=1;
    state[17]=1; state[18]=1; state[19]=1;
    state[20]=1; state[21]=1; state[22]=1;
    state[35]=1; state[36]=1; state[37]=1;
    state[32]=253; state[33]=207; state[34]=44; state[38]=10;
    *(double *)&state[6]=0.0; *(double *)&state[8]=0.0; *(double *)&state[10]=0.0;
    *(double *)&state[0]=0.0; *(double *)&state[2]=0.0; *(double *)&state[4]=0.0;
    state[41]=0;
    state[39]=160; *(double *)&state[12]=1.0; state[40]=100;


    sines=(float *)sine_allocation;
    for(angle=-1800;angle<6300;angle++)
        /* Parentheses necessaires pour FMUL 0.1 puis FMUL radians, dans cet ordre. */
        sines[angle+1800]=(float)sin(0.017453292519943334*
            ((double)angle*0.1));
    g_world_sine_table_base=sine_allocation;
    g_world_sine_table_offset900=sine_allocation+3600;

    return state;
}


/* Origine : 0x00446D60 ShutdownWorldMemoryPools. */
/* Release registered allocations and their table, then reset pool counters and
 * world flags. No parameters or return value. */
void ft_scene_shutdown_world_memory_pools(void)
{
    int32_t table;
    int32_t index, count;
    int32_t byte_offset;
    uint32_t entry;

    table = (int32_t)g_world_owned_allocation_table;
    index = 0;
    if (table != 0) {
        count = g_world_owned_allocation_count;
        if (count > index) {
            byte_offset = 0;
            do {
                /* Cancelling offsets preserve the original EDI+EAX encoding.
                 * Three simpler address forms change one byte under /O2 /G5. */
                entry = *(uint32_t *)((unsigned char *)(uintptr_t)(byte_offset + 1) + (table - 1u));
                if (entry != 0) {
                    free((void *)entry);
                    table = (int32_t)g_world_owned_allocation_table;
                    count = g_world_owned_allocation_count;
                }
                byte_offset += 4;
                ++index;
            } while (count > index);
        }
        free((void *)table);
    }

    g_world_owned_allocation_table = 0;
    g_world_owned_allocation_count = 0;
    g_world_memory_pool_descriptor_count = 0;
    g_scene_memory_sample_frame = 1;
    g_scene_texture_detail_enabled = 0;
}


/* Origine : 0x00446DD0 InitializeWorldSpatialIndex. */
/* Build cell heads and a free list of 42-byte records. Width/height are world
 * units; capacity counts records. Return zero, or -1 on allocation failure. */
int32_t ft_scene_initialize_world_spatial_index(
    int32_t world_width,
    int32_t world_height,
    int32_t object_capacity)
{
    FtAddress32 *free_list;
    FtAddress32 *free_cursor;
    FtAddress32 *owned_allocations;
    unsigned char *object_pool;
    unsigned char *object_cursor;
    FtAddress32 *cell_heads;
    int32_t allocation_count;
    unsigned int remaining;
    int32_t grid_height;

    g_world_spatial_width_units = world_width;
    g_world_spatial_height_units = world_height;
    /* Reuse the width parameter for the rounded grid width, as in the ASM. */
    world_width = (world_width + FT_WORLD_SPATIAL_CELL_UNITS - 1) /
        FT_WORLD_SPATIAL_CELL_UNITS;
    g_world_spatial_grid_width = world_width;

    grid_height = (world_height + FT_WORLD_SPATIAL_CELL_UNITS - 1) /
        FT_WORLD_SPATIAL_CELL_UNITS;
    g_world_spatial_cell_heads = (FtAddress32)calloc(
        grid_height * world_width,
        sizeof(FtAddress32));

    g_world_spatial_free_list = (FtAddress32)calloc(
        object_capacity + 5,
        sizeof(FtAddress32));

    /* The calloc count has its own unsigned range across both calls. This
     * preserves EDI for the argument/countdown and ESI for the signed guard
     * and sentinel; only positive capacities enter the countdown loop. */
    remaining = object_capacity;
    object_pool = (unsigned char *)calloc(
        remaining,
        sizeof(FtSpatialObject));
    free_list = (FtAddress32 *)g_world_spatial_free_list;
    /* These single DWORD reads preserve the original capture order in MSVC
     * 4.2. Ordinary reads merge the increments and reorder the publication. */
    cell_heads = (FtAddress32 *)g_world_spatial_cell_heads;
    allocation_count = g_world_owned_allocation_count;
    owned_allocations = (FtAddress32 *)g_world_owned_allocation_table;
    g_world_spatial_object_pool = (FtAddress32)object_pool;
    g_world_spatial_free_cursor = (FtAddress32)free_list;
    owned_allocations[allocation_count++] = (FtAddress32)cell_heads;
    owned_allocations[allocation_count++] = (FtAddress32)free_list;
    owned_allocations[allocation_count++] = (FtAddress32)object_pool;
    g_world_owned_allocation_count = allocation_count;

    if (cell_heads == 0 || object_pool == 0 || free_list == 0) {
        return -1;
    }

    if (object_capacity > 0) {
        free_cursor = free_list;
        object_cursor = object_pool;
        do {
            *free_cursor++ = (FtAddress32)object_cursor;
            object_cursor += sizeof(FtSpatialObject);
            --remaining;
        } while (remaining != 0);
    }
    free_list[object_capacity] = (FtAddress32)-1;
    return 0;
}


/* Origine : 0x00446EC0 AllocateWorldSpatialObject. */
/* Take one free spatial record and initialize it from the owner and bounds.
 * The last four cdecl slots supply short fields. Return zero, or -1 if full. */
int32_t ft_scene_allocate_world_spatial_object(
    FtAddress32 owner_slot,
    FtAddress32 bounds,
    int32_t user,
    uint32_t object_tag,
    uint32_t placement_component,
    int32_t radius,
    uint32_t visibility_group)
{
    FtSpatialObject *record;
    FtWorldSpatialBoundsPartial *bounds_record;
    FtAddress32 record_address;
    FtAddress32 *free_cursor;
    FtAnimatedObjectTransform *owner;

    free_cursor = (FtAddress32 *)g_world_spatial_free_cursor;
    record_address = *free_cursor;
    if (record_address == (FtAddress32)-1) {
        return -1;
    }
    g_world_spatial_free_cursor =
        (FtAddress32)(free_cursor + 1);

    record = (FtSpatialObject *)record_address;
    record->user_08 = user;
    bounds_record = (FtWorldSpatialBoundsPartial *)bounds;
    record->link_or_self_00 = record_address;
    record->mesh_04 = bounds;
    owner = (FtAnimatedObjectTransform *)owner_slot;
    {
        /* The consumed coordinates carry the successive owner angles. */
        int32_t y = owner->position_y;
        int x = owner->position_x;
        int z = owner->position_z;
        record->coord_0c = x;
        record->coord_10 = y;
        x = owner->angle_x;
        record->angle_x = (short)x;
        y = owner->angle_y;
        record->coord_14 = z;
        record->angle_y = (short)y;
        z = owner->angle_z;
        record->angle_z = (short)z;
        record->object_tag = (short)object_tag;
        owner->spatial_object = record_address;
        record->placement_component = (short)placement_component;
        /* Keep the radius value available for the word comparison below. */
        record->radius_22 = (short)radius;
        record->next_26 = 0;
        record->visibility_group = (short)visibility_group;
        owner->movement_mode = 0;
    }

    if ((short)radius == -1) {
        int maximum_radius;
        int remaining;
        int32_t (*vertex)[3];
        /* Keep the vertex temporaries in the scan scope: MSVC 4.2 then
         * preserves the original X/Y/Z absolute-value and x87 sequence. */
        int z;
        int y;
        int x;
        int coordinate_sum;

        maximum_radius = -1000;
        if (bounds_record->vertex_count_00 > 0) {
            remaining = bounds_record->vertex_count_00;
            vertex = bounds_record->vertices_08;
            do {
                x = (*vertex)[0];
                y = (*vertex)[1];
                z = (*vertex)[2];
                coordinate_sum =
                    abs(x) + abs(y) + abs(z);
                if (coordinate_sum > maximum_radius) {

                    /* Reuse the consumed Z for the radius to preserve CMP order.
                     * FILD y, x, z; the squared Z is reloaded from memory. */
                    z = (int32_t)sqrt(
                        ((double)y * (double)y + (double)x * (double)x) +
                        (double)(*vertex)[2] * (double)(*vertex)[2]);
                    if (z > maximum_radius) {
                        maximum_radius = z;
                    }
                }
                ++vertex;
                --remaining;
            } while (remaining != 0);
        }
        record->radius_22 = (short)maximum_radius;
    }

    return 0;
}


/* Origine : 0x00446FE0 InsertWorldSpatialObject. */
/*
 * Copy the owner coordinates and three short fields into its spatial object,
 * then prepend the object to the cell selected by signed X/Z division by 256.
 * Parameters: owner_slot, a 32-byte owner record; inserted == 1 skips insertion.
 * Returns: always 0.
 */
int32_t ft_scene_insert_world_spatial_object(FtSpatialOwnerSlot *owner_slot)
{
    /* Keep the row multiply before X division, as in the original. */
    int32_t coord_10;
    int32_t coord_0c;
    int32_t inserted;
    int32_t cell_index;
    FtSpatialObject *object;
    FtAddress32 *heads;
    inserted = owner_slot->inserted;
    /* MSVC 4.2 retains the original register load for the flag this way. */
    if ((inserted ? inserted : inserted) != 1) {
        object = (FtSpatialObject *)(uint32_t)owner_slot->object;
        coord_0c = owner_slot->coord_0c;
        coord_10 = owner_slot->coord_10;
        object->angle_x = (short)owner_slot->angle_x;
        object->angle_y = (short)owner_slot->angle_y;
        object->angle_z = (short)owner_slot->angle_z;
        object->coord_0c = coord_0c;
        object->coord_10 = coord_10;
        coord_10 = owner_slot->coord_14;
        object->coord_14 = coord_10;
        cell_index = coord_10 / 256;
        cell_index *= g_world_spatial_grid_width;
        cell_index += coord_0c / 256;
        /* Prepend through a pointer to the cell head, as in the ASM (load the
         * head, then take its address). The remaining gap is MSVC's EAX/EDX
         * choice for coord_10/angle_x and the head (444 -> 264). */
        heads = (FtAddress32 *)(uint32_t)g_world_spatial_cell_heads + cell_index;
        owner_slot->inserted = 1;
        object->next_26 = *heads;
        *heads = (FtAddress32)object;
    }
    return 0;
}


/* Origine : 0x00447060 MoveWorldObject. */
/* Move the owner record, checking world extents and relinking its grid cell
 * when needed. Return zero for a valid position, otherwise -1. */
int32_t ft_scene_move_world_object(FtAnimatedObjectTransform *transform)
{
    /* Keep the previous X coordinate separate from its cell column. Together
     * with the row-value reuse below, this preserves MSVC 4.2's registers. */
    FtSpatialObject *current;
    FtAddress32 *cell_heads;
    int32_t world_extent;
    int new_y;
    FtAddress32 *cell_head;
    int old_cell_index;
    FtSpatialObject *object;
    int32_t new_x;
    int new_z;
    int old_x;
    int old_cell_x;
    int row_width;
    int32_t new_cell_x;

    object = (FtSpatialObject *)transform->spatial_object;
    old_x = object->coord_0c;
    /* This local holds the previous Z until relink_cell, then the grid width.
     * Dividing it before overwriting it preserves the original MOV order. */
    row_width = object->coord_14;
    new_x = transform->position_x;

    /* The forward exits share the invalid-position epilogue. Direct returns
     * were compared and regress this routine and the exact dimension neighbor. */
    if (new_x < 0) {
        goto invalid_position;
    }
    new_z = transform->position_z;
    if (new_z < 0) {
        goto invalid_position;
    }
    world_extent = g_world_spatial_width_units;
    if (world_extent < new_x) {
        goto invalid_position;
    }
    world_extent = g_world_spatial_height_units;
    if (world_extent < new_z) {
        goto invalid_position;
    }

    new_y = transform->position_y;
    object->coord_0c = new_x;
    object->coord_10 = new_y;
    object->coord_14 = new_z;
    object->angle_x = (short)transform->angle_x;
    object->angle_y = (short)transform->angle_y;
    object->angle_z = (short)transform->angle_z;

    if (transform->movement_mode != 1) {
        goto moved;
    }

    new_cell_x = new_x / FT_WORLD_SPATIAL_CELL_UNITS;
    old_cell_x = old_x / FT_WORLD_SPATIAL_CELL_UNITS;
    if (new_cell_x != old_cell_x) {
        goto relink_cell;
    }
    /* The previous X is consumed; reuse its local for the new Z quotient. */
    if ((old_x = new_z / FT_WORLD_SPATIAL_CELL_UNITS) ==
        row_width / FT_WORLD_SPATIAL_CELL_UNITS) {
        goto moved;
    }

relink_cell:
    old_cell_index = row_width / FT_WORLD_SPATIAL_CELL_UNITS;
    row_width = g_world_spatial_grid_width;
    old_cell_index = old_cell_index * row_width + old_cell_x;
    cell_heads = (FtAddress32 *)g_world_spatial_cell_heads;
    cell_head = &cell_heads[old_cell_index];
    current = (FtSpatialObject *)*cell_head;
    if (current == object) {
        *cell_head = object->next_26;
    } else {
        if ((FtSpatialObject *)current->next_26 != object) {
            do {
                current = (FtSpatialObject *)current->next_26;
            } while ((FtSpatialObject *)current->next_26 != object);
        }
        current->next_26 = object->next_26;
    }

    cell_head = &cell_heads[
        (new_z / FT_WORLD_SPATIAL_CELL_UNITS) * row_width + new_cell_x];
    object->next_26 = *cell_head;
    *cell_head = (FtAddress32)object;

moved:
    return 0;

invalid_position:
    return -1;
}


/* Origine : 0x004471A0 InitializeSpatialObject. */
/*
 * Replace the mesh and short fields of an allocated spatial record.
 * Parameters: owner holds the record; mesh supplies integer vertices;
 * user, object_id, placement_component and visibility_group are copied to the record;
 * radius_or_auto is the radius, or -1 to calculate it from the vertices.
 * Returns: zero.
 */
int ft_scene_initialize_spatial_object(
    FtSpatialObjectOwnerPartial *owner,
    FtMeshVertexListPartial *mesh,
    int32_t user,
    unsigned short object_id,
    unsigned short placement_component,
    short radius_or_auto,
    unsigned short visibility_group)
{
    FtSpatialObjectRecordPartial *record;
    FtSpatialMeshVertex *vertex;
    int32_t remaining;
    int32_t maximum_radius;

    record = (FtSpatialObjectRecordPartial *)owner->spatial_record_00;
    record->mesh_04 = (FtAddress32)mesh;
    record->user = user;
    record->object_id_1e = object_id;
    record->radius_22 = radius_or_auto;
    record->placement_component = placement_component;
    record->visibility_group = visibility_group;

    if (radius_or_auto == -1) {
        maximum_radius = -1000;
        if (mesh->vertex_count_00 > 0) {
            remaining = mesh->vertex_count_00;
            vertex = mesh->vertices_08;
            do {
                int32_t z;
                int32_t y;
                int32_t x;
                int32_t coordinate_sum;

                x = vertex->x;
                y = vertex->y;
                z = vertex->z;
                coordinate_sum =
                    abs(x) +
                    abs(y) +
                    abs(z);
                if (coordinate_sum > maximum_radius) {
                    /* Preserve the x87 sum order (X squared + Z squared) + Y squared.
                     * Reusing the consumed Z local preserves the final CMP operands. */
                    z = (int32_t)sqrt(
                        ((double)x * x + (double)z * z) +
                        (double)y * y);
                    if (maximum_radius < z) {
                        maximum_radius = z;
                    }
                }
                ++vertex;
                --remaining;
            } while (remaining != 0);
        }
        record->radius_22 = (short)maximum_radius;
    }

    return 0;
}


/* Origine : 0x00447280 RemoveWorldSpatialObject. */
/*
 * Removes an inserted spatial object from its grid-cell linked list.
 *
 * Parameters:
 *   owner: owner slot whose +0x1c flag says whether object_00 is linked.
 * Returns: always 0.
 */
int32_t __cdecl ft_scene_remove_world_spatial_object(FtWorldSpatialOwnerSlotPartial *owner)
{
    FtWorldSpatialObjectLinkPartial *object;
    FtWorldSpatialObjectLinkPartial *current;
    FtWorldSpatialObjectLinkPartial *first_next;
    FtWorldSpatialObjectLinkPartial **cell;
    FtWorldSpatialObjectLinkPartial **row;
    int32_t cell_row;
    int32_t cell_column;
    int32_t inserted;

    inserted = owner->inserted_1c;
    if ((inserted ? inserted : inserted) == 1) {
        object = owner->object_00;
        cell_row = object->position_z_14 / 256;
        cell_row *= g_world_spatial_grid_width;
        cell_column = object->position_x_0c / 256;
        row = (FtWorldSpatialObjectLinkPartial **)g_world_spatial_cell_heads + cell_row;
        cell = row + cell_column + 1;
        current = cell[-1];
        --cell;

        if (object == *cell) {
            *cell = object->next_26;
        } else {
            first_next = current->next_26;
            if (first_next != object) {
                do {
                    current = current->next_26;
                } while (current->next_26 != object);
            }
            current->next_26 = object->next_26;
        }
        owner->inserted_1c = 0;
    }
    return 0;
}


/* Origine : 0x004472F0 ReturnWorldSpatialObjectToPool. */
/* Push the owner's spatial record back onto the pool free stack; return zero. */
int32_t ft_scene_return_world_spatial_object_to_pool(FtAddress32 owner_slot_address)
{
    FtAddress32 cursor_address;
    FtAddress32 *free_slot;
    FtAddress32 *owner_slot;
    FtAddress32 object_address;

    cursor_address = g_world_spatial_free_cursor;
    owner_slot = (FtAddress32 *)owner_slot_address;
    cursor_address -= sizeof(FtAddress32);
    g_world_spatial_free_cursor = cursor_address;
    free_slot = (FtAddress32 *)cursor_address;
    object_address = *owner_slot;
    *free_slot = object_address;
    return 0;
}


/* Origine : 0x00447310 ConfigureWorldRendererDimensions. */
/*
 * Set normalized dimensions, combined scale and half dimensions in the state.
 * Parameters: width and height in pixels. Returns: zero.
 * Float temporaries and explicit product association preserve the FPU order.
 * The two 0.5f literals share the original four-byte compiler constant pool.
 */
int32_t ft_scene_configure_world_renderer_dimensions(int32_t width, int32_t height)
{
    FtWorldRendererDimensionFields *state;
    float width_value;
    float height_value;
    double normalized_width;
    double normalized_height;
    int32_t scaled_width;

    width_value = (float)width;
    height_value = (float)height;
    normalized_width = width_value * 0.003125;
    normalized_height = height_value * 0.005;
    scaled_width = (int32_t)(normalized_width * 253.0);
    state = ((FtWorldRendererDimensionFields *)g_world_renderer_state);
    state->scaled_width_80 = scaled_width;
    state->scaled_height_84 = (int32_t)(normalized_height * 207.45999999999998);
    state->combined_dimension_scale_88 = (int32_t)(((
        normalized_width +
        height_value * 0.004166666666666667) *
        0.3333333333333333) * 40.0);
    state->half_width_9c = (int32_t)(width_value * 0.5f);
    state->half_height_a0 = (int32_t)(height_value * 0.5f);
    return 0;
}


/* Origine : 0x005C43C4 g_FtWorldSineTableBase. */
FtAddress32 g_world_sine_table_base;

/* Origine : 0x005C43C8 g_FtWorldSineTableOffset900. */
FtAddress32 g_world_sine_table_offset900;

/* Origine : 0x005C43D0 g_FtWorldEightByteRecordPool. */
FtAddress32 g_world_eight_byte_record_pool;

/* Origine : 0x005C5398 g_FtWorldDwordPool1000. */
FtAddress32 g_world_dword_pool1000;

/* Origine : 0x005C539C g_FtWorldDwordPool1500. */
FtAddress32 g_world_dword_pool1500;

/* Origine : 0x005C53BC g_FtWorldTwelveByteRecordPool. */
FtAddress32 g_world_twelve_byte_record_pool;

/* Origine : 0x005C53CC g_FtWorldDwordPool3000. */
FtAddress32 g_world_dword_pool3000;

/* Origine : 0x005C5380 g_FtWorldMemoryPoolDescriptorCount. */
int32_t g_world_memory_pool_descriptor_count;

/* Origine : 0x005C53A0 g_FtWorldOwnedAllocationTable. */
FtAddress32 g_world_owned_allocation_table;

/* Origine : 0x005C53A4 g_FtWorldOwnedAllocationCount. */
int32_t g_world_owned_allocation_count;

/* Origine : 0x005C43BC g_FtWorldSpatialCellHeads. */
FtAddress32 g_world_spatial_cell_heads;

/* Origine : 0x005C5388 g_FtWorldSpatialGridWidth. */
int32_t g_world_spatial_grid_width;

/* Origine : 0x005C5390 g_FtWorldSpatialFreeList. */
FtAddress32 g_world_spatial_free_list;

/* Origine : 0x005C53AC g_FtWorldSpatialObjectPool. */
FtAddress32 g_world_spatial_object_pool;

/* Origine : 0x005C53B8 g_FtWorldSpatialFreeCursor. */
FtAddress32 g_world_spatial_free_cursor;

/* Origine : 0x005C53D8 g_FtWorldSpatialWidthUnits. */
int32_t g_world_spatial_width_units;

/* Origine : 0x005C53DC g_FtWorldSpatialHeightUnits. */
int32_t g_world_spatial_height_units;

enum FtScenePaletteLimits {
    FT_PALETTE_ENTRY_COUNT = 256,
    FT_PALETTE_ENTRY_SIZE = 4,
    FT_SOURCE_ROW_BYTES = 256,
    FT_SOURCE_BLOCK_WIDTH = 64,
    FT_OUTPUT_ROW_BYTES = 256,
    FT_OUTPUT_PHASE_COUNT = 4,
    FT_OUTPUT_BYTES_PER_SOURCE_ROW = 1024,
    FT_COLOR_FIXED_MAX = 1023,
    FT_CACHE_RECORD_COUNT = 65536,
    FT_PALETTE_ENTRY_STRIDE = 4,
    FT_PALETTE_COMPONENT_COUNT = 3,
    FT_DITHER_COMPONENT_MAX = 1023,
    FT_PALETTE_COLOR_COUNT = 256,
    FT_PALETTE_BYTE_COUNT = 768,
    FT_PALETTE_CONVERSION_TABLE_SIZE = 262144,
    FT_PALETTE_CONVERSION_PATH_SIZE = 32,
    FT_PALETTE_CHECKSUM_TEXT_SIZE = 20
};

#define FT_MIP_SCALE 0.0078125

/* These aliases describe the shared allocation tables, not private storage. */
#define FT_WORLD_MEMORY_REGIONS g_world_memory_region_descriptors
#define FT_WORLD_MEMORY_REGION_COUNT g_world_memory_pool_descriptor_count
#define FT_WORLD_OWNED_ALLOCATIONS ((FtAddress32 *)g_world_owned_allocation_table)
#define FT_WORLD_OWNED_ALLOCATION_COUNT g_world_owned_allocation_count

/* Origine : 0x004473B0 BuildTextureMipmaps. */
/*
 * Allocates a mipmap descriptor block, builds up to four reduced indexed-image
 * levels, and optionally expands the original texture into four interpolated
 * palette planes.
 *
 * Parameters:
 *   texture_slot: address of the source texture pointer; receives the plane table.
 *   scale_seed: observed seed for the first conversion budget.
 *   unused_parameter: not read by the recovered assembly.
 *   mip_level_count: number of mip entries requested by the caller.
 *   source_width: width passed to the dither conversion kernels.
 *   source_height: height passed to the dither conversion kernels.
 *   plane_height: height used for allocated 256-byte rows and interpolation.
 *   unused_context: forwarded to conversion helpers but not read by their current bodies.
 *   palette_rgb: 256 RGB triplets copied into a local RGBA table.
 * Returns: zero.
 */
int32_t ft_scene_build_texture_mipmaps(
    FtAddress32 *texture_slot,
    int32_t scale_seed,
    int32_t unused_parameter,
    int32_t mip_level_count,
    int32_t source_width,
    int32_t source_height,
    int32_t plane_height,
    const void *unused_context,
    const unsigned char *palette_rgb)
{
    unsigned char palette_rgba[FT_PALETTE_ENTRY_COUNT * FT_PALETTE_ENTRY_SIZE];
    unsigned char *palette_cursor;
    const unsigned char *source_palette_cursor;
    FtAddress32 *mip_planes;
    FtAddress32 *mip_table;
    /* The source address dies after the row snapshot; its word then holds
     * the signed column quotient until the next level resets the address. */
    FtAddress32 source_or_repeat;
    FtAddress32 current_destination;
    int32_t allocation_or_budget;
    float conversion_budget;
    int32_t descriptor_slot;
    int32_t last_mip_index;
    int conversion_budget_per_level;
    int conversion_budget_used;
    int32_t allocation_size_with_slack;
    int mip_index;
    FtAddress32 source_plane_row;
    int plane_row_bytes;
    int column_repeat_count;
    int row_repeat_count;
    int source_rows_per_plane_row;
    int y;
    int output_row_step;

    (void)unused_parameter;

    palette_cursor = palette_rgba;
    source_palette_cursor = palette_rgb;
    do {
        palette_cursor[0] = source_palette_cursor[0];
        palette_cursor[1] = source_palette_cursor[1];
        palette_cursor[2] = source_palette_cursor[2];
        source_palette_cursor += 3;
        palette_cursor += 4;
    } while (palette_cursor < palette_rgba + sizeof(palette_rgba));

    /* The seed product stays live across calloc, as in the original. */
    scale_seed *= 3;
    allocation_or_budget = (int32_t)calloc(21, 4);
    ((FtAddress32 *)g_world_owned_allocation_table)[g_world_owned_allocation_count++] = (FtAddress32)allocation_or_budget;
    mip_table = (FtAddress32 *)allocation_or_budget;
    allocation_or_budget += 20;
    mip_planes = (FtAddress32 *)allocation_or_budget;

    allocation_or_budget = (int32_t)(conversion_budget = (float)((double)scale_seed * FT_MIP_SCALE));
    conversion_budget_used = 0;
    while (conversion_budget_used < allocation_or_budget &&
           conversion_budget_used < 6000) {
        ++conversion_budget_used;
    }

    /* This literal emits the float at 0047AE18 and keeps budget loaded first. */
    conversion_budget_per_level = (int32_t)(conversion_budget *= 2.0f);
    source_or_repeat = *texture_slot;
    mip_table[0] = source_or_repeat;
    mip_table[1] = source_or_repeat;
    mip_table[2] = source_or_repeat;
    mip_table[3] = source_or_repeat;
    mip_table[4] = source_or_repeat;
    *mip_planes = source_or_repeat;

    mip_index = 0;
    last_mip_index = mip_level_count - 1;
    if (last_mip_index > 0) {
        allocation_size_with_slack = (plane_height << 8) + 65535;
        /* Keep the second observed DWORD read and its separate shift. */
        plane_row_bytes = *(int32_t *)&plane_height << 8;
        source_rows_per_plane_row = plane_height / source_height;

        do {
            FtAddress32 aligned_allocation;
            FtAddress32 raw_allocation;

            g_scene_memory_sample_frame = 1;
            g_scene_texture_detail_enabled = 1;
            raw_allocation = (FtAddress32)calloc(
                allocation_size_with_slack, 1);
            ((FtAddress32 *)g_world_owned_allocation_table)[g_world_owned_allocation_count++] = raw_allocation;
            /* Zone alignée sur 64 Ko dans l'allocation (pages de texture). */
            aligned_allocation = (FtAddress32)(((uintptr_t)raw_allocation + 65535u) & ~(uintptr_t)0xffffu);
            /* Advance over each DWORD of the pair before publishing the count.
             * The separate indices retain both INCs under MSVC 4.2. */
            descriptor_slot = g_world_memory_pool_descriptor_count;
            ++descriptor_slot;
            ((int32_t *)g_world_memory_region_descriptors)[descriptor_slot - 1] = (int32_t)aligned_allocation;
            ++descriptor_slot;
            ((int32_t *)g_world_memory_region_descriptors)[descriptor_slot - 1] = plane_row_bytes;
            g_world_memory_pool_descriptor_count = descriptor_slot;

            row_repeat_count = 1 + mip_index;
            if (row_repeat_count < 5) {
                mip_table[mip_index + 1] = aligned_allocation;
            }

            column_repeat_count = 0;
            while (conversion_budget_per_level > column_repeat_count &&
                   conversion_budget_used < 6000) {
                ++column_repeat_count;
                ++conversion_budget_used;
            }

            if (source_rows_per_plane_row > 0) {
                current_destination = aligned_allocation;
                source_plane_row = source_or_repeat;
                output_row_step = source_height << 8;
                source_or_repeat = 256 / source_width;
                y = source_rows_per_plane_row;
                do {
                    unsigned char *source_row;
                    unsigned char *destination_row;
                    int x_count;

                    if ((int)source_or_repeat > 0) {
                        x_count = source_or_repeat;
                        source_row = (unsigned char *)source_plane_row;
                        destination_row = (unsigned char *)current_destination;
                        do {
                            if (mip_index == 0) {
                                ft_scene_convert_indexed_image_with_palette_dither(
                                    source_row,
                                    destination_row,
                                    source_width,
                                    source_height,
                                    256,
                                    palette_rgba,
                                    unused_context);
                            } else {
                                ft_scene_convert_indexed_image_with_radius_palette_dither(
                                    source_row,
                                    destination_row,
                                    source_width,
                                    source_height,
                                    256,
                                    palette_rgba,
                                    unused_context,
                                    mip_index);
                            }
                            source_row += source_width;
                            destination_row += source_width;
                            --x_count;
                        } while (x_count != 0);
                    }

                    current_destination += output_row_step;
                    source_plane_row += output_row_step;
                    --y;
                } while (y != 0);
            }

            conversion_budget_per_level = (int32_t)(conversion_budget *= 2.0f);
            source_or_repeat = aligned_allocation;
            mip_index = row_repeat_count;
        } while (last_mip_index > mip_index);
    }

    for (; mip_index < 4; ++mip_index) {
        mip_table[mip_index + 1] = source_or_repeat;
    }

    *texture_slot = (FtAddress32)mip_planes;
    if (g_scene_texel_variants_disabled == 0 && mip_level_count > 1) {
        ft_scene_build_palette_interpolated_texture_blocks(
            (const unsigned char *)mip_table[0],
            palette_rgba,
            (int32_t)unused_context,
            plane_height,
            mip_planes);
    }

    return 0;
}

/* Origine : 0x004476F0 BuildPaletteInterpolatedTextureBlocks. */
void ft_scene_build_palette_interpolated_texture_blocks(
    const unsigned char *source_indices,
    const unsigned char *palette_rgba,
    int unused_width,
    int source_height,
    FtAddress32 *output_block_planes)
{
    /* Keep this declaration order for the measured MSVC 4.2
     * stack and allocation of the palette interpolation loops. */
    FtPaletteInterpolationCacheRecord *record;
    FtPaletteInterpolationCacheRecord *cache;
    FtAddress32 *output_planes;
    unsigned char *output_base;
    unsigned char *raw_output;
    FtRgbComponents error;
    unsigned char lower_right;
    unsigned char upper_right;
    int block_start;
    unsigned int hash_index;
    unsigned char lower_left;
    int allocation_count;
    unsigned int source_key;
    int32_t column;
    int descriptor_slot;
    FtAddress32 *owned_allocations;
    int32_t output_allocation_size;
    unsigned char upper_left;
    int row;
    unsigned char *output_row;
    int padded_allocation_size;

    (void)unused_width;

    cache = (FtPaletteInterpolationCacheRecord *)calloc(
        FT_CACHE_RECORD_COUNT,
        sizeof(FtPaletteInterpolationCacheRecord));
    cache[0].source_key = 1;
    record = cache;
    hash_index = FT_CACHE_RECORD_COUNT;
    do {
        record->source_key = 0;
        ++record;
        --hash_index;
    } while (hash_index != 0);

    output_planes = output_block_planes;
    block_start = 0;
    do {
        /* Both sizes are written per block; MSVC hoists them separately and
         * rereads source_height, as the original prologue does. */
        padded_allocation_size = source_height * FT_OUTPUT_BYTES_PER_SOURCE_ROW + 65535;
        raw_output = (unsigned char *)calloc(
            (unsigned int)padded_allocation_size, 1);
        owned_allocations = FT_WORLD_OWNED_ALLOCATIONS;
        allocation_count = FT_WORLD_OWNED_ALLOCATION_COUNT;
        ++allocation_count;
        FT_WORLD_OWNED_ALLOCATION_COUNT = allocation_count;
        owned_allocations[allocation_count - 1] = (FtAddress32)raw_output;

        output_base = (unsigned char *)(((uint32_t)raw_output + 65535) &
            0xffff0000UL);
        output_allocation_size = FT_OUTPUT_BYTES_PER_SOURCE_ROW * source_height;
        /* Same pair shape as ft_scene_build_texture_mipmaps: direct global stores let
         * MSVC keep both INCs and publish the count before the two DWORDs. */
        descriptor_slot = FT_WORLD_MEMORY_REGION_COUNT;
        ++descriptor_slot;
        ((FtAddress32 *)FT_WORLD_MEMORY_REGIONS)[descriptor_slot - 1] = (FtAddress32)output_base;
        ++descriptor_slot;
        ((FtAddress32 *)FT_WORLD_MEMORY_REGIONS)[descriptor_slot - 1] = (FtAddress32)output_allocation_size;
        FT_WORLD_MEMORY_REGION_COUNT = descriptor_slot;

        output_planes[0] = (FtAddress32)output_base;
        output_planes[1] = (FtAddress32)output_base;
        output_planes[2] = (FtAddress32)output_base;
        output_planes[3] = (FtAddress32)output_base;
        output_planes += (FT_OUTPUT_PHASE_COUNT);

        row = 0;
        while (row < source_height) {
            /* Recomputed per row: MSVC turns it into the original row IV. */
            output_row = output_base + row * FT_OUTPUT_BYTES_PER_SOURCE_ROW;
            error.rgb.red = 0;
            error.rgb.green = 0;
            error.rgb.blue = 0;
            column = 0;
            while (FT_SOURCE_BLOCK_WIDTH > column) {
                upper_left = source_indices[
                    block_start + column + row * FT_SOURCE_ROW_BYTES];
                if (column < FT_SOURCE_BLOCK_WIDTH - 1) {
                    upper_right = source_indices[
                        block_start + column + row * FT_SOURCE_ROW_BYTES + 1];
                } else {
                    upper_right = source_indices[
                        block_start + column + row * FT_SOURCE_ROW_BYTES];
                }
                if (row < source_height - 1) {
                    lower_left = source_indices[
                        block_start + column + row * FT_SOURCE_ROW_BYTES +
                        FT_SOURCE_ROW_BYTES];
                    if (column < FT_SOURCE_BLOCK_WIDTH - 1) {
                        lower_right = source_indices[
                            block_start + column + row * FT_SOURCE_ROW_BYTES +
                            FT_SOURCE_ROW_BYTES + 1];
                    } else {
                        lower_right = source_indices[
                            block_start + column + row * FT_SOURCE_ROW_BYTES +
                            FT_SOURCE_ROW_BYTES];
                    }
                } else {
                    lower_left = source_indices[
                        block_start + column + row * FT_SOURCE_ROW_BYTES];
                    if (column < FT_SOURCE_BLOCK_WIDTH - 1) {
                        lower_right = source_indices[
                            block_start + column + row * FT_SOURCE_ROW_BYTES + 1];
                    } else {
                        lower_right = source_indices[
                            block_start + column + row * FT_SOURCE_ROW_BYTES];
                    }
                }

                source_key = (unsigned int)lower_right;
                source_key = (source_key << 8) + lower_left;
                source_key = (source_key << 8) + upper_right;
                source_key = (source_key << 8) + upper_left;
                hash_index = (source_key + (source_key >> 17) +
                    lower_left + upper_right) & 0xFFFFu;
                record = &cache[hash_index];
                if (record->source_key != source_key) {
                    FtRgbInt upper_right_color;
                    FtRgbInt lower_left_color;
                    FtRgbInt lower_right_color;
                    FtRgbInt upper_left_color;
                    int32_t right_green;
                    int right_red;
                    int32_t vertical_right_add_blue;
                    int right_blue;
                    int right_numerator_blue;
                    int right_numerator_green;
                    int vertical_right_add_green;
                    int32_t vertical_right_add_red;
                    int vertical_left_add_blue;
                    int right_numerator_red;
                    int32_t left_numerator_green;
                    int vertical_left_add_green;
                    int left_numerator_blue;
                    int vertical_left_add_red;
                    int left_green;
                    int32_t left_red;
                    int32_t left_numerator_red;
                    unsigned char *direct_output;
                    int left_blue;
                    int32_t palette_red;
                    FtRgbComponents color;
                    int *color_component;
                    int *error_component;
                    unsigned char palette_index;
                    int32_t component;
                    int32_t vertical_phase;

                    record->source_key = source_key;
                    upper_left_color.red = palette_rgba[(unsigned int)upper_left * 4 + 0];
                    upper_left_color.green = palette_rgba[(unsigned int)upper_left * 4 + 1];
                    upper_right_color.red = palette_rgba[(unsigned int)upper_right * 4 + 0];
                    upper_left_color.blue = palette_rgba[(unsigned int)upper_left * 4 + 2];
                    upper_right_color.green = palette_rgba[(unsigned int)upper_right * 4 + 1];
                    upper_right_color.blue = palette_rgba[(unsigned int)upper_right * 4 + 2];
                    lower_left_color.red = palette_rgba[(unsigned int)lower_left * 4 + 0];
                    lower_left_color.green = palette_rgba[(unsigned int)lower_left * 4 + 1];
                    lower_left_color.blue = palette_rgba[(unsigned int)lower_left * 4 + 2];
                    lower_right_color.red = palette_rgba[(unsigned int)lower_right * 4 + 0];
                    lower_right_color.green = palette_rgba[(unsigned int)lower_right * 4 + 1];
                    lower_right_color.blue = palette_rgba[(unsigned int)lower_right * 4 + 2];

                    vertical_right_add_blue = 0;
                    right_numerator_blue = upper_right_color.blue * 4;
                    vertical_right_add_green = 0;
                    right_numerator_red = upper_right_color.red * 4;
                    vertical_right_add_red = 0;
                    right_numerator_green = 4 * upper_right_color.green;
                    vertical_left_add_blue = 0;
                    left_numerator_blue = upper_left_color.blue * 4;
                    vertical_left_add_green = 0;
                    left_numerator_green = 4 * upper_left_color.green;
                    vertical_left_add_red = 0;
                    left_numerator_red = 4 * upper_left_color.red;

                    vertical_phase = 0;
                    direct_output = output_row + column * 4;
                    do {
                        left_blue = (vertical_left_add_blue + left_numerator_blue) / 4;
                        left_red = (left_numerator_red + vertical_left_add_red) / 4;
                        left_green = (vertical_left_add_green + left_numerator_green) / 4;
                        right_red = (vertical_right_add_red + right_numerator_red) / 4;
                        right_blue = (vertical_right_add_blue + right_numerator_blue) / 4;
                        right_green = (right_numerator_green + vertical_right_add_green) / 4;

                        color.rgb.red = 4 * left_red;
                        color.rgb.green = left_green * 4;
                        color.rgb.blue = left_blue * 4;
                        color_component = color.component;
                        error_component = error.component;
                        component = 0;
                        do {
                            color_component[component] += error_component[component] + 8;
                            if (FT_COLOR_FIXED_MAX < color_component[component])
                                color_component[component] = FT_COLOR_FIXED_MAX;
                            if (color_component[component] < 0)
                                color_component[component] = 0;
                            ++component;
                        } while (3 > component);
                        palette_index = g_palette_conversion_table[
                            ((unsigned int)(color.rgb.blue & 0x3F0) >> 4) +
                            ((unsigned int)(0x3F0 & color.rgb.red) << 8) +
                            ((unsigned int)(color.rgb.green & 0x3F0) << 2)];
                        record->output[vertical_phase][0] = palette_index;
                        palette_red = palette_rgba[(unsigned int)palette_index * 4];
                        /* ASM publishes pixel0 before reading green and blue. */
                        *direct_output = palette_index;
                        error.rgb.red = (color.rgb.red - palette_red * 4) / 2;
                        error.rgb.green = (color.rgb.green -
                            palette_rgba[(unsigned int)palette_index * 4 + 1] * 4) / 2;
                        error.rgb.blue = (color.rgb.blue -
                            palette_rgba[(unsigned int)palette_index * 4 + 2] * 4) / 2;

                        color.rgb.red = left_red * 3 + right_red;
                        color.rgb.green = left_green * 3 + right_green;
                        color.rgb.blue = left_blue * 3 + right_blue;
                        color_component = color.component;
                        error_component = error.component;
                        component = 0;
                        do {
                            color_component[component] += error_component[component] + 8;
                            if (color_component[component] > FT_COLOR_FIXED_MAX)
                                color_component[component] = FT_COLOR_FIXED_MAX;
                            if (color_component[component] < 0)
                                color_component[component] = 0;
                            ++component;
                        } while (3 > component);
                        palette_index = g_palette_conversion_table[
                            ((unsigned int)(0x3F0 & color.rgb.blue) >> 4) +
                            ((unsigned int)(color.rgb.red & 0x3F0) << 8) +
                            ((unsigned int)(color.rgb.green & 0x3F0) << 2)];
                        record->output[vertical_phase][1] = palette_index;
                        palette_red = palette_rgba[(unsigned int)palette_index * 4];
                        error.rgb.red = (color.rgb.red - palette_red * 4) / 2;
                        error.rgb.green = (color.rgb.green -
                            palette_rgba[(unsigned int)palette_index * 4 + 1] * 4) / 2;
                        error.rgb.blue = (color.rgb.blue -
                            palette_rgba[(unsigned int)palette_index * 4 + 2] * 4) / 2;

                        color.rgb.red = (left_red + right_red) * 2;
                        color.rgb.green = (left_green + right_green) * 2;
                        color.rgb.blue = (right_blue + left_blue) * 2;
                        error_component = error.component;
                        color_component = color.component;
                        component = 0;
                        do {
                            color_component[component] += error_component[component] + 8;
                            if (FT_COLOR_FIXED_MAX < color_component[component])
                                color_component[component] = FT_COLOR_FIXED_MAX;
                            if (0 > color_component[component])
                                color_component[component] = 0;
                            component++;
                        } while (3 > component);
                        palette_index = g_palette_conversion_table[
                            ((unsigned int)(0x3F0 & color.rgb.blue) >> 4) +
                            ((unsigned int)(0x3F0 & color.rgb.red) << 8) +
                            ((unsigned int)(color.rgb.green & 0x3F0) << 2)];
                        record->output[vertical_phase][2] = palette_index;
                        palette_red = palette_rgba[(unsigned int)palette_index * 4];
                        error.rgb.red = (color.rgb.red - palette_red * 4) / 2;
                        error.rgb.green = (color.rgb.green -
                            palette_rgba[(unsigned int)palette_index * 4 + 1] * 4) / 2;
                        error.rgb.blue = (color.rgb.blue -
                            palette_rgba[(unsigned int)palette_index * 4 + 2] * 4) / 2;

                        color.rgb.red = left_red + right_red * 3;
                        color.rgb.green = left_green + right_green * 3;
                        color.rgb.blue = left_blue + right_blue * 3;
                        color_component = color.component;
                        error_component = error.component;
                        component = 0;
                        do {
                            color_component[component] += error_component[component] + 8;
                            if (FT_COLOR_FIXED_MAX < color_component[component])
                                color_component[component] = FT_COLOR_FIXED_MAX;
                            if (color_component[component] < 0)
                                color_component[component] = 0;
                            ++component;
                        } while (3 > component);
                        palette_index = g_palette_conversion_table[
                            ((unsigned int)(0x3F0 & color.rgb.blue) >> 4) +
                            ((unsigned int)(0x3F0 & color.rgb.red) << 8) +
                            ((unsigned int)(color.rgb.green & 0x3F0) << 2)];
                        palette_red = palette_rgba[(unsigned int)palette_index * 4];
                        record->output[vertical_phase][3] = palette_index;
                        error.rgb.red = (color.rgb.red - palette_red * 4) / 2;
                        error.rgb.green = (color.rgb.green -
                            palette_rgba[(unsigned int)palette_index * 4 + 1] * 4) / 2;
                        error.rgb.blue = (color.rgb.blue -
                            palette_rgba[(unsigned int)palette_index * 4 + 2] * 4) / 2;

                        right_numerator_blue -= upper_right_color.blue;
                        direct_output += (FT_OUTPUT_ROW_BYTES);
                        vertical_right_add_green += (lower_right_color.green);
                        vertical_right_add_blue += (lower_right_color.blue);
                        right_numerator_green -= (upper_right_color.green);
                        vertical_right_add_red += (lower_right_color.red);
                        right_numerator_red -= (upper_right_color.red);
                        vertical_left_add_blue += lower_left_color.blue;
                        left_numerator_blue -= (upper_left_color.blue);
                        vertical_left_add_green += (lower_left_color.green);
                        left_numerator_green -= upper_left_color.green;
                        vertical_left_add_red += (lower_left_color.red);
                        ++vertical_phase;
                        left_numerator_red -= (upper_left_color.red);
                    } while (vertical_phase < FT_OUTPUT_PHASE_COUNT);
                    error.rgb.red = 0;
                    error.rgb.green = 0;
                    error.rgb.blue = 0;
                }

                ((unsigned int *)output_row)[column] =
                    ((unsigned int *)record->output)[0];
                ((unsigned int *)(output_row + FT_OUTPUT_ROW_BYTES))[column] =
                    ((unsigned int *)record->output)[1];
                ((unsigned int *)(output_row + FT_OUTPUT_ROW_BYTES * 2))[column] =
                    ((unsigned int *)record->output)[2];
                ((unsigned int *)(output_row + FT_OUTPUT_ROW_BYTES * 3))[column] =
                    ((unsigned int *)record->output)[3];
                ++column;
            }
            ++row;
        }
        block_start += (FT_SOURCE_BLOCK_WIDTH);
    } while (FT_SOURCE_ROW_BYTES > block_start);

    free(cache);
}

/* Origine : 0x00448040 CopyRgbPaletteToFourByteEntries. */
void ft_scene_copy_rgb_palette_to_four_byte_entries(
    const unsigned char *source_rgb,
    unsigned char *destination_entries)
{
    int32_t remaining;
    unsigned char *destination;
    const unsigned char *source;

    source = source_rgb;
    destination = destination_entries;
    remaining = FT_PALETTE_ENTRY_COUNT;

    do {
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
        source += 3;
        destination += 4;
    } while (--remaining != 0);
}

/* Origine : 0x00448070 ConvertIndexedImageWithOptionalRadiusDither. */
void ft_scene_convert_indexed_image_with_optional_radius_dither(
    const unsigned char *source,
    unsigned char *destination,
    int32_t width,
    int32_t height,
    int32_t row_stride,
    const unsigned char *palette_entries,
    const void *unused_context,
    int32_t radius)
{
    if (radius == 0) {
        ft_scene_convert_indexed_image_with_palette_dither(
            source,
            destination,
            width,
            height,
            row_stride,
            palette_entries,
            unused_context);
        return;
    }

    ft_scene_convert_indexed_image_with_radius_palette_dither(
        source,
        destination,
        width,
        height,
        row_stride,
        palette_entries,
        unused_context,
        radius);
}

/* Origine : 0x004480E0 ConvertIndexedImageWithPaletteDither. */
/* Convert an indexed image using four neighboring palette samples and carry
 * half the quantization error to the next pixel. Error resets at each row.
 * Parameters: source/destination byte images, signed width/height and row stride,
 * four-byte palette entries and one unused context DWORD. Returns: nothing. */
void ft_scene_convert_indexed_image_with_palette_dither(
    const unsigned char *source,
    unsigned char *destination,
    int32_t width,
    int32_t height,
    int32_t row_stride,
    const unsigned char *palette_entries,
    const void *unused_context)
{
    /* Function-scope edge limits keep the original CMP orientations in MSVC
     * 4.2: last_y before y gives CMP [y],last_y; last_x after y gives x first. */
    int32_t last_y;
    int32_t y;
    int32_t last_x;

    (void)unused_context;
    for (y = 0; y < height; ++y) {
        int32_t error[FT_PALETTE_COMPONENT_COUNT];
        int32_t x;

        x = 0;
        /* The intrinsic emits the observed LEA and three indirect zero stores. */
        memset(error, 0, sizeof(error));

        if (width > 0) {
            last_x = width - 1;
            last_y = height - 1;
            for (; x < width; ++x) {
                int32_t component_totals[FT_PALETTE_COMPONENT_COUNT];
                /* Initializing here restores EAX cursor / ESI component. */
                int32_t *cursor = component_totals;
                int32_t component;
                uint32_t palette_index;
                /* Border branches reuse captured samples, as in the ASM. */
                int32_t current;
                int32_t error_offset;

                palette_index =
                    (uint32_t)source[0] * FT_PALETTE_ENTRY_STRIDE;
                component = 0;
                do {
                    current = palette_entries[palette_index + component];
                    *cursor = current;
                    if (x < last_x) {
                        *cursor = current + palette_entries[source[1] * 4 + component];
                    } else {
                        *cursor = current * 2;
                    }
                    if (y < last_y) {
                        current = palette_entries[source[row_stride] * 4 + component];
                        *cursor += current;
                        if (x < last_x) {
                            *cursor += palette_entries[source[row_stride + 1] * 4 + component];
                        } else {
                            *cursor += current;
                        }
                    } else {
                        *cursor += current;
                        if (x < last_x) {
                            *cursor += palette_entries[source[1] * 4 + component];
                        } else {
                            *cursor += current;
                        }
                    }
                    ++cursor;
                    ++component;
                } while ((uint32_t)cursor < (uint32_t)(component_totals + 3));

                component = 0;
                do {
                    component_totals[component] =
                        component_totals[component]
                        + error[component] + 8;
                    if (component_totals[component]
                        > FT_DITHER_COMPONENT_MAX) {
                        component_totals[component] =
                            FT_DITHER_COMPONENT_MAX;
                    }
                    if (component_totals[component] < 0) {
                        component_totals[component] = 0;
                    }
                    ++component;
                } while (component < FT_PALETTE_COMPONENT_COUNT);

                palette_index = g_palette_conversion_table[
                    (((uint32_t)component_totals[0] & 0x3f0u) << 8)
                    + (((uint32_t)component_totals[1] & 0x3f0u) << 2)
                    + (((uint32_t)component_totals[2] & 0x3f0u) >> 4)];
                *destination = (unsigned char)palette_index;

                /* Keep the byte offset independent of the palette channel, as
                 * in the original. Both arrays remain aligned long[3] values. */
                error_offset = 0;
                component = 0;
                do {
                    *(int32_t *)((char *)error + error_offset) =
                        (*(int32_t *)((char *)component_totals + error_offset)
                         - (int32_t)palette_entries[
                             palette_index * FT_PALETTE_ENTRY_STRIDE
                                 + (uint32_t)component]
                             * FT_PALETTE_ENTRY_STRIDE)
                        / 2;
                    error_offset += 4;
                    ++component;
                } while (error_offset < 12);

                ++destination;
                ++source;
            }
        }

        source -= width;
        source += row_stride;
        destination -= width;
        destination += row_stride;
    }
}

/* Origine : 0x00448320 ConvertIndexedImageWithRadiusPaletteDither. */
/* The original clamps x-radius and y-radius with strict >0 tests.
 * Source stays fixed: the eight row pointers/offsets advance by row_stride.
 * unused_context is not read; radius supplies the corner displacement.
 */
void ft_scene_convert_indexed_image_with_radius_palette_dither(
    const unsigned char *source,
    unsigned char *destination,
    int32_t width,
    int32_t height,
    int32_t row_stride,
    const unsigned char *palette_entries,
    const void *unused_context,
    int32_t radius)
{
    int32_t bottom_right_offset;
    const unsigned char *bottom_right_edge;
    const unsigned char *bottom_left_edge;
    int32_t bottom_left_offset;
    const unsigned char *top_right_edge;
    int32_t top_right_offset;
    const unsigned char *top_left_edge;
    int32_t top_left_offset;
    int32_t y;

    (void)unused_context;
    y = 0;
    if (height > 0) {
        bottom_right_offset = radius * row_stride;
        bottom_right_edge =
            source + width + bottom_right_offset - 1;
        bottom_left_edge = source + bottom_right_offset;
        bottom_left_offset = (row_stride - 1) * radius;
        top_right_edge = source + width - bottom_right_offset - 1;
        top_right_offset = -bottom_right_offset;
        top_left_edge = source - bottom_right_offset;
        top_left_offset = (-1 - row_stride) * radius;

        do {
            int32_t error[FT_PALETTE_COMPONENT_COUNT];
            int32_t x;
            int32_t top_y;
            int32_t bottom_y;

            memset(error, 0, sizeof(error));
            x = 0;
            if (width > 0) {
                top_y = y - radius;
                bottom_y = y + radius;
                do {
                    int32_t component_totals[FT_PALETTE_COMPONENT_COUNT];
                    int32_t component;
                    int32_t *cursor = component_totals;
                    uint32_t palette_index;

                    component = 0;
                    do {
                        uint32_t source_index;

                        if (top_y > 0) {
                            if (x - radius > 0) {
                                source_index =
                                    source[x + top_left_offset];
                            } else {
                                source_index = *top_left_edge;
                            }
                            *cursor = palette_entries[
                                source_index * FT_PALETTE_ENTRY_STRIDE
                                    + (uint32_t)component];

                            if (x + radius < width) {
                                source_index = source[
                                    x + radius + top_right_offset];
                            } else {
                                source_index = *top_right_edge;
                            }
                        } else {
                            if (x - radius > 0) {
                                source_index = source[x - radius];
                            } else {
                                source_index = source[0];
                            }
                            *cursor = palette_entries[
                                source_index * FT_PALETTE_ENTRY_STRIDE
                                    + (uint32_t)component];

                            if (x + radius < width) {
                                source_index = source[x + radius];
                            } else {
                                source_index = source[width - 1];
                            }
                        }
                        *cursor += palette_entries[
                            source_index * FT_PALETTE_ENTRY_STRIDE
                                + (uint32_t)component];

                        if (bottom_y < height) {
                            if (x - radius > 0) {
                                source_index = source[
                                    x + bottom_left_offset];
                            } else {
                                source_index = *bottom_left_edge;
                            }
                            *cursor += palette_entries[
                                source_index * FT_PALETTE_ENTRY_STRIDE
                                    + (uint32_t)component];

                            if (x + radius < width) {
                                source_index = source[
                                    x + radius + bottom_right_offset];
                            } else {
                                source_index = *bottom_right_edge;
                            }
                        } else {
                            int32_t bottom_row_offset;

                            if (x - radius > 0) {
                                bottom_row_offset = (height - 1) * row_stride;
                                source_index = source[
                                    bottom_row_offset + x - radius];
                            } else {
                                bottom_row_offset = (height - 1) * row_stride;
                                source_index = source[bottom_row_offset];
                            }
                            /* +0x268/+0x289 clear a DWORD then store one byte.
                             * Reuse the not-yet-live result for this scratch. */
                            palette_index = 0;
                            *(unsigned char *)&palette_index = palette_entries[
                                source_index * FT_PALETTE_ENTRY_STRIDE
                                    + (uint32_t)component];
                            *cursor += palette_index;

                            if (x + radius < width) {
                                /* At the bottom border, +0x2BE reads the first
                                 * source row; only the right-edge fallback
                                 * below includes bottom_row_offset. */
                                source_index = source[x + radius];
                            } else {
                                source_index = source[
                                    bottom_row_offset + width - 1];
                            }
                        }
                        *cursor += palette_entries[
                            source_index * FT_PALETTE_ENTRY_STRIDE
                                + (uint32_t)component];
                        ++cursor;
                        ++component;
                    } while ((uint32_t)cursor < (uint32_t)(component_totals + 3));

                    component = 0;
                    do {
                        component_totals[component] =
                            component_totals[component]
                            + error[component] + 8;
                        if (component_totals[component]
                            > FT_DITHER_COMPONENT_MAX) {
                            component_totals[component] =
                                FT_DITHER_COMPONENT_MAX;
                        }
                        if (component_totals[component] < 0) {
                            component_totals[component] = 0;
                        }
                        ++component;
                    } while (component < FT_PALETTE_COMPONENT_COUNT);

                    palette_index = g_palette_conversion_table[
                        (((uint32_t)component_totals[0] & 0x3f0u) << 8)
                        + (((uint32_t)component_totals[1] & 0x3f0u) << 2)
                        + (((uint32_t)component_totals[2] & 0x3f0u) >> 4)];
                    destination[x] = (unsigned char)palette_index;

                    component = 0;
                    do {
                        error[component] =
                            (component_totals[component]
                             - (int32_t)palette_entries[
                                 palette_index * FT_PALETTE_ENTRY_STRIDE
                                     + (uint32_t)component]
                                 * FT_PALETTE_ENTRY_STRIDE)
                            / 2;
                        ++component;
                    } while (component < FT_PALETTE_COMPONENT_COUNT);

                    ++x;
                } while (x < width);
            }

            destination += row_stride;
            bottom_right_edge += row_stride;
            bottom_right_offset += row_stride;
            bottom_left_edge += row_stride;
            bottom_left_offset += row_stride;
            top_right_edge += row_stride;
            top_right_offset += row_stride;
            top_left_edge += row_stride;
            top_left_offset += row_stride;
            ++y;
        } while (y < height);
    }
}

/* Fully inlined: the original has no checksum call. Keeping the checksum
 * locals here restores the caller's SIB encodings and text-buffer slots. */
static __inline uint32_t compute_palette_checksum(const FtPaletteRgbBytes *palette)
{
    uint32_t checksum = 0;
    int32_t offset = 0;
    do {
        checksum += palette->values[offset];
        checksum = _rotl(checksum, 1);
        ++offset;
    } while (offset < FT_PALETTE_BYTE_COUNT);
    return checksum & 0xffff;
}

/* Origine : 0x00448750 LoadOrBuildPaletteConversionTable. */
void ft_scene_load_or_build_palette_conversion_table(void *unused_workspace, const unsigned char *palette)
{
    int32_t table_index;
    int32_t red;
    int32_t green;
    int32_t blue;
    int32_t best_palette_index;
    char checksum_text[FT_PALETTE_CHECKSUM_TEXT_SIZE];
    char file_name[FT_PALETTE_CONVERSION_PATH_SIZE];
    uint32_t checksum;
    int32_t palette_index;
    int32_t palette_byte_index;
    FtFsFile *file;
    uint32_t transferred;
    int32_t best_distance;
    int32_t distance;
    int32_t component_difference;

    (void)unused_workspace;

    checksum = compute_palette_checksum((const FtPaletteRgbBytes *)palette);

    transferred = 0;
    file_name[0] = '\0';
    strcat(file_name, ".\\levels\\");
    /* Old name, resolved by OLDNAMES.LIB: the original holds xtoa.obj
     * after the second-pass import thunks, where LINK puts what OLDNAMES
     * sends back to LIBC.LIB. */
    ultoa((uint32_t)checksum, checksum_text, 16);
    strcat(file_name, checksum_text);
    strcat(file_name, "conv");
    strcat(file_name, ".tab");

    file = ft_fs_open_read(file_name);
    if (file != NULL) {
        transferred = ft_fs_read(file, g_palette_conversion_table, FT_PALETTE_CONVERSION_TABLE_SIZE);
        ft_fs_close(file);
    }

    if (transferred != FT_PALETTE_CONVERSION_TABLE_SIZE) {
        table_index = 0;
        do {
            red = (int32_t)((table_index & 0x3f000u) >> 10);
            green = (int32_t)((table_index & 0x0fc0) >> 4);
            blue = (int32_t)((table_index & 0x003fu) << 2);

            palette_byte_index = 0;
            palette_index = 0;
            best_distance = 2130706432;
            do {
                /* Biased address expressions preserve the original SIB encodings.
                 * Direct palette[offset] reads add a byte under MSVC 4.2. */
                component_difference = red - (int32_t)((const unsigned char *)(uintptr_t)(palette_byte_index + 1))[(uint32_t)palette - 1];
                distance = component_difference * component_difference;
                if (distance < best_distance) {
                    component_difference = green - (int32_t)((const unsigned char *)(uintptr_t)(palette_byte_index + 1))[(uint32_t)palette];
                    distance += component_difference * component_difference;
                    if (distance < best_distance) {
                        component_difference = blue - (int32_t)((const unsigned char *)(uintptr_t)(palette_byte_index + 2))[(uint32_t)palette];
                        distance += component_difference * component_difference;
                        if (distance < best_distance) {
                            best_distance = distance;
                            best_palette_index = palette_index;
                        }
                    }
                }
                palette_byte_index += FT_PALETTE_COMPONENT_COUNT;
                ++palette_index;
            } while (palette_index < FT_PALETTE_COLOR_COUNT);

            g_palette_conversion_table[table_index] = (unsigned char)best_palette_index;
            ++table_index;
        } while (table_index < (int32_t)FT_PALETTE_CONVERSION_TABLE_SIZE);

        file = ft_fs_open_write(file_name);
        if (file != NULL) {
            ft_fs_write(file, g_palette_conversion_table, FT_PALETTE_CONVERSION_TABLE_SIZE);
            ft_fs_close(file);
        }
    }
}

/* Origine : 0x00448990 FindNearestPaletteColorIndex. */
int32_t ft_scene_find_nearest_palette_color_index(
    const FtRgbInt32 *target,
    const FtRgb8 *palette)
{
    /* This local order preserves the original base/index order in all three reads. */
    int32_t offset;
    int32_t best_index;
    int32_t best_distance;
    int32_t index;
    const unsigned char *palette_bytes;
    int32_t distance;
    int32_t difference;

    palette_bytes = (const unsigned char *)palette;
    best_distance = 2130706432;
    index = 0;
    offset = 0;
    do {
        difference = target->red - palette_bytes[offset];
        distance = difference * difference;
        if (distance < best_distance) {
            difference = target->green - palette_bytes[offset + 1];
            distance += difference * difference;
            if (distance < best_distance) {
                difference = target->blue - palette_bytes[offset + 2];
                distance += difference * difference;
                if (distance < best_distance) {
                    best_index = index;
                    best_distance = distance;
                }
            }
        }
        offset += 3;
        ++index;
    } while (index < FT_PALETTE_ENTRY_COUNT);

    return best_index;
}

/* Origine : 0x00448A40 AccumulateRandomWorldMemorySamples. */
/* Add three signed byte samples from a random world memory region per iteration.
 * Parameters: iteration_count, number of regions to sample; nonpositive skips.
 * Returns: nothing. */
void ft_scene_accumulate_random_world_memory_samples(int32_t iteration_count)
{
    signed char *region_base;
    int32_t region_size;
    int32_t region_count;
    int32_t region_index;

    region_count = g_world_memory_pool_descriptor_count / 2;
    if (region_count <= 0 || iteration_count <= 0) {
        return;
    }

    do {
        region_index = rand() % region_count;
        region_base = (signed char *)g_world_memory_region_descriptors[region_index].base;
        region_size = g_world_memory_region_descriptors[region_index].size;
        g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
        g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
        g_scene_random_memory_sample_accumulator += region_base[(rand() << 10) % region_size];
    } while (--iteration_count != 0);
}

/* Layout checks follow the bodies: moving these typedef assertions before
 * the bodies changes MSVC 4.2 optimizer context. All fields/strides are checked. */
/* Décalages des vues partielles de l'état de rendu et des objets spatiaux. */
typedef char FtSceneLayoutCheckLink[offsetof(FtWorldSpatialObjectLinkPartial, next_26) == 0x26 ? 1 : -1];
typedef char FtSceneLayoutCheckRecord[offsetof(FtSpatialObjectRecordPartial, object_id_1e) == 0x1e ? 1 : -1];
typedef char FtSceneLayoutCheckRecordUser[offsetof(FtSpatialObjectRecordPartial, user) == 0x08 ? 1 : -1];
typedef char FtSceneLayoutCheckOwner[offsetof(FtWorldSpatialOwnerSlotPartial, inserted_1c) == 0x1c ? 1 : -1];
typedef char FtSceneLayoutCheckDimensions[offsetof(FtWorldRendererDimensionFields, view_cell_span) == 0xa4 ? 1 : -1];
typedef char FtSceneLayoutCheckCollect[offsetof(FtWorldRendererSpatialCollectState, nearby_count) == 0x60 ? 1 : -1];
typedef char FtSceneLayoutCheckView[offsetof(FtWorldRendererViewTransformState, projection_scale_x) == 0x80 ? 1 : -1];
typedef char FtSceneLayoutCheckViewSpan[offsetof(FtWorldRendererViewTransformState, view_cell_span) == 0xa4 ? 1 : -1];
typedef char FtSceneLayoutCheckPolygon[offsetof(FtPolygonRendererState, center_x) == 0x9c ? 1 : -1];
typedef char FtSceneLayoutCheckBatch[offsetof(FtPolygonBatchState, center_y) == 0xa0 ? 1 : -1];
typedef char FtSceneLayoutCheckOrientation[offsetof(FtOrientationState, target_roll) == 0x7c ? 1 : -1];
typedef char FtSceneLayoutCheckRotation[offsetof(FtWorldRendererStatePartial, rotation_x_tenths_degrees_18) == 0x18 ? 1 : -1];
typedef char FtSceneLayoutCheckDispatch[offsetof(FtWorldRendererDispatchState, emitted_bucket_count) == 0x68 ? 1 : -1];
typedef char FtSceneLayoutCheckPayload56[offsetof(FtRendererTrianglePayload56, command_value) == 0x34 ? 1 : -1];

/* Origine : 0x005C43E0 g_FtWorldMemoryRegionDescriptors. */
FtWorldMemoryRegionDescriptor g_world_memory_region_descriptors[500];

/* World renderer geometry: orientation, visibility, projection and polygon
 * transforms (0x00448AC0-0x0044B595). */

/* Data of other files used by the geometry and command routines. */
extern FtAddress32 g_race_world_render_data;
extern FtAddress32 g_world_transparent_overlay_table;
extern FtAddress32 g_world_color_blend_table;
extern unsigned char g_render_triangle_rasterizer_state[128];

/* Tables de vue et pointeur d'état des routines de géométrie. */
/*
 * Fenêtre de cellules de la grille spatiale parcourue autour de la caméra quand la portée de vue
 * (view_cell_span) est nulle : [1] décalage de ligne, [2] décalage de colonne, puis des couples
 * (nombre de cellules de la ligne, saut vers la ligne suivante) terminés par -5000.
 * Origine : 0x00499F98 g_FtObservedAbsoluteData_00499F98.
 */
uint32_t g_scene_view_window_rows[46] = {
    0x0000005F, 0xFFFFFFF6, 0xFFFFFFFC, 0x00000008, 0xFFFFFFF6, 0x0000000C,
    0xFFFFFFF3, 0x0000000E, 0xFFFFFFF1, 0x00000010, 0xFFFFFFEF, 0x00000012,
    0xFFFFFFEE, 0x00000012, 0xFFFFFFED, 0x00000014, 0xFFFFFFEC, 0x00000013,
    0xFFFFFFED, 0x00000013, 0xFFFFFFED, 0x00000013, 0xFFFFFFED, 0x00000013,
    0xFFFFFFED, 0x00000013, 0xFFFFFFED, 0x00000013, 0xFFFFFFED, 0x00000013,
    0xFFFFFFEE, 0x00000011, 0xFFFFFFEF, 0x00000010, 0xFFFFFFF1, 0x0000000E,
    0xFFFFFFF3, 0x0000000C, 0xFFFFFFF5, 0x0000000A, 0xFFFFFFF8, 0x00000002,
    0xFFFFEC78, 0xFFFFEC78, 0xFFFFEC78, 0x00000000
};

/*
 * Décalage de la fenêtre de vue (colonne, ligne de cellules) selon la direction de la caméra :
 * un couple par direction, indice (angle_x / 100) * 36 + angle_y / 100.
 * Origine : 0x0049A050 g_FtObservedAbsoluteData_0049A050.
 */
uint32_t g_scene_view_direction_cell_offsets[2594] = {
    0x00000000, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000007,
    0x00000004, 0x00000007, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000007, 0x00000004, 0x00000007, 0x00000002, 0x00000008, 0x00000001,
    0x00000008, 0x00000000, 0x00000008, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000007, 0xFFFFFFFC, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000004, 0xFFFFFFF9, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF8,
    0x00000000, 0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFF9, 0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF8, 0xFFFFFFFF,
    0xFFFFFFF8, 0x00000000, 0xFFFFFFF8, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFF9, 0x00000004, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFC, 0x00000007, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000008,
    0x00000000, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000007,
    0x00000004, 0x00000007, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000007, 0x00000004, 0x00000007, 0x00000002, 0x00000008, 0x00000001,
    0x00000008, 0x00000000, 0x00000008, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000007, 0xFFFFFFFC, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000004, 0xFFFFFFF9, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF8,
    0x00000000, 0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFF9, 0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF8, 0xFFFFFFFF,
    0xFFFFFFF8, 0x00000000, 0xFFFFFFF8, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFF9, 0x00000004, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFC, 0x00000007, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000008,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000007,
    0x00000003, 0x00000006, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000006, 0x00000003, 0x00000007, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000006,
    0x00000003, 0x00000006, 0x00000004, 0x00000005, 0x00000005, 0x00000004,
    0x00000006, 0x00000003, 0x00000006, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000005, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFB,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFC, 0xFFFFFFFB, 0xFFFFFFFB, 0xFFFFFFFC,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFB, 0x00000004, 0xFFFFFFFC, 0x00000005,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000006, 0x00000001, 0x00000006, 0x00000002, 0x00000006,
    0x00000003, 0x00000005, 0x00000004, 0x00000004, 0x00000004, 0x00000004,
    0x00000005, 0x00000003, 0x00000006, 0x00000002, 0x00000006, 0x00000001,
    0x00000006, 0x00000000, 0x00000006, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000005, 0xFFFFFFFD, 0x00000004, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC,
    0x00000003, 0xFFFFFFFB, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA,
    0x00000000, 0xFFFFFFFA, 0xFFFFFFFF, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC,
    0xFFFFFFFB, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA, 0xFFFFFFFF,
    0xFFFFFFFA, 0x00000000, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFB, 0x00000003, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC, 0x00000004,
    0xFFFFFFFD, 0x00000005, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000006,
    0x00000000, 0x00000005, 0x00000000, 0x00000005, 0x00000001, 0x00000005,
    0x00000002, 0x00000004, 0x00000003, 0x00000004, 0x00000004, 0x00000003,
    0x00000004, 0x00000002, 0x00000005, 0x00000001, 0x00000005, 0x00000000,
    0x00000005, 0x00000000, 0x00000005, 0x00000000, 0x00000005, 0xFFFFFFFF,
    0x00000004, 0xFFFFFFFE, 0x00000004, 0xFFFFFFFD, 0x00000003, 0xFFFFFFFC,
    0x00000002, 0xFFFFFFFC, 0x00000001, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB,
    0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB,
    0xFFFFFFFE, 0xFFFFFFFC, 0xFFFFFFFD, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFD,
    0xFFFFFFFC, 0xFFFFFFFE, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB, 0x00000000,
    0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000001,
    0xFFFFFFFC, 0x00000002, 0xFFFFFFFC, 0x00000003, 0xFFFFFFFD, 0x00000004,
    0xFFFFFFFE, 0x00000004, 0xFFFFFFFF, 0x00000005, 0x00000000, 0x00000005,
    0x00000000, 0x00000004, 0x00000000, 0x00000004, 0x00000001, 0x00000003,
    0x00000002, 0x00000003, 0x00000002, 0x00000003, 0x00000003, 0x00000002,
    0x00000003, 0x00000002, 0x00000003, 0x00000001, 0x00000004, 0x00000000,
    0x00000004, 0x00000000, 0x00000004, 0x00000000, 0x00000003, 0xFFFFFFFF,
    0x00000003, 0xFFFFFFFE, 0x00000003, 0xFFFFFFFE, 0x00000002, 0xFFFFFFFD,
    0x00000002, 0xFFFFFFFD, 0x00000001, 0xFFFFFFFD, 0x00000000, 0xFFFFFFFC,
    0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFFFFD,
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFD, 0xFFFFFFFE,
    0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFF, 0xFFFFFFFC, 0x00000000,
    0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFD, 0x00000001,
    0xFFFFFFFD, 0x00000002, 0xFFFFFFFD, 0x00000002, 0xFFFFFFFE, 0x00000003,
    0xFFFFFFFE, 0x00000003, 0xFFFFFFFF, 0x00000003, 0x00000000, 0x00000004,
    0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000001, 0x00000002, 0x00000001, 0x00000002, 0x00000002, 0x00000001,
    0x00000002, 0x00000001, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0xFFFFFFFF, 0x00000002, 0xFFFFFFFF, 0x00000001, 0xFFFFFFFE,
    0x00000001, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFE, 0xFFFFFFFF,
    0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000001, 0xFFFFFFFE, 0x00000001, 0xFFFFFFFF, 0x00000002,
    0xFFFFFFFF, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFE, 0xFFFFFFFF,
    0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000001, 0xFFFFFFFE, 0x00000001, 0xFFFFFFFF, 0x00000002,
    0xFFFFFFFF, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000001, 0x00000002, 0x00000001, 0x00000002, 0x00000002, 0x00000001,
    0x00000002, 0x00000001, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0xFFFFFFFF, 0x00000002, 0xFFFFFFFF, 0x00000001, 0xFFFFFFFE,
    0x00000001, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFFFFD,
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFD, 0xFFFFFFFE,
    0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFF, 0xFFFFFFFC, 0x00000000,
    0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFD, 0x00000001,
    0xFFFFFFFD, 0x00000002, 0xFFFFFFFD, 0x00000002, 0xFFFFFFFE, 0x00000003,
    0xFFFFFFFE, 0x00000003, 0xFFFFFFFF, 0x00000003, 0x00000000, 0x00000004,
    0x00000000, 0x00000004, 0x00000000, 0x00000004, 0x00000001, 0x00000003,
    0x00000002, 0x00000003, 0x00000002, 0x00000003, 0x00000003, 0x00000002,
    0x00000003, 0x00000002, 0x00000003, 0x00000001, 0x00000004, 0x00000000,
    0x00000004, 0x00000000, 0x00000004, 0x00000000, 0x00000003, 0xFFFFFFFF,
    0x00000003, 0xFFFFFFFE, 0x00000003, 0xFFFFFFFE, 0x00000002, 0xFFFFFFFD,
    0x00000002, 0xFFFFFFFD, 0x00000001, 0xFFFFFFFD, 0x00000000, 0xFFFFFFFC,
    0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB,
    0xFFFFFFFE, 0xFFFFFFFC, 0xFFFFFFFD, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFD,
    0xFFFFFFFC, 0xFFFFFFFE, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB, 0x00000000,
    0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000001,
    0xFFFFFFFC, 0x00000002, 0xFFFFFFFC, 0x00000003, 0xFFFFFFFD, 0x00000004,
    0xFFFFFFFE, 0x00000004, 0xFFFFFFFF, 0x00000005, 0x00000000, 0x00000005,
    0x00000000, 0x00000005, 0x00000000, 0x00000005, 0x00000001, 0x00000005,
    0x00000002, 0x00000004, 0x00000003, 0x00000004, 0x00000004, 0x00000003,
    0x00000004, 0x00000002, 0x00000005, 0x00000001, 0x00000005, 0x00000000,
    0x00000005, 0x00000000, 0x00000005, 0x00000000, 0x00000005, 0xFFFFFFFF,
    0x00000004, 0xFFFFFFFE, 0x00000004, 0xFFFFFFFD, 0x00000003, 0xFFFFFFFC,
    0x00000002, 0xFFFFFFFC, 0x00000001, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB,
    0x00000000, 0xFFFFFFFA, 0xFFFFFFFF, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC,
    0xFFFFFFFB, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA, 0xFFFFFFFF,
    0xFFFFFFFA, 0x00000000, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFB, 0x00000003, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC, 0x00000004,
    0xFFFFFFFD, 0x00000005, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000006,
    0x00000000, 0x00000006, 0x00000001, 0x00000006, 0x00000002, 0x00000006,
    0x00000003, 0x00000005, 0x00000004, 0x00000004, 0x00000004, 0x00000004,
    0x00000005, 0x00000003, 0x00000006, 0x00000002, 0x00000006, 0x00000001,
    0x00000006, 0x00000000, 0x00000006, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000005, 0xFFFFFFFD, 0x00000004, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC,
    0x00000003, 0xFFFFFFFB, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFC, 0xFFFFFFFB, 0xFFFFFFFB, 0xFFFFFFFC,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFB, 0x00000004, 0xFFFFFFFC, 0x00000005,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000006,
    0x00000003, 0x00000006, 0x00000004, 0x00000005, 0x00000005, 0x00000004,
    0x00000006, 0x00000003, 0x00000006, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000005, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFB,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000007,
    0x00000003, 0x00000006, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000006, 0x00000003, 0x00000007, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFF9, 0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF8, 0xFFFFFFFF,
    0xFFFFFFF8, 0x00000000, 0xFFFFFFF8, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFF9, 0x00000004, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFC, 0x00000007, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000008,
    0x00000000, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000007,
    0x00000004, 0x00000007, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000007, 0x00000004, 0x00000007, 0x00000002, 0x00000008, 0x00000001,
    0x00000008, 0x00000000, 0x00000008, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000007, 0xFFFFFFFC, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000004, 0xFFFFFFF9, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF8,
    0x00000000, 0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFF9, 0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF8, 0xFFFFFFFF,
    0xFFFFFFF8, 0x00000000, 0xFFFFFFF8, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFF9, 0x00000004, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFC, 0x00000007, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000008,
    0x00000000, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000007,
    0x00000004, 0x00000007, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000007, 0x00000004, 0x00000007, 0x00000002, 0x00000008, 0x00000001,
    0x00000008, 0x00000000, 0x00000008, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000007, 0xFFFFFFFC, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000004, 0xFFFFFFF9, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF8,
    0x00000000, 0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFF9, 0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF8, 0xFFFFFFFF,
    0xFFFFFFF8, 0x00000000, 0xFFFFFFF8, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFF9, 0x00000004, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFC, 0x00000007, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000008,
    0x00000000, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000007,
    0x00000004, 0x00000007, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000007, 0x00000004, 0x00000007, 0x00000002, 0x00000008, 0x00000001,
    0x00000008, 0x00000000, 0x00000008, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000007, 0xFFFFFFFC, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000004, 0xFFFFFFF9, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF8,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000007,
    0x00000003, 0x00000006, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000006, 0x00000003, 0x00000007, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFC, 0xFFFFFFFB, 0xFFFFFFFB, 0xFFFFFFFC,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFB, 0x00000004, 0xFFFFFFFC, 0x00000005,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000006,
    0x00000003, 0x00000006, 0x00000004, 0x00000005, 0x00000005, 0x00000004,
    0x00000006, 0x00000003, 0x00000006, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000005, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFB,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFFA, 0xFFFFFFFF, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC,
    0xFFFFFFFB, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA, 0xFFFFFFFF,
    0xFFFFFFFA, 0x00000000, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFB, 0x00000003, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC, 0x00000004,
    0xFFFFFFFD, 0x00000005, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000006,
    0x00000000, 0x00000006, 0x00000001, 0x00000006, 0x00000002, 0x00000006,
    0x00000003, 0x00000005, 0x00000004, 0x00000004, 0x00000004, 0x00000004,
    0x00000005, 0x00000003, 0x00000006, 0x00000002, 0x00000006, 0x00000001,
    0x00000006, 0x00000000, 0x00000006, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000005, 0xFFFFFFFD, 0x00000004, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC,
    0x00000003, 0xFFFFFFFB, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA,
    0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB,
    0xFFFFFFFE, 0xFFFFFFFC, 0xFFFFFFFD, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFD,
    0xFFFFFFFC, 0xFFFFFFFE, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB, 0x00000000,
    0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000001,
    0xFFFFFFFC, 0x00000002, 0xFFFFFFFC, 0x00000003, 0xFFFFFFFD, 0x00000004,
    0xFFFFFFFE, 0x00000004, 0xFFFFFFFF, 0x00000005, 0x00000000, 0x00000005,
    0x00000000, 0x00000005, 0x00000000, 0x00000005, 0x00000001, 0x00000005,
    0x00000002, 0x00000004, 0x00000003, 0x00000004, 0x00000004, 0x00000003,
    0x00000004, 0x00000002, 0x00000005, 0x00000001, 0x00000005, 0x00000000,
    0x00000005, 0x00000000, 0x00000005, 0x00000000, 0x00000005, 0xFFFFFFFF,
    0x00000004, 0xFFFFFFFE, 0x00000004, 0xFFFFFFFD, 0x00000003, 0xFFFFFFFC,
    0x00000002, 0xFFFFFFFC, 0x00000001, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB,
    0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFFFFD,
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFD, 0xFFFFFFFE,
    0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFF, 0xFFFFFFFC, 0x00000000,
    0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFD, 0x00000001,
    0xFFFFFFFD, 0x00000002, 0xFFFFFFFD, 0x00000002, 0xFFFFFFFE, 0x00000003,
    0xFFFFFFFE, 0x00000003, 0xFFFFFFFF, 0x00000003, 0x00000000, 0x00000004,
    0x00000000, 0x00000004, 0x00000000, 0x00000004, 0x00000001, 0x00000003,
    0x00000002, 0x00000003, 0x00000002, 0x00000003, 0x00000003, 0x00000002,
    0x00000003, 0x00000002, 0x00000003, 0x00000001, 0x00000004, 0x00000000,
    0x00000004, 0x00000000, 0x00000004, 0x00000000, 0x00000003, 0xFFFFFFFF,
    0x00000003, 0xFFFFFFFE, 0x00000003, 0xFFFFFFFE, 0x00000002, 0xFFFFFFFD,
    0x00000002, 0xFFFFFFFD, 0x00000001, 0xFFFFFFFD, 0x00000000, 0xFFFFFFFC,
    0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFE, 0xFFFFFFFF,
    0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000001, 0xFFFFFFFE, 0x00000001, 0xFFFFFFFF, 0x00000002,
    0xFFFFFFFF, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000001, 0x00000002, 0x00000001, 0x00000002, 0x00000002, 0x00000001,
    0x00000002, 0x00000001, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0xFFFFFFFF, 0x00000002, 0xFFFFFFFF, 0x00000001, 0xFFFFFFFE,
    0x00000001, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
    0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
    0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000001, 0x00000002, 0x00000001, 0x00000002, 0x00000002, 0x00000001,
    0x00000002, 0x00000001, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0xFFFFFFFF, 0x00000002, 0xFFFFFFFF, 0x00000001, 0xFFFFFFFE,
    0x00000001, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE,
    0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFE, 0xFFFFFFFF,
    0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000, 0xFFFFFFFE, 0x00000000,
    0xFFFFFFFE, 0x00000001, 0xFFFFFFFE, 0x00000001, 0xFFFFFFFF, 0x00000002,
    0xFFFFFFFF, 0x00000002, 0x00000000, 0x00000002, 0x00000000, 0x00000002,
    0x00000000, 0x00000004, 0x00000000, 0x00000004, 0x00000001, 0x00000003,
    0x00000002, 0x00000003, 0x00000002, 0x00000003, 0x00000003, 0x00000002,
    0x00000003, 0x00000002, 0x00000003, 0x00000001, 0x00000004, 0x00000000,
    0x00000004, 0x00000000, 0x00000004, 0x00000000, 0x00000003, 0xFFFFFFFF,
    0x00000003, 0xFFFFFFFE, 0x00000003, 0xFFFFFFFE, 0x00000002, 0xFFFFFFFD,
    0x00000002, 0xFFFFFFFD, 0x00000001, 0xFFFFFFFD, 0x00000000, 0xFFFFFFFC,
    0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFFFFD,
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFD, 0xFFFFFFFE,
    0xFFFFFFFD, 0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFF, 0xFFFFFFFC, 0x00000000,
    0xFFFFFFFC, 0x00000000, 0xFFFFFFFC, 0x00000000, 0xFFFFFFFD, 0x00000001,
    0xFFFFFFFD, 0x00000002, 0xFFFFFFFD, 0x00000002, 0xFFFFFFFE, 0x00000003,
    0xFFFFFFFE, 0x00000003, 0xFFFFFFFF, 0x00000003, 0x00000000, 0x00000004,
    0x00000000, 0x00000005, 0x00000000, 0x00000005, 0x00000001, 0x00000005,
    0x00000002, 0x00000004, 0x00000003, 0x00000004, 0x00000004, 0x00000003,
    0x00000004, 0x00000002, 0x00000005, 0x00000001, 0x00000005, 0x00000000,
    0x00000005, 0x00000000, 0x00000005, 0x00000000, 0x00000005, 0xFFFFFFFF,
    0x00000004, 0xFFFFFFFE, 0x00000004, 0xFFFFFFFD, 0x00000003, 0xFFFFFFFC,
    0x00000002, 0xFFFFFFFC, 0x00000001, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB,
    0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB,
    0xFFFFFFFE, 0xFFFFFFFC, 0xFFFFFFFD, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFD,
    0xFFFFFFFC, 0xFFFFFFFE, 0xFFFFFFFB, 0xFFFFFFFF, 0xFFFFFFFB, 0x00000000,
    0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFB, 0x00000001,
    0xFFFFFFFC, 0x00000002, 0xFFFFFFFC, 0x00000003, 0xFFFFFFFD, 0x00000004,
    0xFFFFFFFE, 0x00000004, 0xFFFFFFFF, 0x00000005, 0x00000000, 0x00000005,
    0x00000000, 0x00000006, 0x00000001, 0x00000006, 0x00000002, 0x00000006,
    0x00000003, 0x00000005, 0x00000004, 0x00000004, 0x00000004, 0x00000004,
    0x00000005, 0x00000003, 0x00000006, 0x00000002, 0x00000006, 0x00000001,
    0x00000006, 0x00000000, 0x00000006, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000005, 0xFFFFFFFD, 0x00000004, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC,
    0x00000003, 0xFFFFFFFB, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA,
    0x00000000, 0xFFFFFFFA, 0xFFFFFFFF, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC,
    0xFFFFFFFB, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFFA, 0xFFFFFFFF,
    0xFFFFFFFA, 0x00000000, 0xFFFFFFFA, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFB, 0x00000003, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFC, 0x00000004,
    0xFFFFFFFD, 0x00000005, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000006,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000006,
    0x00000003, 0x00000006, 0x00000004, 0x00000005, 0x00000005, 0x00000004,
    0x00000006, 0x00000003, 0x00000006, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000006, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000005, 0xFFFFFFFC, 0x00000004, 0xFFFFFFFB,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFFA, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFFA,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFC, 0xFFFFFFFB, 0xFFFFFFFB, 0xFFFFFFFC,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFFA, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFB, 0x00000004, 0xFFFFFFFC, 0x00000005,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000006, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000007, 0x00000001, 0x00000007, 0x00000002, 0x00000007,
    0x00000003, 0x00000006, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000006, 0x00000003, 0x00000007, 0x00000002, 0x00000007, 0x00000001,
    0x00000007, 0x00000000, 0x00000007, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000006, 0xFFFFFFFD, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000003, 0xFFFFFFFA, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9,
    0x00000000, 0xFFFFFFF9, 0xFFFFFFFF, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFD, 0xFFFFFFFA, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFFA, 0xFFFFFFFD, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF9, 0xFFFFFFFF,
    0xFFFFFFF9, 0x00000000, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFFA, 0x00000003, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFD, 0x00000006, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000007,
    0x00000000, 0x00000008, 0x00000001, 0x00000008, 0x00000002, 0x00000007,
    0x00000004, 0x00000007, 0x00000005, 0x00000006, 0x00000006, 0x00000005,
    0x00000007, 0x00000004, 0x00000007, 0x00000002, 0x00000008, 0x00000001,
    0x00000008, 0x00000000, 0x00000008, 0xFFFFFFFF, 0x00000007, 0xFFFFFFFE,
    0x00000007, 0xFFFFFFFC, 0x00000006, 0xFFFFFFFB, 0x00000005, 0xFFFFFFFA,
    0x00000004, 0xFFFFFFF9, 0x00000002, 0xFFFFFFF9, 0x00000001, 0xFFFFFFF8,
    0x00000000, 0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFE, 0xFFFFFFF9,
    0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFB, 0xFFFFFFFA, 0xFFFFFFFA, 0xFFFFFFFB,
    0xFFFFFFF9, 0xFFFFFFFC, 0xFFFFFFF9, 0xFFFFFFFE, 0xFFFFFFF8, 0xFFFFFFFF,
    0xFFFFFFF8, 0x00000000, 0xFFFFFFF8, 0x00000001, 0xFFFFFFF9, 0x00000002,
    0xFFFFFFF9, 0x00000004, 0xFFFFFFFA, 0x00000005, 0xFFFFFFFB, 0x00000006,
    0xFFFFFFFC, 0x00000007, 0xFFFFFFFE, 0x00000007, 0xFFFFFFFF, 0x00000008,
    0x00000000, 0x00000000
};

/* Origine : 0x0049C8D8 g_FtRendererOpcodeDispatchTable. */
FtRendererOpcodeCallback g_render_opcode_dispatch_table[24] = {
    ft_scene_stop_command_list,
    ft_scene_emit_tagged_renderer_bucket_payload,
    ft_scene_emit_type2_renderer_bucket_payload,
    ft_scene_stop_command_list,
    ft_scene_stop_command_list,
    ft_scene_stop_command_list,
    ft_scene_stop_command_list,
    ft_scene_emit_opcode7_renderer_bucket_payload68,
    ft_scene_emit_renderer_opcode8_primitive,
    ft_scene_stop_command_list,
    ft_scene_stop_command_list,
    ft_scene_emit_paired_triplet_renderer_bucket_payload36,
    ft_scene_emit_paired_triplet_renderer_bucket_payload40_zero_tail,
    ft_scene_emit_paired_triplet_renderer_bucket_payload40,
    ft_scene_stop_command_list,
    ft_scene_emit_triangle_renderer_bucket_payload48,
    ft_scene_emit_zero_padded_triangle_renderer_bucket_payload56,
    ft_scene_emit_triangle_command_bucket_payloads,
    ft_scene_emit_transparent_overlay_triangle,
    ft_scene_emit_race_overlay_triangle,
    ft_scene_emit_triangle_renderer_bucket_payload36,
    ft_scene_process_renderer_opcode21,
    ft_scene_emit_transparent_overlay_triangle_nearer,
    ft_scene_emit_race_overlay_triangle_nearer
};
/*
 * Taille en mots de 32 bits de chaque commande de rendu, opcodes 0 à 23 à partir de l'indice 2
 * (0 : l'opcode arrête la liste). Lue par aucune routine.
 * Bizarrerie d'origine : les opcodes 13 (0) et 14 (6) semblent permutés, la routine de
 * l'opcode 13 consommant 6 mots.
 * Origine : 0x0049C938 g_FtObservedAbsoluteData_0049C938.
 */
int32_t g_scene_opcode_command_dwords[26] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000003, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000009, 0x00000009, 0x00000000,
    0x00000000, 0x00000004, 0x00000004, 0x00000000, 0x00000006, 0x00000005,
    0x00000005, 0x0000000B, 0x0000000B, 0x0000000B, 0x00000005, 0x0000000B,
    0x0000000B, 0x0000000B
};
/* Origine : 0x0049C9A0 g_FtRendererTriangleOrientationXorMask. */
int32_t g_render_triangle_orientation_xor_mask = 0;
/* 1 une fois des niveaux de détail (mipmaps) construits : les émetteurs choisissent alors le
 * niveau de détail de chaque triangle. Origine : 0x0049C9A4 g_FtWorldState49C9A4. */
int32_t g_scene_texture_detail_enabled = 0;
/* Lue par aucune routine (0x97063011 dans l'original). */
/* Origine : 0x0049C9A8 g_FtObservedAbsoluteData_0049C9A8. */
uint32_t g_scene_unread_constant_a = 0x97063011UL;
/* Non nul (toujours, 320017171) : ft_scene_select_world_renderer_rasterizer_callbacks ne choisit
 * pas les émetteurs à texel (type 22). Origine : 0x0049C9AC g_FtRendererModeFlag49C9AC. */
int32_t g_scene_texel_variants_disabled = 320017171;
/* Lue par aucune routine (0x00001248 dans l'original). */
/* Origine : 0x0049C9B0 g_FtObservedAbsoluteData_0049C9B0. */
uint32_t g_scene_unread_constant_b = 0x00001248UL;
/* Compteur d'images de l'échantillonnage aléatoire de la mémoire du monde (1 à 99, 0 : arrêté).
 * Origine : 0x0049C9B4 g_FtWorldState49C9B4. */
int32_t g_scene_memory_sample_frame = 1;
/* 1 : les plans de la pyramide de vue sont à recalculer (vrai au démarrage). Origine : 0x0049C9B8 g_FtObservedAbsoluteData_0049C9B8. */
int32_t g_scene_view_planes_dirty = 1;

/* Origine : 0x005C53C0 g_FtWorldRendererState. */
FtAddress32 g_world_renderer_state;

/* Origine : 0x00448AC0 UpdateOrientationAngles. */
int32_t ft_scene_update_orientation_angles(void)
{
    FtOrientationState *state;
    double delta_x;
    double delta_z;
    int32_t dx;
    int32_t dy;
    int32_t dz;
    float horizontal;

    state = (FtOrientationState *)(uint32_t)g_world_renderer_state;

    delta_x = (double)state->target_x - state->position_x;
    dx = (int32_t)delta_x;
    dy = (int32_t)((double)(-state->target_y) + state->position_y);
    delta_z = (double)state->target_z - state->position_z;
    dz = (int32_t)delta_z;
    horizontal = (float)sqrt(delta_x * delta_x + delta_z * delta_z);

    if (dy > 0 && horizontal > 0.0f) {
        state->pitch_tenths = (double)(int32_t)(
            atan((double)dy / (double)horizontal) *
            572.957795130822);
        goto pitch_done;
    }
    if (dy < 0 && horizontal > 0.0f) {
        state->pitch_tenths = (double)(int32_t)(
            atan((double)horizontal / (double)(-dy)) *
            572.957795130822 + 2700.0);
        goto pitch_done;
    }
    if (dy == 0) {
        state->pitch_tenths = 0.0;
        goto pitch_done;
    }
    if (dy == 0 && horizontal == 0.0f) {
        state->pitch_tenths = 0.0;
        goto pitch_done;
    }
    if (dy < 0 && horizontal == 0.0f) {
        state->pitch_tenths = 2700.0;
        goto pitch_done;
    }
    if (dy > 0 && horizontal == 0.0f) {
        state->pitch_tenths = 900.0;
    }
pitch_done:

    if (dx > 0 && dz > 0) {
        state->heading_tenths = (double)(int32_t)(
            atan((double)dx / (double)dz) *
            572.957795130822);
        goto heading_done;
    }
    if (dz < 0 && dx > 0) {
        state->heading_tenths = (double)(int32_t)(
            atan((double)(-dz) / (double)dx) *
            572.957795130822 + 900.0);
        goto heading_done;
    }
    if (dx < 0 && dz < 0) {
        state->heading_tenths = (double)(int32_t)(
            atan((double)dx / (double)dz) *
            572.957795130822 + 1800.0);
        goto heading_done;
    }
    if (dz > 0 && dx < 0) {
        state->heading_tenths = (double)(int32_t)(
            atan((double)dz / (double)(-dx)) *
            572.957795130822 + 2700.0);
        goto heading_done;
    }
    if (dx == 0 && dz > 0) {
        state->heading_tenths = 0.0;
        goto heading_done;
    }
    if (dx == 0 && dz < 0) {
        state->heading_tenths = 1800.0;
        goto heading_done;
    }
    if (dz == 0 && dx > 0) {
        state->heading_tenths = 900.0;
        goto heading_done;
    }
    if (dz == 0 && dx < 0) {
        state->heading_tenths = 2700.0;
    }
heading_done:

    state->roll_tenths = (double)state->target_roll;
    return 0;
}

/* Collects nearby objects from the renderer's spatial-grid window.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#define FT_SPATIAL_ANGLE_SCALE 0.01
#define FT_SPATIAL_ROWS ((const int32_t *)(const void *)g_scene_view_window_rows)
#define FT_SPATIAL_DIRECTIONS ((const int32_t *)(const void *)g_scene_view_direction_cell_offsets)

/* Renderer state, cell-head table and output list are separate allocations
 * (world_scene.c). This local alias setting restores the conversion setup. */
/* Origine : 0x00448D60 CollectNearbyWorldSpatialObjects. */
/* Parameters: none. Returns zero.
 * A non-self-linked cell head rejects the whole chain. Later non-self-linked
 * nodes are skipped individually. The two filter paths retain the ASM order.
 */
int32_t __cdecl ft_scene_collect_nearby_world_spatial_objects(void)
{
    /* Declaration order preserves the conversion and list registers.
     * After the direction lookup, direction is reused as the column index. */
    int32_t direction;
    FtWorldRendererSpatialCollectState *state;
    double angle_sample;
    int32_t row_count;
    int32_t cell_base;
    FtSpatialObject **cell_heads;
    FtSpatialObject **output;
    FtSpatialObject **output_cursor;
    FtSpatialObject *object;
    int32_t ring_index;
    int32_t row_step;
    short filter_value;

    state = (FtWorldRendererSpatialCollectState *)(uintptr_t)g_world_renderer_state;
    angle_sample = state->angle_x * FT_SPATIAL_ANGLE_SCALE;
    state->nearby_count = 0;
    direction = (int32_t)angle_sample;
    direction *= 36;
    direction += (int32_t)(state->angle_y * FT_SPATIAL_ANGLE_SCALE);
    /* The original indexes the pair table with a byte offset. */
    direction *= 8;
    cell_base = *(const int32_t *)(const void *)(g_scene_view_direction_cell_offsets + direction + 4) + (int32_t)state->position_z / 256;
    cell_base += FT_SPATIAL_ROWS[1];
    cell_base *= g_world_spatial_grid_width;
    cell_base += (int32_t)state->position_x / 256;
    cell_base += *(const int32_t *)(const void *)(g_scene_view_direction_cell_offsets + direction);
    cell_base += FT_SPATIAL_ROWS[2];
    cell_heads = (FtSpatialObject **)(uintptr_t)g_world_spatial_cell_heads + cell_base;
    ring_index = 3;
    if (g_render_world_object_filter == 0) {
        if (FT_SPATIAL_ROWS[ring_index] != -5000) {
            do {
                row_count = FT_SPATIAL_ROWS[ring_index];
                if (row_count > 0) {
                    for (direction = 0; direction < row_count; direction++) {
                        output = (FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
                        object = cell_heads[1];
                        cell_heads++;
                        if (object != 0 && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                            output[++state->nearby_count - 1] = object;
                            if (object->next_26 != 0) {
                                output_cursor = output + state->nearby_count;
                                do {
                                    object = (FtSpatialObject *)(uintptr_t)object->next_26;
                                    if (object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                        *output_cursor = object;
                                        output_cursor++;
                                        state->nearby_count++;
                                    }
                                } while (object->next_26 != 0);
                            }
                        }
                    }
                }
                ring_index++;
                /* One narrow width read restores both row transitions;
                 * ordinary reads keep the addresses but reorder the loads. */
                row_step = FT_SPATIAL_ROWS[ring_index] +
                    *(const int32_t *)&g_world_spatial_grid_width;
                ring_index++;
                cell_heads += row_step;
            } while (FT_SPATIAL_ROWS[ring_index] != -5000);
        }
    } else {
        if (FT_SPATIAL_ROWS[ring_index] != -5000) {
            output = (FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
            do {
                row_count = FT_SPATIAL_ROWS[ring_index];
                if (row_count > 0) {
                    for (direction = 0; direction < row_count; direction++) {
                        object = cell_heads[1];
                        cell_heads++;
                        if (object != 0 && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                            filter_value = object->visibility_group;
                            if (filter_value == 0 || (int32_t)filter_value == g_render_world_object_filter) {
                                output[++state->nearby_count - 1] = object;
                            }
                            if (object->next_26 != 0) {
                                output_cursor = output + state->nearby_count;
                                do {
                                    object = (FtSpatialObject *)(uintptr_t)object->next_26;
                                    if (object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                        filter_value = object->visibility_group;
                                        if (filter_value == 0 || (int32_t)filter_value == g_render_world_object_filter) {
                                            *output_cursor = object;
                                            output_cursor++;
                                            state->nearby_count++;
                                        }
                                    }
                                } while (object->next_26 != 0);
                            }
                        }
                    }
                }
                ring_index++;
                row_step = FT_SPATIAL_ROWS[ring_index] + g_world_spatial_grid_width;
                cell_heads += row_step;
                ring_index++;
            } while (FT_SPATIAL_ROWS[ring_index] != -5000);
        }
    }
    state->nearby_count_mirror = state->nearby_count;
    return 0;
}


/* Collects spatial candidates, then projects and filters them in place.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#define FT_VIEW_DIRECTION_SCALE 0.01
#define FT_VIEW_ANGLE_SCALE 0.0017453292519943333
#define FT_VIEW_ROWS ((const int32_t *)(const void *)g_scene_view_window_rows)
#define FT_VIEW_DIRECTION_PAIRS ((const int32_t *)(const void *)g_scene_view_direction_cell_offsets)

/* Retain the span reloads observed in the ASM; only this field uses a
 * view to prevent MSVC from reusing the initial snapshot. */
#define FT_VIEW_SPAN (*(const int32_t *)(const void *)&state->view_cell_span)

/* The renderer state, cell heads and output list are separate allocations
 * (world_scene.c). This local alias setting restores the measured x87 setup
 * and collection registers under MSVC 4.2; later code still differs. */

/* Origine : 0x00448FA0 BuildWorldRendererViewTransform. */
/* Parameters: none. Returns zero.
 * nearby_count_mirror receives the candidate count before projection filtering.
 * A non-self-linked cell head rejects its whole chain; later nodes are skipped
 * individually. Keep the four collection paths in the original order.
 */
int32_t __cdecl ft_scene_build_world_renderer_view_transform(void)
{
    FtAddress32 *cell;
    FtWorldRendererViewTransformState *state;
    FtSpatialObject *object;
    FtAddress32 *input_cursor;
    FtAddress32 *output;
    FtAddress32 *output_cursor;
    int half_span;
    int32_t filter;
    int initial_span;
    int cell_index;
    int32_t rows;
    int32_t direction;
    double angle;
    int32_t columns;
    int ring_index;
    int32_t row_step;
    int32_t span_third;
    double span_factor;
    short object_filter;
    int32_t matrix[9];
    int32_t negative_scale_x;
    int32_t negative_scale_y;
    int center_x;
    int32_t depth_bias;
    int32_t clip_min_x;
    int center_y;
    int clip_max_x;
    int32_t clip_max_y;
    int32_t clip_min_y;
    int32_t remaining;
    int32_t dx;
    int dy;
    int32_t dz;
    int32_t depth;
    /* Keep margin before radius for the measured MSVC 4.2 allocation. */
    int margin;
    int32_t radius;
    int projected;

    state=(FtWorldRendererViewTransformState *)(uintptr_t)g_world_renderer_state;
    state->nearby_count=0;
    initial_span=state->view_cell_span;
    if (initial_span != 0) {
        angle=state->angle_y*FT_VIEW_ANGLE_SCALE;
        span_third=initial_span/3;
        span_factor=(double)span_third;
        half_span=FT_VIEW_SPAN/2;
        cell_index=(int32_t)(cos(angle)*span_factor);
        cell_index += (((int32_t)state->position_z/256));
        cell_index-=half_span;
        cell_index *= (g_world_spatial_grid_width);
        cell_index += ((int32_t)(sin(angle)*span_factor));
        cell_index += ((int32_t)state->position_x/256);
        cell_index -= (half_span);
        cell=(FtAddress32 *)(uintptr_t)g_world_spatial_cell_heads+cell_index;
        filter=g_render_world_object_filter;
        if (filter == 0) {
            if(FT_VIEW_SPAN > 0) {
                /* The stride and row counter share one fresh span read. */
                output=(FtAddress32 *)(uintptr_t)g_world_dword_pool1500;
                row_step=(g_world_spatial_grid_width-(rows=FT_VIEW_SPAN))*4;
                do {
                    /* Reuse the finished span temporary for the column guard. */
                    initial_span=FT_VIEW_SPAN;
                    if(initial_span > 0) {
                        columns=initial_span;
                        do {
                            object=(FtSpatialObject *)(uintptr_t)*cell;
                            if(object != 0 && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                output[++state->nearby_count-1]=(FtAddress32)(uintptr_t)object;
                                if (object->next_26 != 0) {
                                    output_cursor=output+state->nearby_count;
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            *output_cursor=(FtAddress32)(uintptr_t)object;
                                            output_cursor++;
                                            state->nearby_count++;
                                        }
                                    } while(0 != object->next_26);
                                }
                            }
                            cell++;
                            --columns;
                        } while(0 != columns);
                    }
                    cell=(FtAddress32 *)((unsigned char *)cell+row_step);
                    rows--;
                } while(rows!=0);
            }
        } else {
            if(0 < FT_VIEW_SPAN) {
                /* The stride and row counter share one fresh span read. */
                output=(FtAddress32 *)(uintptr_t)g_world_dword_pool1500;
                row_step=(g_world_spatial_grid_width-(rows=FT_VIEW_SPAN))*4;
                do {
                    /* Reuse the finished span temporary for the column guard. */
                    initial_span=FT_VIEW_SPAN;
                    if(initial_span > 0) {
                        columns=initial_span;
                        do {
                            object=(FtSpatialObject *)(uintptr_t)*cell;
                            if(object != 0 && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                object_filter=object->visibility_group;
                                if(object_filter==0 || (int32_t)object_filter==filter) {
                                    output[++state->nearby_count-1]=(FtAddress32)(uintptr_t)object;
                                }
                                if(object->next_26 != 0) {
                                    output_cursor=output+state->nearby_count;
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            object_filter=object->visibility_group;
                                            if(object_filter==0 || (int32_t)object_filter==filter) {
                                                *output_cursor=(FtAddress32)(uintptr_t)object;
                                                output_cursor++;
                                                state->nearby_count++;
                                            }
                                        }
                                    } while(0 != object->next_26);
                                }
                            }
                            cell++;
                            --columns;
                        } while(0 != columns);
                    }
                    cell=(FtAddress32 *)((unsigned char *)cell+row_step);
                    rows--;
                } while(rows != 0);
            }
        }
    } else {
        direction=(int32_t)(state->angle_x*FT_VIEW_DIRECTION_SCALE)*36;
        direction+=(int32_t)(state->angle_y*FT_VIEW_DIRECTION_SCALE);
        cell_index=FT_VIEW_DIRECTION_PAIRS[direction*2+1]+(int32_t)state->position_z/256;
        cell_index += (FT_VIEW_ROWS[1]);
        cell_index *= (g_world_spatial_grid_width);
        cell_index+=(int32_t)state->position_x/256;
        cell_index += (FT_VIEW_DIRECTION_PAIRS[direction*2]);
        cell_index += ((FT_VIEW_ROWS[2]));
        cell=(FtAddress32 *)(uintptr_t)g_world_spatial_cell_heads+cell_index;
        ring_index=3;
        filter=g_render_world_object_filter;
        if(filter==0) {
            if(FT_VIEW_ROWS[ring_index]!=-5000) {
                do {
                    /* Reuse the finished span temporary for the column guard. */
                    initial_span=FT_VIEW_ROWS[ring_index];
                    if(initial_span > 0) {
                        /* This capture separates the list/cell lifetimes;
                         * MSVC hoists its single read before the row loop. */
                        output=(FtAddress32 *)(uintptr_t)g_world_dword_pool1500;
                        columns=initial_span;
                        do {
                            object=(FtSpatialObject *)(uintptr_t)cell[1];
                            ++cell;
                            if(0 != object && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                output[++state->nearby_count-1]=(FtAddress32)(uintptr_t)object;
                                if(object->next_26 != 0) {
                                    output_cursor=(FtAddress32 *)((int32_t)output+state->nearby_count*4);
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            *output_cursor=(FtAddress32)(uintptr_t)object;
                                            ++output_cursor;
                                            state->nearby_count++;
                                        }
                                    } while(0 != object->next_26);
                                }
                            }
                            --columns;
                        } while(columns!=0);
                    }
                    ring_index++;
                    row_step=g_world_spatial_grid_width + FT_VIEW_ROWS[ring_index];
                    ++ring_index;
                    cell += (row_step);
                } while(FT_VIEW_ROWS[ring_index]!=-5000);
            }
        } else {
            if(FT_VIEW_ROWS[ring_index]!=-5000) {
                output=(FtAddress32 *)(uintptr_t)g_world_dword_pool1500;
                do {
                    /* Reuse the finished span temporary for the column guard. */
                    initial_span=FT_VIEW_ROWS[ring_index];
                    if(0 < initial_span) {
                        columns=initial_span;
                        do {
                            object=(FtSpatialObject *)(uintptr_t)cell[1];
                            cell++;
                            if(0 != object && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                object_filter=object->visibility_group;
                                if(0 == object_filter || (int32_t)object_filter==filter) {
                                    output[++state->nearby_count-1]=(FtAddress32)(uintptr_t)object;
                                }
                                if (object->next_26 != 0) {
                                    output_cursor=state->nearby_count + output;
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            object_filter=object->visibility_group;
                                            if(0 == object_filter || (int32_t)object_filter==filter) {
                                                *output_cursor=(FtAddress32)(uintptr_t)object;
                                                ++output_cursor;
                                                state->nearby_count++;
                                            }
                                        }
                                    } while(0 != object->next_26);
                                }
                            }
                            columns--;
                        } while(columns!=0);
                    }
                    ++ring_index;
                    row_step=FT_VIEW_ROWS[ring_index]+g_world_spatial_grid_width;
                    ring_index++;
                    cell+=row_step;
                } while(FT_VIEW_ROWS[ring_index]!=-5000);
            }
        }
    }

    negative_scale_x=-state->projection_scale_x;
    negative_scale_y=-state->projection_scale_y;
    depth_bias=state->depth_bias;
    center_x=state->projection_center_x;
    center_y=state->projection_center_y;
    clip_min_x=g_raster_clip_min_x_fixed>>8;
    clip_max_x=g_raster_clip_max_x_fixed>>8;
    clip_min_y=g_raster_clip_min_y_fixed>>8;
    clip_max_y=g_raster_clip_max_y_fixed>>8;
    ft_scene_build_world_renderer_fixed_rotation_matrix_3x3((FtFixedRotationMatrix3x3 *)matrix);
    state=(FtWorldRendererViewTransformState *)(uintptr_t)g_world_renderer_state;
    /* Reuse the finished ring scalar for the tested count. The projection
     * decrement starts only under the positive guard, as in the original. */
    ring_index=state->nearby_count;
    state->nearby_count_mirror=ring_index;
    state->nearby_count=0;
    if(ring_index > 0) {
        output_cursor=(FtAddress32 *)(uintptr_t)g_world_dword_pool1500;
        remaining=ring_index;
        input_cursor=output_cursor;
        do {
            object=(FtSpatialObject *)(uintptr_t)*input_cursor;
            dx=(int32_t)((double)object->coord_0c-state->position_x);
            dy=(int32_t)((double)object->coord_10-state->position_y);
            dz=(int32_t)((double)object->coord_14-state->position_z);
            depth=((dz*matrix[8]+dy*matrix[7]+dx*matrix[6])>>15)+depth_bias;
            radius=object->radius_22;
            if(depth+radius<0) goto next_view_object;
            if(depth < depth_bias) depth=depth_bias;
            projected=((dz*matrix[2]+dy*matrix[1]+dx*matrix[0])>>15)*negative_scale_x/depth+center_x;
            margin=2-negative_scale_x*radius/depth;
            /* The horizontal ASM rejects only when both comparisons hold. */
            if(projected+margin<clip_min_x && projected-margin>clip_max_x)
                goto next_view_object;
            projected=((dz*matrix[5]+dy*matrix[4]+dx*matrix[3])>>15)*negative_scale_y/depth+center_y;
            margin=2-negative_scale_y*radius/depth;
            if(projected+margin<=clip_min_y || projected-margin>=clip_max_y)
                goto next_view_object;
            output_cursor++;
            state->nearby_count++;
            output_cursor[-1]=(FtAddress32)(uintptr_t)object;
        next_view_object:
            ++input_cursor;
            remaining--;
        } while(remaining!=0);
    }
    return 0;
}


/* Collects spatial candidates, then projects and filters them in place.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#define FT_VIEW_DIRECTION_SCALE 0.01
#define FT_VIEW_ANGLE_SCALE 0.0017453292519943333
#define FT_VIEW_ROWS ((const int32_t *)(const void *)g_scene_view_window_rows)
#define FT_VIEW_DIRECTION_PAIRS ((const int32_t *)(const void *)g_scene_view_direction_cell_offsets)

#define FT_VISIBLE_STATE ((FtWorldRendererViewTransformState *)(uintptr_t)g_world_renderer_state)
#define FT_VISIBLE_DENOMINATOR_SCALE (-256.0)
#define FT_VISIBLE_CORNER_SCALE 1000.0
#define FT_VISIBLE_NORMAL_SCALE 262144.0f


/* Origine : 0x004495A0 BuildWorldRendererVisiblePrimitiveList. */
/* Parameters: none. Returns zero.
 * Captures span/count/yaw/z references, collects candidates, rebuilds cached
 * view planes when needed, rotates them and compacts the candidate list.
 */
int32_t __cdecl ft_scene_build_world_renderer_visible_primitive_list(void)
{
    int32_t *nearby_count;
    FtWorldRendererViewTransformState *state;
    const double *yaw_pointer, *z_pointer;
    FtSpatialObject **cell, **output, **output_cursor, **input_cursor;
    FtSpatialObject *object;
    int32_t span, span_third, half_span, cell_index, direction, filter;
    int32_t rows, columns, row_step, ring_index;
    short object_filter;
    double angle, span_factor;
    double denominator_x, denominator_y;
    int32_t center_x, center_y, left_fixed;
    float left, right, top, bottom;
    float length;
    double pitch, yaw, roll, cosine_pitch, cosine_yaw, sine_pitch, sine_yaw, sine_roll;
    float cosine_roll, sine_pitch_sine_yaw;
    float *normal, *normal_z;
    int32_t *plane, tx, ty, tz, remaining, radius, accumulator, plane_value;
    int32_t corner, next_corner, vector;
    /* These two phases use the same original stack range. */
    union FtSceneViewPlaneScratch {
        float corners[4][3];
        /* Four plane records and the three coordinates of the fifth vector. */
        int32_t planes[19];
    } scratch;
    state=(FtWorldRendererViewTransformState *)(uintptr_t)g_world_renderer_state;
    span=state->view_cell_span;
    state=FT_VISIBLE_STATE;
    if (span != 0) {
        state->nearby_count=0;
        nearby_count=&state->nearby_count;
        span_third=span/3;
        yaw_pointer=&FT_VISIBLE_STATE->angle_y;
        angle=*yaw_pointer*FT_VIEW_ANGLE_SCALE;
        z_pointer=&FT_VISIBLE_STATE->position_z;
        span_factor=(double)span_third;
        half_span=span/2;
        cell_index=(int32_t)(cos(angle)*span_factor);
        cell_index += ((int32_t)*z_pointer/256);
        cell_index -= (half_span);
        cell_index*=g_world_spatial_grid_width;
        cell_index+=(int32_t)(sin(angle)*span_factor);
        cell_index+=(int32_t)FT_VISIBLE_STATE->position_x/256;
        cell_index-=half_span;
        output=(FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
        cell=(FtSpatialObject **)(uintptr_t)g_world_spatial_cell_heads+cell_index;
        filter=g_render_world_object_filter;
        if(filter==0) {
            if(span > 0) {
                output=(FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
                rows=span;
                row_step=(g_world_spatial_grid_width-span)*4;
                do {
                    columns=span;
                    if(columns > 0) {
                        do {
                            object=*cell;
                            if(0 != object && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                output[*nearby_count]=object;
                                (*nearby_count)++;
                                if(object->next_26 != 0) {
                                    output_cursor=output+(*nearby_count);
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            *output_cursor=object;
                                            ++output_cursor;
                                            (*nearby_count)++;
                                        }
                                    } while(0 != object->next_26);
                                }
                            }
                            ++cell;
                            --columns;
                        } while(columns != 0);
                    }
                    cell=(FtSpatialObject **)((unsigned char *)cell+row_step);
                    --rows;
                } while(rows!=0);
            }
        } else {
            if(0 < span) {
                row_step=(g_world_spatial_grid_width-span)*4;
                output=(FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
                rows=span;
                do {
                    columns=span;
                    if(columns > 0) {
                        do {
                            object=*cell;
                            if(object != 0 && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                object_filter=object->visibility_group;
                                if(0 == object_filter || (int32_t)object_filter==filter) {
                                    output[*nearby_count]=object;
                                    (*nearby_count)++;
                                }
                                if (object->next_26 != 0) {
                                    output_cursor=output+(*nearby_count);
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            object_filter=object->visibility_group;
                                            if(object_filter == 0 || (int32_t)object_filter==filter) {
                                                *output_cursor=object;
                                                (*nearby_count)++;
                                                ++output_cursor;
                                            }
                                        }
                                    } while(object->next_26 != 0);
                                }
                            }
                            ++cell;
                            --columns;
                        } while(columns != 0);
                    }
                    cell=(FtSpatialObject **)((unsigned char *)cell+row_step);
                    rows--;
                } while(0 != rows);
            }
        }
    } else {
        state=FT_VISIBLE_STATE;
        state->nearby_count=0;
        yaw_pointer=&FT_VISIBLE_STATE->angle_y;
        direction=(int32_t)(FT_VISIBLE_STATE->angle_x*FT_VIEW_DIRECTION_SCALE)*36;
        nearby_count=&state->nearby_count;
        direction+=(int32_t)(*yaw_pointer*FT_VIEW_DIRECTION_SCALE);
        z_pointer=&FT_VISIBLE_STATE->position_z;
        cell_index=FT_VIEW_DIRECTION_PAIRS[direction*2+1]+(int32_t)*z_pointer/256;
        cell_index += (FT_VIEW_ROWS[1]);
        cell_index *= (g_world_spatial_grid_width);
        cell_index += ((int32_t)FT_VISIBLE_STATE->position_x/256);
        cell_index+=FT_VIEW_DIRECTION_PAIRS[direction*2];
        cell_index += (FT_VIEW_ROWS[2]);
        filter=g_render_world_object_filter;
        ring_index=3;
        output=(FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
        cell=(FtSpatialObject **)(uintptr_t)g_world_spatial_cell_heads+cell_index;
        if (filter == 0) {
            if(FT_VIEW_ROWS[ring_index]!=-5000) {
                output=(FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
                do {
                    columns=FT_VIEW_ROWS[ring_index];
                    if(columns > 0) {
                        do {
                            object=cell[1];
                            cell++;
                            if(object != 0 && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                output[*nearby_count]=object;
                                (*nearby_count)++;
                                if (object->next_26 != 0) {
                                    output_cursor=output+(*nearby_count);
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            *output_cursor=object;
                                            (*nearby_count)++;
                                            ++output_cursor;
                                        }
                                    } while(object->next_26 != 0);
                                }
                            }
                            columns--;
                        } while(0 != columns);
                    }
                    ++ring_index;
                    row_step=FT_VIEW_ROWS[ring_index]+g_world_spatial_grid_width;
                    cell += (row_step);
                    ++ring_index;
                } while(FT_VIEW_ROWS[ring_index]!=-5000);
            }
        } else {
            if(FT_VIEW_ROWS[ring_index]!=-5000) {
                output=(FtSpatialObject **)(uintptr_t)g_world_dword_pool1500;
                do {
                    columns=ring_index[FT_VIEW_ROWS];
                    if(columns > 0) {
                        do {
                            object=cell[1];
                            ++cell;
                            if(object != 0 && object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                object_filter=object->visibility_group;
                                if(object_filter==0 || (int32_t)object_filter==filter) {
                                    output[*nearby_count]=object;
                                    (*nearby_count)++;
                                }
                                if (object->next_26 != 0) {
                                    output_cursor=output+(*nearby_count);
                                    do {
                                        object=(FtSpatialObject *)(uintptr_t)object->next_26;
                                        if(object->link_or_self_00 == (FtAddress32)(uintptr_t)object) {
                                            object_filter=object->visibility_group;
                                            if(object_filter==0 || (int32_t)object_filter==filter) {
                                                *output_cursor=object;
                                                ++output_cursor;
                                                (*nearby_count)++;
                                            }
                                        }
                                    } while(object->next_26 != 0);
                                }
                            }
                            --columns;
                        } while(columns != 0);
                    }
                    ++ring_index;
                    row_step=FT_VIEW_ROWS[ring_index]+g_world_spatial_grid_width;
                    ring_index++;
                    cell += (row_step);
                } while(FT_VIEW_ROWS[ring_index]!=-5000);
            }
        }
    }

    state=FT_VISIBLE_STATE;
    center_x=state->projection_center_x;
    left_fixed=g_raster_clip_min_x_fixed-(center_x<<8);
    if(s_view_cache_clip_min_x != left_fixed ||
       s_view_cache_clip_max_x!=g_raster_clip_max_x_fixed-(center_x<<8) ||
       s_view_cache_clip_min_y!=g_raster_clip_min_y_fixed-(FT_VISIBLE_STATE->projection_center_y<<8) ||
       s_view_cache_clip_max_y!=g_raster_clip_max_y_fixed-(FT_VISIBLE_STATE->projection_center_y<<8) ||
       FT_VISIBLE_STATE->projection_scale_x != s_view_cache_scale_x ||
       s_view_cache_scale_y!=FT_VISIBLE_STATE->projection_scale_y ||
       g_scene_view_planes_dirty==1) {
        g_scene_view_planes_dirty=0;
        s_view_cache_clip_min_x=left_fixed;
        s_view_cache_clip_max_x=g_raster_clip_max_x_fixed-(center_x<<8);
        center_y=FT_VISIBLE_STATE->projection_center_y;
        s_view_cache_clip_min_y=g_raster_clip_min_y_fixed-(center_y<<8);
        s_view_cache_clip_max_y=g_raster_clip_max_y_fixed-(center_y<<8);
        s_view_cache_scale_x=FT_VISIBLE_STATE->projection_scale_x;
        s_view_cache_scale_y=FT_VISIBLE_STATE->projection_scale_y;
        /* The original multiplies by the corner scale before dividing, and
         * converts each float corner once per store (float locals). */
        denominator_x=(double)s_view_cache_scale_x*FT_VISIBLE_DENOMINATOR_SCALE;
        left=((double)(((-1-center_x)<<8)+g_raster_clip_min_x_fixed)*FT_VISIBLE_CORNER_SCALE)/denominator_x;
        denominator_y=(double)s_view_cache_scale_y*FT_VISIBLE_DENOMINATOR_SCALE;
        right=((double)(((1-center_x)<<8)+g_raster_clip_max_x_fixed)*FT_VISIBLE_CORNER_SCALE)/denominator_x;
        top=((double)(((-1-center_y)<<8)+g_raster_clip_min_y_fixed)*FT_VISIBLE_CORNER_SCALE)/denominator_y;
        bottom=((double)(((1-center_y)<<8)+g_raster_clip_max_y_fixed)*FT_VISIBLE_CORNER_SCALE)/denominator_y;
        scratch.corners[0][0]=left;
        scratch.corners[0][1]=top;
        scratch.corners[0][2]=1000.0f;
        scratch.corners[1][0]=right;
        scratch.corners[1][1]=top;
        scratch.corners[1][2]=1000.0f;
        scratch.corners[2][0]=right;
        scratch.corners[2][1]=bottom;
        scratch.corners[2][2]=1000.0f;
        scratch.corners[3][0]=left;
        scratch.corners[3][1]=bottom;
        corner=0;
        scratch.corners[3][2]=1000.0f;
        /* One shared index advances the corner and normal streams.
         * With corner=1, s_view_plane_vectors[corner*3-3] is the first normal (0x004CDCA0). */
        do {
            ++corner;
            next_corner=corner&3;
            s_view_plane_vectors[corner*3-3]=scratch.corners[next_corner][2]*scratch.corners[corner-1][1]-
                scratch.corners[next_corner][1]*scratch.corners[corner-1][2];
            s_view_plane_vectors[corner*3-2]=scratch.corners[next_corner][0]*scratch.corners[corner-1][2]-
                scratch.corners[next_corner][2]*scratch.corners[corner-1][0];
            s_view_plane_vectors[corner*3-1]=scratch.corners[next_corner][1]*scratch.corners[corner-1][0]-
                scratch.corners[next_corner][0]*scratch.corners[corner-1][1];
            length=(float)sqrt(s_view_plane_vectors[corner*3-1]*s_view_plane_vectors[corner*3-1]+
                s_view_plane_vectors[corner*3-2]*s_view_plane_vectors[corner*3-2]+
                s_view_plane_vectors[corner*3-3]*s_view_plane_vectors[corner*3-3]);
            /* No zero-length guard appears in the original. */
            s_view_plane_vectors[corner*3-3]=(float)(s_view_plane_vectors[corner*3-3]/length*FT_VISIBLE_NORMAL_SCALE);
            s_view_plane_vectors[corner*3-2]=(float)(s_view_plane_vectors[corner*3-2]/length*FT_VISIBLE_NORMAL_SCALE);
            s_view_plane_vectors[corner*3-1]=(float)(s_view_plane_vectors[corner*3-1]/length*FT_VISIBLE_NORMAL_SCALE);
        } while(corner < 4);
    }

    state=FT_VISIBLE_STATE;
    pitch=state->angle_x*FT_VIEW_ANGLE_SCALE;
    yaw=*yaw_pointer*FT_VIEW_ANGLE_SCALE;
    cosine_pitch=cos(pitch);
    cosine_yaw=cos(yaw);
    sine_pitch=sin(pitch);
    roll=state->angle_z*FT_VIEW_ANGLE_SCALE;
    sine_yaw=sin(yaw);
    cosine_roll=(float)cos(roll);
    sine_pitch_sine_yaw=(float)(sine_pitch * sine_yaw);
    sine_roll=sin(roll);
    s_view_rotation[0]=(float)(cosine_roll*cosine_yaw+sine_pitch_sine_yaw*sine_roll);
    s_view_rotation[1]=(float)(cosine_roll*sine_pitch_sine_yaw-cosine_yaw*sine_roll);
    s_view_rotation[2]=sine_pitch_sine_yaw;
    s_view_rotation[3]=(float)(cosine_pitch * sine_roll);
    s_view_rotation[4]=(float)(cosine_roll*cosine_pitch);
    s_view_rotation[5]=(float)-sine_pitch;
    s_view_rotation[6]=(float)(sine_roll*(sine_pitch*cosine_yaw)-cosine_roll*sine_yaw);
    s_view_rotation[7]=(float)(sine_yaw*sine_roll+cosine_roll*(sine_pitch*cosine_yaw));
    s_view_plane_vectors[12 + 0]=0.0f;
    s_view_rotation[8]=(float)(cosine_pitch*cosine_yaw);
    s_view_plane_vectors[12 + 1]=0.0f;
    s_view_plane_vectors[12 + 2]=0.0f;
    normal=s_view_plane_vectors;
    normal_z=normal + 2;
    /* Rotate four plane normals and the point (fifth vector) into the
     * indexed local plane records; the state reloads after each __ftol
     * follow from this indexed form. */
    vector=0;
    do {
        scratch.planes[vector*4]=(int32_t)(normal_z[0]*sine_pitch_sine_yaw+
            normal_z[-1]*s_view_rotation[1]+normal_z[-2]*s_view_rotation[0]);
        scratch.planes[vector*4+1]=(int32_t)(normal_z[-2]*s_view_rotation[3]+
            normal_z[-1]*s_view_rotation[4]+normal_z[0]*s_view_rotation[5]);
        scratch.planes[vector*4+2]=(int32_t)(normal_z[0]*s_view_rotation[8]+
            normal_z[-1]*s_view_rotation[7]+normal_z[-2]*s_view_rotation[6]);
        vector++;
        normal_z += 3;
    } while(normal_z<s_view_plane_vectors+17);
    tx=(int32_t)(FT_VISIBLE_STATE->position_x-(double)scratch.planes[16]);
    ty=(int32_t)(FT_VISIBLE_STATE->position_y-(double)scratch.planes[17]);
    tz=(int32_t)(*z_pointer-(double)scratch.planes[18]);
    remaining=*nearby_count;
    FT_VISIBLE_STATE->nearby_count_mirror=remaining;
    *nearby_count=0;
    plane=&scratch.planes[3];
    do {
        plane[0]=-(plane[-1]*tz+plane[-2]*ty+plane[-3]*tx);
        plane+=4;
    } while(plane<&scratch.planes[19]);
    if(0 < remaining) {
        output_cursor=output;
        input_cursor=output;
        do {
            object=*input_cursor;
            accumulator=0;
            radius=(int32_t)object->radius_22<<18;
            plane=&scratch.planes[2];
            do {
                plane_value=plane[-1]*object->coord_10+plane[-2]*object->coord_0c+
                    plane[0]*object->coord_14+plane[1]+radius;
                accumulator |= (plane_value);
                if(0 > accumulator) break;
                plane += 4;
            } while(plane<&scratch.planes[18]);
            /* The original also rejects the all-zero accumulator. */
            if(0 < accumulator) {
                ++output_cursor;
                output_cursor[-1]=object;
                (*nearby_count)++;
            }
            ++input_cursor;
            --remaining;
        } while(0 != remaining);
    }
    return 0;
}


/* Builds mesh/vertex command pairs and projects ordinary mesh vertices.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

/* Keep the distinct state reloads present around the CRT conversions. */
#define FT_POLYGON_STATE ((FtPolygonRendererState *)(uintptr_t)(*(const FtAddress32 *)(const void *)&g_world_renderer_state))

/* Recomp (étape 7) : donne à ft_render la caméra et les objets visibles de la vue, avant la
 * projection du jeu ; le moteur GPU les trace en 3D, le moteur logiciel les ignore. */
static void submit_render_scene_view(void)
{
    const FtPolygonRendererState *state = FT_POLYGON_STATE;
    const FtAddress32 *visible = (const FtAddress32 *)(uintptr_t)g_world_dword_pool1500;
    FtRenderViewport viewport;
    FtRenderCamera camera;
    FtRenderObject *objects;
    FtRenderSceneTables tables;
    int32_t index;

    viewport.left = g_software_render_parameters.viewport_left;
    viewport.top = g_software_render_parameters.viewport_top;
    viewport.right = g_software_render_parameters.viewport_right;
    viewport.bottom = g_software_render_parameters.viewport_bottom;
    camera.position[0] = state->position_x;
    camera.position[1] = state->position_y;
    camera.position[2] = state->position_z;
    camera.angles_tenth_degree[0] = state->angle_x;
    camera.angles_tenth_degree[1] = state->angle_y;
    camera.angles_tenth_degree[2] = state->angle_z;
    camera.projection_scale = state->projection_scale;
    camera.scale_x = state->scale_x;
    camera.scale_y = state->scale_y;
    camera.depth_bias = state->depth_bias;
    camera.center_x = state->center_x;
    camera.center_y = state->center_y;
    tables.translucent = (const unsigned char *)(uintptr_t)g_world_transparent_overlay_table;
    tables.overlay = (const unsigned char *)(uintptr_t)g_race_world_render_data;
    tables.color_blend = (const unsigned char *)(uintptr_t)g_world_color_blend_table;
    tables.shade = (const unsigned char *)(uintptr_t)g_software_render_parameters.level_shadow_data;
    objects = ft_render_scene_add_view(&viewport, &camera, &tables);
    if (objects == NULL) {
        return;
    }
    for (index = 0; index < state->object_count && index < FT_RENDER_SCENE_MAX_OBJECTS; ++index) {
        const FtSpatialObject *object = (const FtSpatialObject *)(uintptr_t)visible[index];

        objects[index].mesh = (const int *)(uintptr_t)object->mesh_04;
        objects[index].position[0] = object->coord_0c;
        objects[index].position[1] = object->coord_10;
        objects[index].position[2] = object->coord_14;
        objects[index].angles[0] = object->angle_x;
        objects[index].angles[1] = object->angle_y;
        objects[index].angles[2] = object->angle_z;
        objects[index].tag = object->object_tag;
        /* Jeu de textures de l'objet : table de pointeurs dont l'indice -5 est le niveau de
         * détail le plus fin (lu ainsi par les émetteurs de triangles). */
        objects[index].texture_set = NULL;
        if (object->user_08 < 1000u) {
            const FtAddress32 *resource_data = (const FtAddress32 *)(uintptr_t)
                ((const FtAddress32 *)(uintptr_t)g_world_dword_pool1000)[object->user_08];

            if (resource_data != NULL) {
                objects[index].texture_set = (const unsigned char *)(uintptr_t)resource_data[-5];
            }
        }
    }
    ft_render_scene_set_object_count((int)index);
}

/* Origine : 0x00449FA0 BuildWorldRendererPolygonCommands. */
/* Parameters: none. No return value.
 * Commands contain a mesh pointer and its projected vertex pointer, stride8.
 * A nonzero object short at +18/+1A/+1C uses the original variant callee.
 */
void __cdecl ft_scene_build_world_renderer_polygon_commands(void)
{
    /* Keep the measured local and independent update order for
     * MSVC 4.2 allocation in this compilation unit. */
    FtPolygonRendererState *state;
    double *projection_scale;
    double pitch,yaw,roll; float cp,cy,sp,sy,sr;
    int32_t initial_scale_x,center_x,center_y;
    int32_t integer_x,integer_y,integer_z,dx,y_numerator;
    float cr,scale_x,scale_y,sp_sy,sp_cy;

    int32_t fraction_x,fraction_y,fraction_z;
    int32_t object_index,command_offset,input_offset;
    FtSpatialObject *object;
    int32_t *mesh,*vertex;
    FtAddress32 *command;
    int32_t old_count,remaining,mesh_index;
    int32_t dy,dz,vx,vy,vz,x_numerator,depth;

    submit_render_scene_view();
    state=FT_POLYGON_STATE;
    projection_scale=&state->projection_scale;
    if(0.0<*projection_scale) g_render_triangle_orientation_xor_mask=0;
    else g_render_triangle_orientation_xor_mask=-1;
    state=FT_POLYGON_STATE;
    initial_scale_x=state->scale_x;
    if(300 < initial_scale_x) {
        ft_scene_process_world_renderer_polygon_batch();
        return;
    }
    state=FT_POLYGON_STATE;
    state->vertex_count=0;
    s_view_depth_bias=state->depth_bias<<2;
    pitch=state->angle_x*(-0.0017453292519943333);
    center_x=state->center_x;
    s_view_center_x_fixed8=center_x<<8;
    cp=cos(pitch);
    center_y=state->center_y;
    s_view_center_y_fixed8=center_y<<8;
    yaw=state->angle_y*(-0.0017453292519943333);
    /* Capture roll before yaw's trig uses for the measured x87 lifetimes. */
    roll=state->angle_z*(-0.0017453292519943333);
    cy=cos(yaw);
    sp=sin(pitch);
    sy=sin(yaw);
    cr=(float)cos(roll);
    sr=sin(roll);
    sp_sy=(float)(sp*sy);
    scale_x=(float)((double)-initial_scale_x * *projection_scale*1024.0);
    scale_y=(float)((double)-state->scale_y*1024.0);
    /* These single-precision intermediates are explicit stores in the ASM. */
    s_view_rotation[0]=(float)((cr*cy-sp_sy*sr)*scale_x);
    sp_cy=(float)(sp*cy);
    s_view_rotation[1]=(float)(-(scale_x*cp*sr));
    s_view_rotation[2]=(float)((cr*sy+(sp*cy)*sr)*scale_x);
    s_view_rotation[3]=(float)((cy*sr+sp_sy*cr)*scale_y);
    s_view_rotation[4]=(float)(scale_y*cp*cr);
    s_view_rotation[6]=(float)(-(sy*cp)*262144.0);
    s_view_rotation[7]=(float)(sp*262144.0);
    s_view_rotation[5]=(float)((sr*sy-sp_cy*cr)*scale_y);
    s_view_rotation[8]=(float)(cy*cp*262144.0);
    s_view_fixed_matrix[0]=(int32_t)s_view_rotation[0];
    s_view_fixed_matrix[1]=(int32_t)s_view_rotation[1];
    s_view_fixed_matrix[2]=(int32_t)s_view_rotation[2];
    s_view_fixed_matrix[3]=(int32_t)s_view_rotation[3];
    s_view_fixed_matrix[4]=(int32_t)s_view_rotation[4];
    s_view_fixed_matrix[5]=(int32_t)s_view_rotation[5];
    s_view_fixed_matrix[6]=(int32_t)s_view_rotation[6];
    s_view_fixed_matrix[7]=(int32_t)s_view_rotation[7];
    s_view_fixed_matrix[8]=(int32_t)s_view_rotation[8];
    integer_x=(int32_t)FT_POLYGON_STATE->position_x;
    fraction_x=(int32_t)((FT_POLYGON_STATE->position_x-(double)integer_x)*4096.0);
    integer_y=(int32_t)FT_POLYGON_STATE->position_y;
    fraction_y=(int32_t)((FT_POLYGON_STATE->position_y-(double)integer_y)*4096.0);
    integer_z=(int32_t)FT_POLYGON_STATE->position_z;
    fraction_z=(int32_t)((FT_POLYGON_STATE->position_z-(double)integer_z)*4096.0);
    /* /4096 is signed truncation; replacing it with >>12 changes negatives. */
    s_view_translation_x=(fraction_x*s_view_fixed_matrix[0]+fraction_z*s_view_fixed_matrix[2]+fraction_y*s_view_fixed_matrix[1])/4096;
    s_view_translation_y=(fraction_x*s_view_fixed_matrix[3]+fraction_z*s_view_fixed_matrix[5]+fraction_y*s_view_fixed_matrix[4])/4096;
    s_view_translation_z=(fraction_x*s_view_fixed_matrix[6]+fraction_z*s_view_fixed_matrix[8]+fraction_y*s_view_fixed_matrix[7])/4096;
    object_index=0;
    if(0 < FT_POLYGON_STATE->object_count) {
        command_offset=0;
        input_offset=0;
        do {
            state=FT_POLYGON_STATE;
            object=(FtSpatialObject *)(uintptr_t)*(FtAddress32 *)(uintptr_t)(input_offset + g_world_dword_pool1500);
            command=(FtAddress32 *)(uintptr_t)(command_offset + g_world_dword_pool3000);
            mesh=(int32_t *)(uintptr_t)object->mesh_04;
            old_count=state->vertex_count;
            vertex=(int32_t *)(uintptr_t)g_world_twelve_byte_record_pool+old_count*3;
            command[0]=(FtAddress32)(uintptr_t)mesh;
            dx=object->coord_0c-integer_x;
            dy=object->coord_10-integer_y;
            command[1]=(FtAddress32)(uintptr_t)vertex;
            dz=object->coord_14-integer_z;
            if((short)(object->angle_x|object->angle_y|object->angle_z)!=0) {
                ft_scene_transform_world_renderer_polygon_variant_a(dx,dy,dz,object,mesh);
            } else {
                mesh_index=2;
                remaining=mesh[0];
                if(remaining > 0) {
                    FT_POLYGON_STATE->vertex_count=old_count+remaining;
                    do {
                        ++mesh_index;
                        vy=dy;
                        vx=mesh[mesh_index-1]+dx;
                        vy -= (mesh[mesh_index]);
                        vz=mesh[mesh_index+1]+dz;
                        mesh_index += 2;
                        x_numerator=vx*s_view_fixed_matrix[0]+vz*s_view_fixed_matrix[2]+vy*s_view_fixed_matrix[1]-s_view_translation_x;
                        y_numerator=vx*s_view_fixed_matrix[3]+vz*s_view_fixed_matrix[5]+vy*s_view_fixed_matrix[4]-s_view_translation_y;
                        depth=s_view_depth_bias+((vx*s_view_fixed_matrix[6]+vz*s_view_fixed_matrix[8]+vy*s_view_fixed_matrix[7]-s_view_translation_z)>>16);
                        if(depth < s_view_depth_bias) depth=s_view_depth_bias;
                        vertex += 3;
                        vertex[-3]=s_view_center_x_fixed8+x_numerator/depth;
                        vertex[-1]=depth;
                        vertex[-2]=s_view_center_y_fixed8+y_numerator/depth;
                        --remaining;
                    } while(remaining!=0);
                }
            }
            command_offset += 8;
            input_offset += 4;
            ++object_index;
        } while(object_index < FT_POLYGON_STATE->object_count);
    }
}


/* Projects polygon batches with a 256 coefficient scale and fourfold output.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#define FT_BATCH_STATE ((FtPolygonBatchState *)(uintptr_t)g_world_renderer_state)

#define FT_BATCH_SINGLE(value) (value)

/* Origine : 0x0044A500 ProcessWorldRendererPolygonBatch. */
/* Parameters: none. Returns zero.
 * Commands contain a mesh pointer and its projected vertex pointer, stride8.
 * A nonzero object short at +18/+1A/+1C uses the original variant callee.
 */
int32_t __cdecl ft_scene_process_world_renderer_polygon_batch(void)
{
    /* Keep the measured local and independent update order for
     * MSVC 4.2 allocation in this compilation unit. */
    FtPolygonBatchState *state;
    double pitch,yaw,roll,cp,cy,sp,sy,sr;
    int32_t center_x;
    int32_t integer_x,integer_y,integer_z;
    int32_t fraction_x,fraction_y,fraction_z;
    int32_t object_index,command_offset,input_offset;
    float cr,scale_x,scale_y,sp_sy,sp_cy;
    FtSpatialObject *object;
    int32_t *mesh,*vertex;
    FtAddress32 *command;
    int32_t old_count,remaining,mesh_index;
    int32_t dx,dy,dz,vx,vy,vz,x_numerator,y_numerator,depth;

    state=FT_BATCH_STATE;
    depth=state->depth_bias<<2;
    state->vertex_count=0;
    s_view_depth_bias=depth;
    center_x=state->center_x;
    pitch=state->angle_x*(-0.0017453292519943333);
    s_view_center_x_fixed8=center_x<<8;
    cp=cos(pitch);
    s_view_center_y_fixed8=state->center_y<<8;
    yaw=state->angle_y * (-0.0017453292519943333);
    cy=cos(yaw);
    roll=state->angle_z*(-0.0017453292519943333);
    sp=sin(pitch);
    sy=sin(yaw);
    cr=(float)cos(roll);
    sr=sin(roll);
    /* Keep this rounded product before the scales for the x87 lifetimes. */
    sp_sy=(float)(sp * sy);
    scale_x=(float)((double)-state->scale_x*state->projection_scale*256.0);
    scale_y=(float)((double)-state->scale_y*256.0);
    /* These single-precision intermediates are explicit stores in the ASM. */
    s_view_rotation[0]=(float)((cr*cy-sp_sy*sr)*FT_BATCH_SINGLE(scale_x));
    s_view_rotation[1]=(float)(-(FT_BATCH_SINGLE(scale_x)*cp*sr));
    sp_cy=(float)(sp*cy);
    s_view_rotation[2]=(float)((cr*sy+sp_cy*sr)*FT_BATCH_SINGLE(scale_x));
    s_view_rotation[3]=(float)((cy*sr+cr*sp_sy)*FT_BATCH_SINGLE(scale_y));
    s_view_rotation[4]=(float)(FT_BATCH_SINGLE(scale_y)*cp*cr);
    s_view_rotation[6]=(float)((-(cp * sy))*262144.0);
    s_view_rotation[5]=(float)((sr*sy-cr*sp_cy)*FT_BATCH_SINGLE(scale_y));
    /* Keep this independent row after the scaled rows for its x87 lifetime. */
    s_view_rotation[7]=(float)(sp*262144.0);
    s_view_rotation[8]=(float)(cp*cy*262144.0);
    s_view_fixed_matrix[0]=(int32_t)s_view_rotation[0];
    s_view_fixed_matrix[1]=(int32_t)s_view_rotation[1];
    s_view_fixed_matrix[2]=(int32_t)s_view_rotation[2];
    s_view_fixed_matrix[3]=(int32_t)s_view_rotation[3];
    s_view_fixed_matrix[4]=(int32_t)s_view_rotation[4];
    s_view_fixed_matrix[5]=(int32_t)s_view_rotation[5];
    s_view_fixed_matrix[6]=(int32_t)s_view_rotation[6];
    s_view_fixed_matrix[7]=(int32_t)s_view_rotation[7];
    s_view_fixed_matrix[8]=(int32_t)s_view_rotation[8];
    integer_x=(int32_t)FT_BATCH_STATE->position_x;
    fraction_x=(int32_t)((FT_BATCH_STATE->position_x-(double)integer_x)*4096.0);
    integer_y=(int)FT_BATCH_STATE->position_y;
    fraction_y=(int32_t)((FT_BATCH_STATE->position_y-(double)integer_y)*4096.0);
    integer_z=(int32_t)FT_BATCH_STATE->position_z;
    fraction_z=(int32_t)((FT_BATCH_STATE->position_z-(double)integer_z)*4096.0);
    /* /4096 is signed truncation; replacing it with >>12 changes negatives. */
    s_view_translation_x=(fraction_z*s_view_fixed_matrix[2]+fraction_y*s_view_fixed_matrix[1]+fraction_x*s_view_fixed_matrix[0])/4096;
    s_view_translation_y=(fraction_z*s_view_fixed_matrix[5]+fraction_y*s_view_fixed_matrix[4]+fraction_x*s_view_fixed_matrix[3])/4096;
    s_view_translation_z=(fraction_z*s_view_fixed_matrix[8]+fraction_y*s_view_fixed_matrix[7]+fraction_x*s_view_fixed_matrix[6])/4096;
    object_index=0;
    if(FT_BATCH_STATE->object_count > 0) {
        command_offset=0;
        input_offset=0;
        do {
            object=(FtSpatialObject *)(uintptr_t)*(FtAddress32 *)(uintptr_t)(input_offset + g_world_dword_pool1500);
            command=(FtAddress32 *)(uintptr_t)(command_offset + g_world_dword_pool3000);
            mesh=(int32_t *)(uintptr_t)object->mesh_04;
            state=FT_BATCH_STATE;
            command[0]=(FtAddress32)(uintptr_t)mesh;
            old_count=state->vertex_count;
            vertex=(int32_t *)(uintptr_t)g_world_twelve_byte_record_pool+old_count*3;
            command=(FtAddress32 *)(uintptr_t)(command_offset + g_world_dword_pool3000);
            command[1]=(FtAddress32)(uintptr_t)vertex;
            dx=object->coord_0c-integer_x;
            dy=object->coord_10-integer_y;
            dz=object->coord_14-integer_z;
            if((short)(object->angle_x|object->angle_y|object->angle_z)!=0) {
                ft_scene_transform_world_renderer_polygon_variant_b(dx,dy,dz,object,mesh);
            } else {
                mesh_index=2;
                remaining=mesh[0];
                if(remaining > 0) {
                    FT_BATCH_STATE->vertex_count=old_count+remaining;
                    do {
                        vx=mesh[mesh_index] + dx;
                        vy=mesh[mesh_index+1];
                        ++mesh_index;
                        vy=dy-vy;
                        mesh_index++;
                        ++mesh_index;
                        vz=dz+mesh[mesh_index-1];
                        y_numerator=vz*s_view_fixed_matrix[5]+vy*s_view_fixed_matrix[4]+vx*s_view_fixed_matrix[3]-s_view_translation_y;
                        x_numerator=vz*s_view_fixed_matrix[2]+vy*s_view_fixed_matrix[1]+vx*s_view_fixed_matrix[0]-s_view_translation_x;
                        depth=s_view_depth_bias+((vz*s_view_fixed_matrix[8]+vy*s_view_fixed_matrix[7]+vx*s_view_fixed_matrix[6]-s_view_translation_z)>>16);
                        if(s_view_depth_bias > depth) depth=s_view_depth_bias;
                        /* Consume the numerators before their stores, so DEC
                         * follows the second IDIV and supplies the loop flags. */
                        x_numerator /= depth;
                        vertex += 3;
                        vertex[-3]=s_view_center_x_fixed8+x_numerator*4;
                        y_numerator /= depth;
                        --remaining;
                        vertex[-1]=depth;
                        vertex[-2]=s_view_center_y_fixed8+y_numerator*4;
                    } while(0 != remaining);
                }
            }
            input_offset += 4;
            command_offset += 8;
            ++object_index;
        } while(object_index < FT_BATCH_STATE->object_count);
    }
    return 0;
}



/* Origine : 0x0044AA30 TransformWorldRendererPolygonVariantA. */
/* Parameters: integer displacement dx/dy/dz, spatial object, mesh DWORD stream.
 * Returns zero. Normalizes the object's three angle shorts in place, including
 * the original inclusive 3600 endpoint. Mesh vertices begin at DWORD2.
 */
int32_t __cdecl ft_scene_transform_world_renderer_polygon_variant_a(
    int32_t dx,int32_t dy,int32_t dz,FtSpatialObject *object,int32_t *mesh)
{
    int32_t translation_x,translation_y,translation_z;
    int32_t offset_x,offset_y,offset_z;
    /* These local orders retain the measured angle and x87 register choices. */
    short angle_z,angle_y,angle_x;
    unsigned short numerator,quotient,period;
    float *cosine_table,*sine_table;
    float cp,cy,cr,sy,sp,sr;
    /* The ASM reuses the product slot for the nine fixed coefficients.
     * The union makes these disjoint lifetimes share the same storage. */
    union FtScenePolygonCoefficients { float product; int32_t fixed[9]; } coefficients;
    /* Row1 col2 remains in sp, as in the x87 stack; the other slots are stored. */
    float rotation[9];
    /* Keep all nine fixed coefficients in their original stack slots. */
    int32_t mesh_index,remaining,old_count;
    FtPolygonVariantState *state;
    int32_t *vertex;
    int32_t vx,vy,vz,x_numerator,y_numerator;

    translation_x=dz*s_view_fixed_matrix[2]+dy*s_view_fixed_matrix[1]+dx*s_view_fixed_matrix[0]-s_view_translation_x;
    translation_y=dz*s_view_fixed_matrix[5]+dy*s_view_fixed_matrix[4]+dx*s_view_fixed_matrix[3]-s_view_translation_y;
    translation_z=dz*s_view_fixed_matrix[8]+dy*s_view_fixed_matrix[7]+dx*s_view_fixed_matrix[6]-s_view_translation_z;
    angle_x=object->angle_x;
    angle_y=object->angle_y;
    angle_z=object->angle_z;
    /* The sign-extended short OR is compared as unsigned in the original. */
    if((uint32_t)(int32_t)(short)(angle_x|angle_y|angle_z)>3600) {
        if(0 > angle_x) {
            numerator=(unsigned short)(3599-angle_x);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_x=(short)(quotient*period+angle_x);
        }
        if(0 > angle_y) {
            numerator=(unsigned short)(3599-angle_y);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_y=(short)(quotient*period+angle_y);
        }
        if(angle_z < 0) {
            period=3600;
            numerator=(unsigned short)(3599-angle_z);
            quotient=(unsigned short)(numerator/period);
            object->angle_z=(short)(quotient*period+angle_z);
        }
        angle_x=object->angle_x;
        if(angle_x > 3600) {
            numerator=(unsigned short)(angle_x-1);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_x=(short)(angle_x-quotient*period);
        }
        angle_y=object->angle_y;
        if(angle_y > 3600) {
            numerator=(unsigned short)(angle_y-1);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_y=(short)(angle_y-quotient*period);
        }
        angle_z=object->angle_z;
        if(3600 < angle_z) {
            numerator=(unsigned short)(angle_z-1);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_z=(short)(angle_z-quotient*period);
        }
    }
    offset_x=(int32_t)object->angle_x*4;
    offset_y=(int32_t)object->angle_y*4;
    cosine_table=(float *)(uintptr_t)g_world_sine_table_offset900;
    offset_z=(int32_t)object->angle_z*4;
    sine_table=(float *)(uintptr_t)g_world_sine_table_base;
    /* Table initialization proves these reads: cp/cy/cr are cosines;
     * sp/sy are negative sines, sr is the positive sine of angle Z. */
    cy=*(float *)((unsigned char *)cosine_table+21600-offset_y);
    cp=*(float *)((unsigned char *)cosine_table+21600-offset_x);
    cr=*(float *)((unsigned char *)cosine_table+7200+offset_z);
    sp=*(float *)((unsigned char *)sine_table+21600-offset_x);
    sy=*(float *)((unsigned char *)sine_table+21600-offset_y);
    sr=*(float *)((unsigned char *)sine_table+7200+offset_z);
    coefficients.product=(float)(sp*sy);
    rotation[0]=(float)(cy*cr+sr*coefficients.product);
    rotation[1]=(float)(coefficients.product*cr-sr*cy);
    rotation[2]=(float)(cp*sy);
    rotation[3]=(float)(-(sr * cp));
    rotation[4]=(float)(-(cp*cr));
    /* Keep the float snapshot and the extended first use as separate work. */
    coefficients.product=(float)(sp*cy);
    rotation[6]=(float)((sp * cy)*sr-sy*cr);
    rotation[7]=(float)(sy*sr+coefficients.product*cr);
    rotation[8]=(float)(cp * cy);
    /* The remaining coefficient is sp itself, held by the original x87 stack.
     * Keep these nine compositions explicit, with their observed sum order. */
    coefficients.fixed[0]=(int32_t)((rotation[6]*s_view_rotation[2]+rotation[3]*s_view_rotation[1])+rotation[0]*s_view_rotation[0]);
    coefficients.fixed[1]=(int32_t)((rotation[7]*s_view_rotation[2]+rotation[4]*s_view_rotation[1])+rotation[1]*s_view_rotation[0]);
    coefficients.fixed[2]=(int32_t)((rotation[8]*s_view_rotation[2]+rotation[2]*s_view_rotation[0])+s_view_rotation[1]*sp);
    coefficients.fixed[3]=(int32_t)((rotation[6]*s_view_rotation[5]+rotation[3]*s_view_rotation[4])+rotation[0]*s_view_rotation[3]);
    coefficients.fixed[4]=(int32_t)((rotation[7]*s_view_rotation[5]+rotation[1]*s_view_rotation[3])+rotation[4]*s_view_rotation[4]);
    coefficients.fixed[5]=(int32_t)((rotation[8]*s_view_rotation[5]+rotation[2]*s_view_rotation[3])+s_view_rotation[4]*sp);
    coefficients.fixed[6]=(int32_t)((rotation[3]*s_view_rotation[7]+rotation[6]*s_view_rotation[8])+rotation[0]*s_view_rotation[6]);
    coefficients.fixed[7]=(int32_t)((rotation[1]*s_view_rotation[6]+rotation[4]*s_view_rotation[7])+rotation[7]*s_view_rotation[8]);
    coefficients.fixed[8]=(int32_t)((rotation[2]*s_view_rotation[6]+rotation[8]*s_view_rotation[8])+s_view_rotation[7]*sp);
    mesh_index=2;
    remaining=mesh[0];
    if(remaining > 0) {
        state=(FtPolygonVariantState *)(uintptr_t)g_world_renderer_state;
        old_count=state->vertex_count;
        vertex=(int32_t *)(uintptr_t)g_world_twelve_byte_record_pool+old_count*3;
        /* Consume the old count after forming the output address. */
        old_count+=remaining;
        state->vertex_count=old_count;
        do {
            ++mesh_index;
            ++mesh_index;
            vy=mesh[mesh_index-1];
            vx=mesh[mesh_index-2];
            vz=mesh[mesh_index];
            x_numerator=translation_x+(vy*coefficients.fixed[1]+vz*coefficients.fixed[2]+vx*coefficients.fixed[0]);
            ++mesh_index;
            y_numerator=translation_y+(vz*coefficients.fixed[5]+vy*coefficients.fixed[4]+vx*coefficients.fixed[3]);
            /* The table offset is dead; its local now carries vertex depth.
             * A separate depth local changes MSVC 4.2's register allocation. */
            offset_z=s_view_depth_bias+((vz*coefficients.fixed[8]+vy*coefficients.fixed[7]+vx*coefficients.fixed[6]+translation_z)>>16);
            if(offset_z < s_view_depth_bias) offset_z=s_view_depth_bias;
            vertex += 3;
            vertex[-3]=s_view_center_x_fixed8+x_numerator/offset_z;
            vertex[-1]=offset_z;
            vertex[-2]=s_view_center_y_fixed8+y_numerator/offset_z;
            --remaining;
        } while(remaining != 0);
    }
    return 0;
}


/* Origine : 0x0044AF50 TransformWorldRendererPolygonVariantB. */
/* Parameters: integer displacement dx/dy/dz, spatial object, mesh DWORD stream.
 * Returns zero. Normalizes the object's three angle shorts in place, including
 * the original inclusive 3600 endpoint. Mesh vertices begin at DWORD2.
 */
int32_t __cdecl ft_scene_transform_world_renderer_polygon_variant_b(
    int32_t dx,int32_t dy,int32_t dz,FtSpatialObject *object,int32_t *mesh)
{
    /* Keep the measured local and independent update order for
     * MSVC 4.2 allocation in this compilation unit. */
    int32_t translation_x,translation_y,translation_z;
    short angle_z,angle_x,angle_y;
    float *cosine_table,*sine_table;
    unsigned short numerator,quotient,period;
    int32_t offset_x,offset_y,offset_z;
    float cp,cy,cr,sp,sy,sr;
    /* Product and fixed coefficients have disjoint lifetimes in the ASM. */
    union FtScenePolygonCoefficients { float product; int32_t fixed[9]; } coefficients;
    /* Row1 col2 remains in sp, as in the x87 stack; the other slots are stored. */
    float rotation[9];
    /* Keep all nine fixed coefficients in their original stack slots. */
    int32_t mesh_index,remaining,old_count;
    int32_t *vertex;
    FtPolygonVariantState *state;
    int32_t vx,vy,vz,x_numerator,y_numerator,depth;

    translation_x=dz*s_view_fixed_matrix[2]+dy*s_view_fixed_matrix[1]+dx*s_view_fixed_matrix[0]-s_view_translation_x;
    translation_y=dz*s_view_fixed_matrix[5]+dy*s_view_fixed_matrix[4]+dx*s_view_fixed_matrix[3]-s_view_translation_y;
    translation_z=dz*s_view_fixed_matrix[8]+dy*s_view_fixed_matrix[7]+dx*s_view_fixed_matrix[6]-s_view_translation_z;
    angle_x=object->angle_x;
    angle_y=object->angle_y;
    angle_z=object->angle_z;
    /* The sign-extended short OR is compared as unsigned in the original. */
    if((uint32_t)(int32_t)(short)(angle_x|angle_y|angle_z)>3600) {
        if(angle_x<0) {
            period=3600;
            numerator=(unsigned short)(3599-angle_x);
            quotient=(unsigned short)(numerator/period);
            object->angle_x=(short)(quotient*period+angle_x);
        }
        if(0 > angle_y) {
            numerator=(unsigned short)(3599-angle_y);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_y=(short)(quotient*period+angle_y);
        }
        if(angle_z<0) {
            period=3600;
            numerator=(unsigned short)(3599-angle_z);
            quotient=(unsigned short)(numerator/period);
            object->angle_z=(short)(quotient*period+angle_z);
        }
        angle_x=object->angle_x;
        if(3600 < angle_x) {
            numerator=(unsigned short)(angle_x-1);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_x=(short)(angle_x-quotient*period);
        }
        angle_y=object->angle_y;
        if(3600 < angle_y) {
            numerator=(unsigned short)(angle_y-1);
            period=3600;
            quotient=(unsigned short)(numerator/period);
            object->angle_y=(short)(angle_y-quotient*period);
        }
        angle_z=object->angle_z;
        if(3600 < angle_z) {
            period=3600;
            numerator=(unsigned short)(angle_z-1);
            quotient=(unsigned short)(numerator/period);
            object->angle_z=(short)(angle_z-quotient*period);
        }
    }
    offset_z=(int32_t)object->angle_z*4;
    offset_x=(int32_t)object->angle_x*4;
    sine_table=(float *)(uintptr_t)g_world_sine_table_base;
    cosine_table=(float *)(uintptr_t)g_world_sine_table_offset900;
    offset_y=(int32_t)object->angle_y*4;
    /* Table initialization proves these reads: cp/cy/cr are cosines;
     * sp/sy are negative sines, sr is the positive sine of angle Z. */
    cy=*(float *)((unsigned char *)cosine_table+21600-offset_y);
    cp=*(float *)((unsigned char *)cosine_table+21600-offset_x);
    cr=*(float *)((unsigned char *)cosine_table+7200+offset_z);
    sr=*(float *)((unsigned char *)sine_table+7200+offset_z);
    sp=*(float *)((unsigned char *)sine_table+21600-offset_x);
    sy=*(float *)((unsigned char *)sine_table+21600-offset_y);
    coefficients.product=(float)(sp * sy);
    rotation[0]=(float)(cy*cr+sr*coefficients.product);
    rotation[1]=(float)(coefficients.product*cr-sr*cy);
    rotation[2]=(float)(cp*sy);
    rotation[3]=(float)(-(sr*cp));
    rotation[4]=(float)(-(cp*cr));
    /* Keep the float snapshot and the extended first use as separate work. */
    coefficients.product=(float)(sp*cy);
    rotation[6]=(float)((sp*cy)*sr-sy*cr);
    rotation[7]=(float)(sy*sr+coefficients.product*cr);
    rotation[8]=(float)(cp*cy);
    /* The remaining coefficient is sp itself, held by the original x87 stack.
     * Keep these nine compositions explicit, with their observed sum order. */
    coefficients.fixed[0]=(int32_t)((rotation[6]*s_view_rotation[2]+rotation[3]*s_view_rotation[1])+rotation[0]*s_view_rotation[0]);
    coefficients.fixed[1]=(int32_t)((rotation[7]*s_view_rotation[2]+rotation[4]*s_view_rotation[1])+rotation[1]*s_view_rotation[0]);
    coefficients.fixed[2]=(int32_t)((rotation[8]*s_view_rotation[2]+rotation[2]*s_view_rotation[0])+s_view_rotation[1]*sp);
    coefficients.fixed[3]=(int32_t)((rotation[6]*s_view_rotation[5]+rotation[3]*s_view_rotation[4])+rotation[0]*s_view_rotation[3]);
    coefficients.fixed[4]=(int32_t)((rotation[7]*s_view_rotation[5]+rotation[1]*s_view_rotation[3])+rotation[4]*s_view_rotation[4]);
    coefficients.fixed[5]=(int32_t)((rotation[8]*s_view_rotation[5]+rotation[2]*s_view_rotation[3])+s_view_rotation[4]*sp);
    coefficients.fixed[6]=(int32_t)((rotation[3]*s_view_rotation[7]+rotation[6]*s_view_rotation[8])+rotation[0]*s_view_rotation[6]);
    coefficients.fixed[7]=(int32_t)((rotation[1]*s_view_rotation[6]+rotation[7]*s_view_rotation[8])+rotation[4]*s_view_rotation[7]);
    coefficients.fixed[8]=(int32_t)((rotation[2]*s_view_rotation[6]+rotation[8]*s_view_rotation[8])+s_view_rotation[7]*sp);
    mesh_index=2;
    remaining=mesh[0];
    if(remaining>0) {
        state=(FtPolygonVariantState *)(uintptr_t)g_world_renderer_state;
        old_count=state->vertex_count;
        vertex=(int32_t *)(uintptr_t)g_world_twelve_byte_record_pool+old_count*3;
        state->vertex_count=old_count + remaining;
        do {
            ++mesh_index;
            ++mesh_index;
            vy=mesh[mesh_index-1];
            vx=mesh[mesh_index-2];
            mesh_index++;
            vz=mesh[mesh_index-1];
            x_numerator=translation_x+(vy*coefficients.fixed[1]+vz*coefficients.fixed[2]+vx*coefficients.fixed[0]);
            y_numerator=translation_y+(vz*coefficients.fixed[5]+vy*coefficients.fixed[4]+vx*coefficients.fixed[3]);
            depth=s_view_depth_bias+((vy*coefficients.fixed[7]+vz*coefficients.fixed[8]+vx*coefficients.fixed[6]+translation_z)>>16);
            if(depth < s_view_depth_bias) depth=s_view_depth_bias;
            vertex += 3;
            /* Multiply the quotient after the signed division, as in the ASM. */
            vertex[-3]=s_view_center_x_fixed8+(x_numerator/depth)*4;
            vertex[-1]=depth;
            vertex[-2]=s_view_center_y_fixed8+(y_numerator/depth)*4;
            remaining--;
        } while(remaining != 0);
    }
    return 0;
}

/* Origine : 0x0044B460 ReturnZeroBeforeRendererRotationMatrixBuild. */
int32_t ft_scene_return_zero_before_renderer_rotation_matrix_build(void)
{
    return 0;
}

#define FT_WORLD_RENDERER_STATE \
    ((FtWorldRendererStatePartial *)(uintptr_t)g_world_renderer_state)
#define FT_WORLD_RENDERER_ANGLE_SCALE (-0.0017453292519943333)
#define FT_WORLD_RENDERER_MATRIX_SCALE 16384.0
/* This sixteen-parameter inline is not emitted. It preserves the measured
 * MSVC 4.2 x87 allocation; it is not an original routine declaration. */


/* Origine : 0x0044B470 BuildWorldRendererFixedRotationMatrix3x3. */
/*
 * Build the fixed-point rotation matrix from the renderer angles.
 *
 * Parameters: matrix receives the nine coefficients, scaled by 16384.
 * Returns: nothing.
 */
void ft_scene_build_world_renderer_fixed_rotation_matrix_3x3(
    FtFixedRotationMatrix3x3 *matrix)
{
    FtWorldRendererStatePartial *state;
    /* Declaration order preserves the original x87 lifetimes under /O2 /G5. */
    double angle_x;
    double angle_y;
    double angle_z;
    double cosine_x;
    double cosine_y;
    double cosine_z;
    double sine_x;
    double sine_z;
    double sine_x_sine_y;
    double sine_y;
    double sine_x_cosine_y;
    double cosine_y_sine_z;

    state = FT_WORLD_RENDERER_STATE;
    angle_x = state->rotation_x_tenths_degrees_18 *
        FT_WORLD_RENDERER_ANGLE_SCALE;
    cosine_x = cos(angle_x);
    angle_y = state->rotation_y_tenths_degrees_20 *
        FT_WORLD_RENDERER_ANGLE_SCALE;
    cosine_y = cos(angle_y);
    angle_z = state->rotation_z_tenths_degrees_28 *
        FT_WORLD_RENDERER_ANGLE_SCALE;
    cosine_z = cos(angle_z);
    sine_x = sin(angle_x);
    sine_y = sin(angle_y);
    sine_z = sin(angle_z);

    matrix->m00 = (int32_t)((cosine_z * cosine_y -
                             (sine_x_sine_y = sine_x * sine_y) * sine_z) *
                            FT_WORLD_RENDERER_MATRIX_SCALE);
    /* The negated product folds the scale into one -16384.0 literal. */
    matrix->m01 = (int32_t)(-(cosine_x * sine_z) * 16384.0);
    matrix->m02 = (int32_t)((cosine_z * sine_y +
                             (sine_x_cosine_y = sine_x * cosine_y) * sine_z) *
                            FT_WORLD_RENDERER_MATRIX_SCALE);
    /* Keep this product separate so it precedes the reloaded double product. */
    cosine_y_sine_z = cosine_y * sine_z;
    matrix->m10 = (int32_t)((cosine_y_sine_z +
                             cosine_z * sine_x_sine_y) *
                            FT_WORLD_RENDERER_MATRIX_SCALE);
    matrix->m11 = (int32_t)(cosine_z * cosine_x *
                            FT_WORLD_RENDERER_MATRIX_SCALE);
    matrix->m12 = (int32_t)((sine_z * sine_y -
                             cosine_z * sine_x_cosine_y) *
                            FT_WORLD_RENDERER_MATRIX_SCALE);
    matrix->m20 = (int32_t)(-(cosine_x * sine_y) * 16384.0);
    matrix->m21 = (int32_t)(sine_x * FT_WORLD_RENDERER_MATRIX_SCALE);
    matrix->m22 = (int32_t)(cosine_x * cosine_y *
                            FT_WORLD_RENDERER_MATRIX_SCALE);
}

/* World renderer commands: dispatch, clipping and depth-bucket emission
 * (0x0044B5A0-0x0044F19D). */

/* Renderer opcode handlers, one per opcode 0..23 (17 and 21 are
 * switched by ft_scene_select_world_renderer_rasterizer_callbacks). */

/*
 * depth_bias de l'état de rendu moins (depth_bias / 4 + 1), le quart étant rangé dans l'état du
 * rastériseur de triangles. Origine : 0x005C53C8 g_FtObservedAbsoluteData_005C53C8.
 */
int32_t g_scene_depth_bias_minus_quarter;

/* Origine : 0x0044B5A0 ReturnZeroBeforeRasterizerDispatchSelection. */
/*
 * Returns zero; its original role is not established.
 *
 * Parameters: none.
 * Returns: zero.
 */
int __cdecl ft_scene_return_zero_before_rasterizer_dispatch_selection(void)
{
    return 0;
}

/* Origine : 0x0044B5B0 SelectWorldRendererRasterizerCallbacks. */
/*
 * Choisit deux callbacks de rasterisation selon l'etat courant du renderer et
 * remet deux champs de dispatch a zero.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void __cdecl ft_scene_select_world_renderer_rasterizer_callbacks(void)
{
    /* Word offsets 34/22/26/27 are the original fields 88/58/68/6C. */
    int32_t *renderer_state;
    int32_t count;
    int32_t quarter_count;
    int32_t world_state;

    renderer_state = (int32_t *)g_world_renderer_state;
    count = renderer_state[34];
    quarter_count = (count >> 2) + 1;
    (*(int32_t *)(g_render_triangle_rasterizer_state + 124)) = quarter_count;
    g_scene_depth_bias_minus_quarter = count - quarter_count;

    if (g_scene_texel_variants_disabled == 0) {
        world_state = g_scene_texture_detail_enabled;
        if (renderer_state[22] == 0) {
            if (world_state == 0) {
                g_render_opcode_dispatch_table[17] = ft_scene_emit_triangle_command_bucket_payloads;
            } else {
                g_render_opcode_dispatch_table[17] = ft_scene_rasterize_world_renderer_triangle_variant_dd_90;
            }
        } else {
            if (world_state == 0) {
                g_render_opcode_dispatch_table[17] = ft_scene_emit_depth_interpolated_type17_triangle_command_buckets;
            } else {
                g_render_opcode_dispatch_table[17] = ft_scene_emit_resource_detail_interpolated_triangle_commands;
            }
        }
        if (world_state == 0) {
            g_render_opcode_dispatch_table[21] = ft_scene_process_renderer_opcode21;
        } else {
            g_render_opcode_dispatch_table[21] = ft_scene_emit_biased_resource_detail_triangle_commands;
        }
    } else {
        if (renderer_state[22] == 0) {
            if (g_scene_texture_detail_enabled == 0) {
                g_render_opcode_dispatch_table[17] = ft_scene_emit_triangle_command_bucket_payloads;
            } else {
                g_render_opcode_dispatch_table[17] = ft_scene_emit_type17_triangle_command_buckets;
            }
        } else {
            g_render_opcode_dispatch_table[17] = ft_scene_emit_depth_interpolated_type17_triangle_command_buckets;
        }
        g_render_opcode_dispatch_table[21] = ft_scene_process_renderer_opcode21;
    }
    renderer_state[26] = 0;
    renderer_state[27] = 0;
}

/* Origine : 0x0044B690 EnableRasterizerFlagByOffset50DD6C. */
void ft_scene_stop_command_list(void)
{
    s_command_list_remaining = 1;
}

/* Origine : 0x0044B6A0 CollectAndClearRendererBucketPayloads. */
/* Parameters: none. Returns zero after terminating the output with a null entry.
 * Bucket nodes and the output array occupy separate buffers (/Oa).
 */
int32_t __cdecl ft_scene_collect_and_clear_renderer_bucket_payloads(void)
{
    FtValueNode **head;
    uint32_t *output;
    int32_t output_count;
    FtValueNode *node;
    int32_t outer_count;

    head = (FtValueNode **)(g_gfx_spatial_bucket_head_table_base + 23996);
    outer_count = 5999;
    output = (uint32_t *)g_world_record_pool_base;
    output_count = 0;

    do {
        node = *head;
        if (node != 0) {
            output[output_count++] = node->value;
            while (node->next != 0) {
                node = node->next;
                output[output_count++] = node->value;
            }
        }
        *head = 0;
        --head;
    } while (--outer_count >= 0);

    output[output_count] = 0;
    return 0;
}

/* Origine : 0x0044B710 EmitTaggedRendererBucketPayload. */
void __cdecl ft_scene_emit_tagged_renderer_bucket_payload(void)
{
    int32_t *command;
    int32_t *triplets;
    int32_t index;
    int32_t depth;
    FtBucketNode *node;
    int32_t *payload;
    FtBucketNode *next_node;
    FtBucketNode **heads;

    command = (int32_t *)g_render_current_command_cursor;
    triplets = (int32_t *)g_render_current_triplet_table_base;
    index = command[1] * 3;
    depth = triplets[index + 2];
    if (depth > 200) {
        node = (FtBucketNode *)g_render_bucket_node_allocation_cursor;
        payload = node->payload;
        payload[0] = command[0] & 0xffff;
        payload[1] = triplets[index];
        payload[2] = triplets[index + 1];
        payload[5] = 0;
        payload[4] = command[2];
        depth *= 3;
        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            depth = (depth >> 4) - 92;
            if (depth < 0) depth = 0;
        } else {
            depth >>= 4;
        }
        next_node = node + 1;
        next_node->payload = payload + 6;
        if (depth >= 6000) depth = 5999;
        heads = (FtBucketNode **)g_gfx_spatial_bucket_head_table_base;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        node->next = heads[depth];
        heads[depth] = node;
    }
    g_render_current_command_cursor = (uint32_t)(command + 3);
}

/* Origine : 0x0044B7C0 EmitPairedTripletRendererBucketPayload40ZeroTail. */
/* Emit paired-triplet payload40 with two zero tail words when depth sum>400.
 * Parameters: none. Returns: nothing. Always advance command by 16 bytes.
 */
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload40_zero_tail(void)
{
    int32_t *command;
    int32_t first_index;
    FtRendererPairedTripletPayload40 *payload;
    int32_t second_index;
    int32_t *triplet_base;
    FtRendererBucketNodeType2 *node;
    FtRendererBucketNodeType2 *next_node;
    uint32_t *bucket_heads;
    int32_t bucket_index;

    command = (int32_t *)g_render_current_command_cursor;
    first_index = command[1] * 3;
    second_index = command[2] * 3;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;

    if (triplet_base[first_index + 2] + triplet_base[second_index + 2] > 400) {
        node = (FtRendererBucketNodeType2 *)g_render_bucket_node_allocation_cursor;
        payload = (FtRendererPairedTripletPayload40 *)node->payload;
        payload->command_tag = command[0] & 0xffff;
        payload->first_x = triplet_base[first_index];
        payload->first_y = triplet_base[first_index + 1];
        payload->command_value_20 = 0;
        payload->command_value_24 = 0;
        payload->second_x = triplet_base[second_index];
        payload->second_y = triplet_base[second_index + 1];
        payload->command_value_1c = command[3];

        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index = ((triplet_base[first_index + 2] + triplet_base[second_index + 2] * 2) >> 4) - 92;
            if (bucket_index < 0) bucket_index = 0;
        } else {
            bucket_index = (triplet_base[first_index + 2] + triplet_base[second_index + 2] * 2) >> 4;
        }
        next_node = node + 1;
        next_node->payload = payload + 1;
        if (bucket_index >= 6000) {
            bucket_index = 5999;
        }

        bucket_heads = (uint32_t *)g_gfx_spatial_bucket_head_table_base;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        node->next = (FtRendererBucketNodeType2 *)bucket_heads[bucket_index];
        bucket_heads[bucket_index] = (uint32_t)node;
    }

    g_render_current_command_cursor = (uint32_t)(command + 4);
}


/* Origine : 0x0044B8A0 EmitTriangleRendererBucketPayload48. */
/* Emit a 48-byte triangle payload after four clip tests and orientation/depth
 * rejection. Parameters: none. Returns: nothing. Advance command by 20 bytes.
 * Payload gaps +12/+24/+36 remain untouched, as in the original.
 */
void __cdecl ft_scene_emit_triangle_renderer_bucket_payload48(void)
{
    int32_t *command;
    int32_t *triplet_base;
    int32_t first_index;
    int32_t second_index;
    int32_t third_index;
    int32_t first_x;
    int32_t first_y;
    int32_t second_x;
    int32_t second_y;
    int32_t maximum;
    int32_t minimum;
    int32_t orientation;
    int32_t depth_sum;
    int32_t bucket_index;
    FtRendererBucketNodeType2 *node;
    FtRendererBucketNodeType2 *next_node;
    FtRendererTrianglePayload48 *payload;
    uint32_t *bucket_heads;

    command = (int32_t *)g_render_current_command_cursor;
    first_index = command[1] * 3;
    third_index = command[3] * 3;
    second_index = command[2] * 3;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;
    second_x = triplet_base[second_index];
    first_x = triplet_base[first_index];
    maximum = second_x;
    if (maximum <= first_x) maximum = first_x;
    if (maximum <= triplet_base[third_index]) maximum = triplet_base[third_index];
    if (maximum < g_raster_clip_min_x_fixed) goto clip_rejected;
    minimum = second_x;
    if (minimum >= first_x) minimum = first_x;
    if (minimum >= triplet_base[third_index]) minimum = triplet_base[third_index];
    if (g_raster_clip_max_x_fixed < minimum) goto clip_rejected;

    second_y = triplet_base[second_index + 1];
    first_y = triplet_base[first_index + 1];
    maximum = second_y;
    if (maximum <= first_y) maximum = first_y;
    if (maximum <= triplet_base[third_index + 1]) maximum = triplet_base[third_index + 1];
    if (maximum < g_raster_clip_min_y_fixed) goto clip_rejected;
    minimum = second_y;
    if (minimum >= first_y) minimum = first_y;
    if (minimum >= triplet_base[third_index + 1]) minimum = triplet_base[third_index + 1];
    if (g_raster_clip_max_y_fixed < minimum) goto clip_rejected;

    orientation = (triplet_base[third_index + 1] - second_y) * (first_x - second_x) +
                  (second_y - first_y) * (triplet_base[third_index] - second_x);
    orientation ^= g_render_triangle_orientation_xor_mask;
    depth_sum = triplet_base[third_index + 2] +
                triplet_base[second_index + 2] + triplet_base[first_index + 2];
    if (depth_sum > 600 && orientation > 0) {
        node = (FtRendererBucketNodeType2 *)g_render_bucket_node_allocation_cursor;
        payload = (FtRendererTrianglePayload48 *)node->payload;
        payload->command_tag = command[0] & 0xffff;
        payload->first_x = first_x;
        payload->first_y = first_y;
        payload->second_x = second_x;
        payload->second_y = second_y;
        payload->third_x = triplet_base[third_index];
        payload->third_y = triplet_base[third_index + 1];
        payload->zero_2c = 0;
        payload->command_value = command[4];
        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index = (depth_sum >> 4) - 92;
            if (bucket_index < 0) bucket_index = 0;
        } else {
            bucket_index = depth_sum >> 4;
        }
        next_node = node + 1;
        next_node->payload = payload + 1;
        if (bucket_index >= 6000) bucket_index = 5999;
        bucket_heads = (uint32_t *)g_gfx_spatial_bucket_head_table_base;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        node->next = (FtRendererBucketNodeType2 *)bucket_heads[bucket_index];
        bucket_heads[bucket_index] = (uint32_t)node;
    }
    g_render_current_command_cursor += 20;
    return;
clip_rejected:
    g_render_current_command_cursor += 20;
}

/* Origine : 0x0044BAB0 EmitZeroPaddedTriangleRendererBucketPayload56. */
/* Emit a 56-byte triangle payload after four clip tests and orientation/depth
 * rejection. Parameters: none. Returns: nothing. Advance command by 20 bytes.
 * Payload gaps +12/+28/+44 remain untouched, as in the original.
 */
void __cdecl ft_scene_emit_zero_padded_triangle_renderer_bucket_payload56(void)
{
    int32_t *command;
    int32_t *triplet_base;
    int32_t first_index;
    int32_t second_index;
    int32_t third_index;
    int32_t first_x;
    int32_t first_y;
    int32_t second_x;
    int32_t second_y;
    int32_t maximum;
    int32_t minimum;
    int32_t orientation;
    int32_t depth_sum;
    int32_t bucket_index;
    FtRendererBucketNodeType2 *node;
    FtRendererBucketNodeType2 *next_node;
    FtRendererTrianglePayload56 *payload;
    uint32_t *bucket_heads;

    command = (int32_t *)g_render_current_command_cursor;
    first_index = command[1] * 3;
    second_index = command[2] * 3;
    third_index = command[3] * 3;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;
    first_x = triplet_base[first_index];
    second_x = triplet_base[second_index];
    maximum = second_x;
    if (maximum <= first_x) maximum = first_x;
    if (maximum <= triplet_base[third_index]) maximum = triplet_base[third_index];
    if (maximum < g_raster_clip_min_x_fixed) goto clip_rejected;
    minimum = second_x;
    if (minimum >= first_x) minimum = first_x;
    if (minimum >= triplet_base[third_index]) minimum = triplet_base[third_index];
    if (g_raster_clip_max_x_fixed < minimum) goto clip_rejected;

    first_y = triplet_base[first_index + 1];
    second_y = triplet_base[second_index + 1];
    maximum = second_y;
    if (maximum <= first_y) maximum = first_y;
    if (maximum <= triplet_base[third_index + 1]) maximum = triplet_base[third_index + 1];
    if (maximum < g_raster_clip_min_y_fixed) goto clip_rejected;
    minimum = second_y;
    if (minimum >= first_y) minimum = first_y;
    if (minimum >= triplet_base[third_index + 1]) minimum = triplet_base[third_index + 1];
    if (g_raster_clip_max_y_fixed < minimum) goto clip_rejected;

    orientation = (triplet_base[third_index + 1] - second_y) * (first_x - second_x) +
                  (second_y - first_y) * (triplet_base[third_index] - second_x);
    orientation ^= g_render_triangle_orientation_xor_mask;
    depth_sum = triplet_base[third_index + 2] +
                triplet_base[second_index + 2] + triplet_base[first_index + 2];
    if (depth_sum > 600 && orientation > 0) {
        node = (FtRendererBucketNodeType2 *)g_render_bucket_node_allocation_cursor;
        payload = (FtRendererTrianglePayload56 *)node->payload;
        payload->command_tag = command[0] & 0xffff;
        payload->first_x = first_x;
        payload->first_y = first_y;
        payload->second_x = second_x;
        payload->second_y = second_y;
        payload->third_x = triplet_base[third_index];
        payload->third_y = triplet_base[third_index + 1];
        payload->zero_10 = 0;
        payload->zero_20 = 0;
        payload->zero_30 = 0;
        payload->command_value = command[4];
        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index = (depth_sum >> 4) - 92;
            if (bucket_index < 0) bucket_index = 0;
        } else {
            bucket_index = depth_sum >> 4;
        }
        next_node = node + 1;
        next_node->payload = payload + 1;
        if (bucket_index >= 6000) bucket_index = 5999;
        bucket_heads = (uint32_t *)g_gfx_spatial_bucket_head_table_base;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        node->next = (FtRendererBucketNodeType2 *)bucket_heads[bucket_index];
        bucket_heads[bucket_index] = (uint32_t)node;
    }
    g_render_current_command_cursor += 20;
    return;
clip_rejected:
    g_render_current_command_cursor += 20;
}

/* Origine : 0x0044BCC0 EmitDepthInterpolatedType17TriangleCommandBuckets. */
/* Consume consecutive 44-byte commands tagged17 and emit accepted triangles.
 * Parameters: none; command, triplet, world, resource and buckets are global.
 * Returns: nothing. Remaining count includes the first unconsumed command.
 * Full clipping remains active after a clipped rejection, as in the ASM.
 */
void __cdecl ft_scene_emit_depth_interpolated_type17_triangle_command_buckets(void)
{
    int32_t *vertices;
    int32_t *command;
    int32_t first;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t extent;
    int32_t second_x;
    int32_t second_y;
    int32_t third_x;
    int32_t third_y;
    int32_t second_z;
    int32_t third_z;
    int32_t depth_sum;
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t area;
    int32_t x1, y1, x2, y2, x3, y3;
    short world_kind;
    int32_t *payload;
    int32_t next_node;
    int32_t *node;
    int32_t *heads;
    unsigned char tag;

    vertices = (int32_t *)g_render_current_triplet_table_base;
    command = (int32_t *)g_render_current_command_cursor;
    s_depth17_vertices = (int32_t)vertices;
    do {
        first = command[1];
        y = command[2];
        z = command[3];
        first *= 3;
        s_depth17_second_offset = y * 3;
        z *= 3;
        y = vertices[first + 1];
        x = vertices[first];
        extent = g_raster_clip_max_x_fixed;
        s_depth17_third_offset = z;
        extent -= x;
        z = g_raster_clip_max_y_fixed - y;
        z |= extent;
        z |= y - g_raster_clip_min_y_fixed;
        z |= x - g_raster_clip_min_x_fixed;
        if (z < 0) {
clip_triangle:
            x = vertices[first];
            y = vertices[s_depth17_second_offset];
            extent = y;
            if (extent <= x) extent = x;
            z = s_depth17_third_offset;
            s_depth17_clip_extent = extent;
            z = vertices[z];
            if (extent <= z) extent = z;
            s_depth17_first_offset = first;
            if (extent < g_raster_clip_min_x_fixed) goto rejected;
            if (y >= x) y = x;
            s_depth17_clip_extent = y;
            if (y >= z) y = z;
            else s_depth17_clip_extent = y;
            s_depth17_first_offset = first;
            if (g_raster_clip_max_x_fixed < y) goto rejected;

            y = vertices[s_depth17_second_offset + 1];
            x = vertices[first + 1];
            extent = y;
            if (extent <= x) extent = x;
            z = s_depth17_third_offset;
            s_depth17_clip_extent = extent;
            z = vertices[z + 1];
            if (extent <= z) extent = z;
            s_depth17_first_offset = first;
            if (extent < g_raster_clip_min_y_fixed) goto rejected;
            if (y >= x) y = x;
            s_depth17_clip_extent = y;
            if (y >= z) y = z;
            else s_depth17_clip_extent = y;
            s_depth17_first_offset = first;
            if (g_raster_clip_max_y_fixed >= y) goto accepted;
rejected:
            tag = *((unsigned char *)command + 44);
            command += 11;
            g_render_current_command_cursor = (int32_t)command;
            --s_command_list_remaining;
            if (tag != 17 || s_command_list_remaining <= 0) {
                ++s_command_list_remaining;
                return;
            }
            first = command[1];
            y = command[2];
            z = command[3];
            first *= 3;
            s_depth17_second_offset = y * 3;
            s_depth17_third_offset = z * 3;
            goto clip_triangle;
        }
accepted:
        s_depth17_first_offset = first;
        second_y = vertices[s_depth17_second_offset + 1];
        third_x = vertices[s_depth17_third_offset];
        a = second_y >> 4;
        second_x = vertices[s_depth17_second_offset];
        b = second_x >> 4;
        third_y = vertices[s_depth17_third_offset + 1];
        c = vertices[first + 1] >> 4;
        area = a - c;
        c = (third_x >> 4) - b;
        area *= c;
        c = (third_y >> 4) - a;
        a = (vertices[first] >> 4) - b;
        area += c * a;
        z = s_depth17_third_offset;
        area ^= g_render_triangle_orientation_xor_mask;
        x = s_depth17_second_offset;
        s_depth17_orientation = area;
        second_z = vertices[x + 2];
        third_z = vertices[z + 2];
        depth_sum = second_z + third_z;
        depth_sum += vertices[first + 2];
        if (depth_sum > 600 && area > 0) {
            s_depth17_bucket = depth_sum >> 4;
            payload = *(int32_t **)g_render_bucket_node_allocation_cursor;
            /* Detail slot: compare the screen area of the triangle with the
             * area of its texture coordinates (both in 1/256 units). */
            if (g_scene_texture_detail_enabled == 1) {
                x1 = vertices[first] >> 8;
                y1 = vertices[first + 1] >> 8;
                x2 = second_x >> 8;
                y2 = second_y >> 8;
                x3 = third_x >> 8;
                y3 = third_y >> 8;
                area = (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1) + (y1 + y3) * (x1 - x3);
                s_depth17_screen_area = abs((area * 3) >> 1);

                x1 = command[4] >> 8;
                y1 = command[5] >> 8;
                x2 = command[6] >> 8;
                y2 = command[7] >> 8;
                x3 = command[8] >> 8;
                y3 = command[9] >> 8;
                area = abs((y3 + y1) * (x1 - x3) + (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1));
                s_depth17_detail_slot = area;
                if (s_depth17_screen_area > area) {
                    s_depth17_detail_slot = -5;
                } else {
                    s_depth17_detail_slot = (s_depth17_screen_area * 4 <= area) - 4;
                }
            } else {
                s_depth17_detail_slot = -5;
            }
            world_kind = *(short *)(g_render_current_world_record + 30);
            z = world_kind;
            s_depth17_world_kind = z;
            if (s_depth17_bucket <= 720 &&
                (z < 100 || z == 200 ||
                 (z >= 300 && z <= 302))) {
                if (s_depth17_bucket <= 480) {
                    payload[4] = vertices[first + 2];
                    payload[7] = second_z;
                    payload[10] = third_z;
                } else {
                    s_depth17_average_depth = depth_sum / 3;
                    x = 720 - s_depth17_bucket;
                    y = vertices[first + 2] - s_depth17_average_depth;
                    s_depth17_depth_factor = (float)x * 0.004166666883975267f;
                    payload[4] = (int32_t)((float)y * s_depth17_depth_factor) + s_depth17_average_depth;
                    payload[7] = (int32_t)((float)(second_z - s_depth17_average_depth) * s_depth17_depth_factor) + s_depth17_average_depth;
                    s_depth17_third_depth = third_z;
                    payload[10] = (int32_t)((float)(third_z - s_depth17_average_depth) * s_depth17_depth_factor) + s_depth17_average_depth;
                }
                x = vertices[first];
                y = vertices[first + 1];
                s_depth17_payload = (int32_t)payload;
                payload[0] = 20;
                payload[2] = x;
                payload[3] = y;
                payload[5] = second_x;
                payload[6] = second_y;
                payload[8] = third_x;
                payload[9] = third_y;
                payload[11] = command[4];
                payload[12] = command[5];
                payload[13] = command[6];
                payload[14] = command[7];
                payload[15] = command[8];
                payload[16] = command[9];
                x = ((int32_t *)g_render_current_resource_data)[s_depth17_detail_slot] + command[10];
                next_node = g_render_bucket_node_allocation_cursor + 8;
                payload += 17;
                payload[-16] = x;
            } else {
                x = vertices[first];
                y = vertices[first + 1];
                s_depth17_payload = (int32_t)payload;
                payload[0] = 17;
                payload[1] = x;
                payload[2] = y;
                payload[3] = second_x;
                payload[4] = second_y;
                payload[5] = third_x;
                payload[6] = third_y;
                payload[7] = (int32_t)(command + 4);
                x = ((int32_t *)g_render_current_resource_data)[s_depth17_detail_slot];
                payload += 9;
                x += command[10];
                payload[-1] = x;
                next_node = g_render_bucket_node_allocation_cursor + 8;
            }
            *(int32_t *)next_node = (int32_t)payload;
            if (world_kind >= 100) {
                if (world_kind == 210) s_depth17_bucket -= 84;
                else s_depth17_bucket -= 92;
                if (s_depth17_bucket < 0) s_depth17_bucket = 0;
            }
            if (s_depth17_bucket >= 6000) s_depth17_bucket = 5999;
            heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
            x = s_depth17_bucket;
            node = (int32_t *)g_render_bucket_node_allocation_cursor;
            g_render_bucket_node_allocation_cursor = next_node;
            node[1] = heads[x];
            heads[x] = (int32_t)node;
        }
        tag = *((unsigned char *)command + 44);
        command += 11;
        g_render_current_command_cursor = (int32_t)command;
        --s_command_list_remaining;
    } while (tag == 17 && s_command_list_remaining > 0);
    ++s_command_list_remaining;
}

/* Origine : 0x0044C320 DispatchWorldRendererCommandLists. */
/*
 * Publishes each world renderer command list, dispatches every opcode callback,
 * and stores the number of emitted eight-byte bucket records.
 *
 * Parameters: none.
 * Returns: zero.
 */
int ft_scene_dispatch_world_renderer_command_lists(void)
{
    FtRendererCommandListHeader *header;
    int record_offset;
    int entry_offset;
    int list_index;

    ft_scene_select_world_renderer_rasterizer_callbacks();
    g_render_bucket_node_allocation_cursor = g_world_eight_byte_record_pool;
    *(uint32_t *)g_render_bucket_node_allocation_cursor = g_render_command_write_cursor;
    list_index = 0;
    if (((FtWorldRendererDispatchState *)g_world_renderer_state)->command_list_count > 0)
    {
        entry_offset = 0;
        record_offset = 0;
        do
        {
            g_render_current_world_record = *(uint32_t *)(g_world_dword_pool1500 + record_offset);
            header = *(FtRendererCommandListHeader **)(g_world_dword_pool3000 + entry_offset);
            g_render_current_resource_data = ((uint32_t *)g_world_dword_pool1000)
                [((FtRendererWorldRecordHeader *)g_render_current_world_record)->resource_index];
            g_render_current_command_cursor = (uint32_t)((int32_t *)header + header->vertex_count * 3 + 2);
            g_render_current_triplet_table_base = ((FtRendererCommandListEntry *)(g_world_dword_pool3000 + entry_offset))->triplet_table;
            for (s_command_list_remaining = header->command_count;
                 s_command_list_remaining > 0;
                 --s_command_list_remaining)
            {
                g_render_opcode_dispatch_table[*(signed char *)g_render_current_command_cursor]();
            }
            entry_offset += 8;
            record_offset += 4;
            ++list_index;
        }
        while (list_index < ((FtWorldRendererDispatchState *)g_world_renderer_state)->command_list_count);
    }
    ((FtWorldRendererDispatchState *)g_world_renderer_state)->emitted_bucket_count =
        ((int32_t)g_render_bucket_node_allocation_cursor - (int32_t)g_world_eight_byte_record_pool) / 8;
    *(uint32_t *)g_render_bucket_node_allocation_cursor = 0;
    return 0;
}


/* Origine : 0x0044C410 EmitTriangleCommandBucketPayloads. */
/* Consume consecutive 44-byte commands tagged17 and emit accepted triangles.
 * Parameters: none; command, triplets, world, resource and buckets are global.
 * Returns: nothing. Remaining count includes the first unconsumed command.
 * After a clipped rejection, subsequent commands reenter full clipping.
 */
void __cdecl ft_scene_emit_triangle_command_bucket_payloads(void)
{
    int32_t *command;
    int32_t *payload;
    int32_t orientation;
    int32_t a;
    int32_t first;
    int32_t extent;
    int32_t *vertices;
    int32_t third_x;
    int32_t c;
    int32_t x;
    FtBucketNode *next_node;
    int32_t second_y;
    short kind;
    unsigned char tag;
    int32_t second_x;
    int32_t third_y;
    int32_t z;
    FtBucketNode *node;
    int32_t y;
    int32_t depth;
    FtBucketNode **heads;
    int32_t b;

    vertices = (int32_t *)g_render_current_triplet_table_base;
    command = (int32_t *)g_render_current_command_cursor;
    s_plain17_vertices = (int32_t)vertices;
    do
    {
        first = command[1];
        first *= 3;
        y = command[2];
        extent = g_raster_clip_max_x_fixed;
        s_plain17_second_offset = 3 * y;
        y = vertices[first + 1];
        x = vertices[first];
        z = 3 * command[3];
        extent -= x;
        s_plain17_third_offset = z;
        z = g_raster_clip_max_y_fixed - y;
        z |= extent;
        z |= y - g_raster_clip_min_y_fixed;
        z |= x - g_raster_clip_min_x_fixed;
        if (z < 0)
        {
            /* After a rejection, check the next triangle against all four edges. */
            for (;;)
            {
                z = s_plain17_third_offset;
                y = vertices[s_plain17_second_offset];
                extent = y;
                x = vertices[first];
                if (extent <= x) extent = x;
                s_plain17_clip_extent = extent;
                z = vertices[z];
                if (extent <= z) extent = z;
                s_plain17_first_offset = first;
                if (extent >= g_raster_clip_min_x_fixed)
                {
                    if (x <= y) y = x;
                    s_plain17_clip_extent = y;
                    if (z <= y) y = z;
                    else s_plain17_clip_extent = y;
                    s_plain17_first_offset = first;
                    if (g_raster_clip_max_x_fixed >= y)
                    {
                        z = s_plain17_third_offset;
                        y = vertices[s_plain17_second_offset + 1];
                        extent = y;
                        x = vertices[first + 1];
                        if (extent <= x) extent = x;
                        s_plain17_clip_extent = extent;
                        z = vertices[z + 1];
                        if (z >= extent) extent = z;
                        s_plain17_first_offset = first;
                        if (g_raster_clip_min_y_fixed <= extent)
                        {
                            if (y >= x) y = x;
                            s_plain17_clip_extent = y;
                            if (z <= y) y = z;
                            else s_plain17_clip_extent = y;
                            s_plain17_first_offset = first;
                            if (y <= g_raster_clip_max_y_fixed)
                                break;
                        }
                    }
                }

                tag = *((unsigned char *)command + 44);
                --s_command_list_remaining;
                command += 11;
                g_render_current_command_cursor = (int32_t)command;
                if (tag != 17 || s_command_list_remaining <= 0)
                {
                    ++s_command_list_remaining;
                    return;
                }
                y = command[2];
                first = command[1];
                first *= 3;
                s_plain17_second_offset = 3 * y;
                s_plain17_third_offset = command[3] * 3;
            }
        }
        x = s_plain17_second_offset;
        z = s_plain17_third_offset;
        s_plain17_first_offset = first;
        second_y = vertices[x + 1];
        third_x = vertices[z];
        a = second_y >> 4;
        second_x = vertices[x];
        third_y = vertices[s_plain17_third_offset + 1];
        b = second_x >> 4;
        c = vertices[first + 1] >> 4;
        orientation = (a - c) * ((third_x >> 4) - b) +
                      ((third_y >> 4) - a) * ((vertices[first] >> 4) - b);
        orientation ^= g_render_triangle_orientation_xor_mask;
        s_plain17_clip_extent = orientation;
        depth = vertices[x + 2] + vertices[z + 2] + vertices[first + 2];
        if (depth > 600 && orientation > 0)
        {
            node = (FtBucketNode *)g_render_bucket_node_allocation_cursor;
            depth >>= 4;
            payload = node->payload;
            y = vertices[first + 1];
            x = vertices[first];
            s_plain17_payload = (int32_t)payload;
            payload[0] = 17;
            payload[1] = x;
            payload[2] = y;
            payload[3] = second_x;
            payload[4] = second_y;
            payload[5] = third_x;
            payload[6] = third_y;
            payload[7] = (int32_t)(command + 4);
            x = ((int32_t *)g_render_current_resource_data)[-5];
            y = command[10];
            next_node = (FtBucketNode *)g_render_bucket_node_allocation_cursor + 1;
            payload += 9;
            x += y;
            next_node->payload = payload;
            payload[-1] = x;
            kind = *(short *)(g_render_current_world_record + 30);
            if (kind >= 100)
            {
                if (kind == 210) depth -= 84;
                else depth -= 92;
                s_plain17_bucket = depth;
                if (depth < 0) depth = 0;
            }
            s_plain17_bucket = depth;
            if (depth >= 6000) depth = 5999;
            s_plain17_bucket = depth;
            node = (FtBucketNode *)g_render_bucket_node_allocation_cursor;
            heads = (FtBucketNode **)g_gfx_spatial_bucket_head_table_base;
            g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
            node->next = heads[depth];
            heads[depth] = node;
        }
        tag = *((unsigned char *)command + 44);
        command += 11;
        --s_command_list_remaining;
        g_render_current_command_cursor = (int32_t)command;
    } while (tag == 17 && s_command_list_remaining > 0);
    ++s_command_list_remaining;
}

/* Origine : 0x0044C740 EmitType17TriangleCommandBuckets. */
/* Consume consecutive 44-byte commands tagged 17 and emit accepted triangles.
 * Parameters: none; command, triplet, resource and bucket state are global.
 * Returns: nothing. Remaining count includes the first unconsumed command.
 */
void ft_scene_emit_type17_triangle_command_buckets(void)
{
    int32_t *command;
    int32_t *vertices;
    int32_t *payload;
    int32_t z;
    int32_t extent;
    int32_t first;
    int32_t slot;
    int32_t x;
    int32_t depth;
    int32_t a;
    int32_t c;
    int32_t area;
    int32_t y;
    int32_t second_x, second_y, third_x, third_y;
    int32_t x1, y1, x2, y2, x3, y3;
    int32_t *node;
    int32_t next_node;
    short kind;
    unsigned char tag;
    int32_t *heads;

    vertices = (int32_t *)g_render_current_triplet_table_base;
    command = (int32_t *)g_render_current_command_cursor;
    s_detail17_vertices = (int32_t)vertices;
    do {
        y = command[2];
        first = command[1];
        z = command[3];
        first *= 3;
        s_detail17_second_offset = y * 3;
        s_detail17_third_offset = z * 3;
        x = vertices[first];
        y = vertices[first+1];
        z = g_raster_clip_max_y_fixed - y;
        extent = g_raster_clip_max_x_fixed - x;
        z |= extent;
        y -= g_raster_clip_min_y_fixed;
        z |= y;
        x -= g_raster_clip_min_x_fixed;
        z |= x;
        if (z < 0) {
clip_triangle:
            x = vertices[first];
            extent = x;
            y = vertices[s_detail17_second_offset];
            if (extent <= y) extent = y;
            z = s_detail17_third_offset;
            s_detail17_clip_extent = extent;
            z = vertices[z];
            if (extent <= z) extent = z;
            s_detail17_first_offset = first;
            if (extent < g_raster_clip_min_x_fixed) goto rejected;
            if (x >= y) x = y;
            s_detail17_clip_extent = x;
            if (x >= z) x = z;
            else s_detail17_clip_extent = x;
            extent = x;
            s_detail17_first_offset = first;
            if (g_raster_clip_max_x_fixed < extent) goto rejected;
            x = vertices[s_detail17_second_offset+1];
            y = vertices[first+1];
            extent = x;
            if (extent <= y) extent = y;
            z = s_detail17_third_offset;
            s_detail17_clip_extent = extent;
            z = vertices[z+1];
            if (extent <= z) extent = z;
            s_detail17_first_offset = first;
            if (extent < g_raster_clip_min_y_fixed) goto rejected;
            if (x >= y) x = y;
            s_detail17_clip_extent = x;
            if (x >= z) x = z;
            else s_detail17_clip_extent = x;
            extent = x;
            s_detail17_first_offset = first;
            if (g_raster_clip_max_y_fixed >= extent) goto accepted;
rejected:
            tag = *((unsigned char *)command + 44);
            command += 11;
            --s_command_list_remaining;
            g_render_current_command_cursor = (int32_t)command;
            if (tag != 17 || s_command_list_remaining <= 0) {
                ++s_command_list_remaining;
                return;
            }
            first = command[1];
            y = command[2];
            z = command[3];
            first *= 3;
            s_detail17_second_offset = y * 3;
            s_detail17_third_offset = z * 3;
            goto clip_triangle;
        }
accepted:
        s_detail17_first_offset = first;
        second_x = vertices[s_detail17_second_offset];
        second_y = vertices[s_detail17_second_offset + 1];
        third_x = vertices[s_detail17_third_offset];
        third_y = vertices[s_detail17_third_offset + 1];
        a = second_y >> 4;
        c = second_x >> 4;
        area = (a - (vertices[first + 1] >> 4)) * ((third_x >> 4) - c) +
               ((third_y >> 4) - a) * ((vertices[first] >> 4) - c);
        s_detail17_clip_extent = area ^ g_render_triangle_orientation_xor_mask;
        depth = vertices[s_detail17_third_offset + 2] +
                vertices[first + 2] +
                vertices[s_detail17_second_offset + 2];
        if (depth > 600 && s_detail17_clip_extent > 0) {
            depth >>= 4;
            payload = *(int32_t **)g_render_bucket_node_allocation_cursor;
            payload[0] = 17;
            payload[1] = vertices[first];
            payload[2] = vertices[first + 1];
            payload[3] = second_x;
            payload[4] = second_y;
            payload[5] = third_x;
            payload[6] = third_y;
            payload[7] = (int32_t)(command + 4);

            /* Detail slot: screen area against texture-coordinate area. */
            x1 = vertices[first] >> 8;
            y1 = vertices[first + 1] >> 8;
            x2 = second_x >> 8;
            y2 = second_y >> 8;
            x3 = third_x >> 8;
            y3 = third_y >> 8;
            area = (y2 + y3) * (x3 - x2) + (y3 + y1) * (x1 - x3) + (y2 + y1) * (x2 - x1);
            s_detail17_screen_area = abs((area * 3) >> 1);
            x1 = command[4] >> 8;
            y1 = command[5] >> 8;
            x2 = command[6] >> 8;
            y2 = command[7] >> 8;
            x3 = command[8] >> 8;
            y3 = command[9] >> 8;
            area = abs((y1 + y3) * (x1 - x3) + (y2 + y3) * (x3 - x2) + (y1 + y2) * (x2 - x1));
            s_detail17_detail_slot = area;
            if (s_detail17_screen_area > area) {
                slot = -5;
            } else {
                slot = (s_detail17_screen_area * 4 <= area) - 4;
            }
            s_detail17_payload = (int32_t)payload;
            s_detail17_detail_slot = slot;
            payload += 9;
            area = ((int32_t *)g_render_current_resource_data)[slot] + command[10];
            payload[-1] = area;
            next_node = g_render_bucket_node_allocation_cursor+8;
            kind = *(short *)(g_render_current_world_record+30);
            *(int32_t *)next_node = (int32_t)payload;
            if (kind >= 100) {
                if (kind == 210) depth -= 84;
                else depth -= 92;
                s_detail17_bucket = depth;
                if (depth < 0) depth = 0;
            }
            s_detail17_bucket = depth;
            if (depth >= 6000) depth = 5999;
            heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
            node = (int32_t *)g_render_bucket_node_allocation_cursor;
            s_detail17_bucket = depth;
            g_render_bucket_node_allocation_cursor = next_node;
            node[1] = heads[depth];
            heads[depth] = (int32_t)node;
        }
        tag = *((unsigned char *)command + 44);
        --s_command_list_remaining;
        command += 11;
        g_render_current_command_cursor = (int32_t)command;
    } while (tag == 17 && 0 < s_command_list_remaining);
    ++s_command_list_remaining;
}

/* Origine : 0x0044CBD0 ProcessRenderDataByOffset5C5384. */
void ft_scene_emit_transparent_overlay_triangle(void)
{
    ft_scene_emit_overlay_triangle(g_world_transparent_overlay_table, 0);
}

/* Origine : 0x0044CBF0 ProcessRenderDataByOffset5C43C0. */
void ft_scene_emit_race_overlay_triangle(void)
{
    ft_scene_emit_overlay_triangle(g_race_world_render_data, 0);
}

/* Origine : 0x0044CC10 ProcessRenderDataByOffset5C5384WithOffset50. */
void ft_scene_emit_transparent_overlay_triangle_nearer(void)
{
    ft_scene_emit_overlay_triangle(g_world_transparent_overlay_table, 80);
}

/* Origine : 0x0044CC30 ProcessRenderDataByOffset5C43C0WithOffset50. */
void ft_scene_emit_race_overlay_triangle_nearer(void)
{
    ft_scene_emit_overlay_triangle(g_race_world_render_data, 80);
}

/* Origine : 0x0044CC50 ProcessRenderDataByOffset44CC50. */
/* render_data is copied into the payload; bucket_offset adjusts its list.
 * Clipped/rejected commands still advance the captured cursor by 44 bytes.
 */
void __cdecl ft_scene_emit_overlay_triangle(
    uint32_t render_data, int32_t bucket_offset)
{
    int32_t *vertices;
    int32_t *command;
    int32_t bucket;
    int32_t third;
    int32_t first;
    int32_t first_z;
    int32_t third_y;
    int32_t third_x;
    int32_t first_x;
    int average;
    int32_t first_y;
    int extent;
    int32_t third_z;
    int32_t second_x;
    int second;
    int second_y;
    int orientation;
    int depth;
    int32_t *payload;
    int32_t kind;
    double factor;
    int *heads;
    int *next_node;
    int32_t *node;

    command = (int32_t *)g_render_current_command_cursor;
    first = command[1] * 3;
    second = 3 * command[2];
    third = command[3] * 3;
    vertices = (int32_t *)g_render_current_triplet_table_base;
    first_x = vertices[first];
    extent = vertices[second];
    if (extent <= first_x) extent = first_x;
    third_x = vertices[third];
    if (extent <= third_x) extent = third_x;
    if (extent < g_raster_clip_min_x_fixed) goto clipped;
    extent = vertices[second];
    if (extent >= first_x) extent = first_x;
    extent = third_x > extent ? extent : third_x;
    if (g_raster_clip_max_x_fixed < extent) goto clipped;

    first_y = vertices[first + 1];
    extent = vertices[second + 1];
    if (extent <= first_y) extent = first_y;
    third_y = vertices[third + 1];
    if (extent <= third_y) extent = third_y;
    if (extent < g_raster_clip_min_y_fixed) goto clipped;
    extent = vertices[second + 1];
    if (extent >= first_y) extent = first_y;
    extent = extent < third_y ? extent : third_y;
    if (g_raster_clip_max_y_fixed < extent) goto clipped;

    second_y = vertices[second + 1] >> 4;
    second_x = vertices[second] >> 4;
    orientation = ((third_y >> 4) - second_y) *
        ((first_x >> 4) - second_x);
    orientation += (second_y - (first_y >> 4)) *
        ((third_x >> 4) - second_x);
    orientation ^= g_render_triangle_orientation_xor_mask;
    third_z = vertices[third + 2];
    first_z = vertices[first + 2];
    depth = (vertices[second + 2] + third_z) + first_z;
    if (depth <= 600 || orientation <= 0) goto done;

    payload = (int32_t *)*(int32_t *)g_render_bucket_node_allocation_cursor;
    bucket = depth >> 4;
    kind = *(short *)(g_render_current_world_record + 30);
    if (bucket <= 720 &&
        (kind < 100 || kind == 200 || (kind >= 300 && kind <= 302)) &&
        *(int32_t *)(g_world_renderer_state + 88) != 0 &&
        ((uint32_t)command[0] & 0xffff0000UL) != 0x004d0000UL) {
        if (bucket <= 480) {
            payload[4] = first_z;
            payload[7] = vertices[second + 2];
            payload[10] = third_z;
        } else {
            /* Interpolate the three depths toward their average. */
            average = depth / 3;
            factor = (float)(720 - bucket) * 0.004166666883975267f;
            payload[4] = (int32_t)(factor * (first_z - average)) + average;
            payload[7] = (int32_t)(factor * (vertices[second + 2] - average)) + average;
            payload[10] = (int32_t)(factor * (third_z - average)) + average;
        }
        payload[0] = 21;
        payload[2] = first_x;
        payload[3] = first_y;
        payload[5] = vertices[second];
        payload[6] = vertices[second + 1];
        payload[8] = third_x;
        payload[9] = third_y;
        payload[11] = command[4];
        payload[12] = command[5];
        payload[13] = command[6];
        payload[14] = command[7];
        payload[15] = command[8];
        payload[16] = command[9];
        payload[17] = (int32_t)render_data;
        next_node = (int32_t *)(g_render_bucket_node_allocation_cursor + 8);
        payload[1] = ((int32_t *)g_render_current_resource_data)[-5] + command[10];
        payload += 18;
    } else {
        payload[0] = 18;
        payload[1] = first_x;
        payload[2] = first_y;
        payload[3] = vertices[second];
        payload[4] = vertices[second + 1];
        payload[5] = third_x;
        payload[6] = third_y;
        payload[7] = (int32_t)(command + 4);
        payload[9] = (int32_t)render_data;
        payload[8] = ((int32_t *)g_render_current_resource_data)[-5] + command[10];
        next_node = (int32_t *)(g_render_bucket_node_allocation_cursor + 8);
        payload += 10;
    }
    *next_node = (int32_t)payload;
    bucket -= bucket_offset;
    if (*(short *)(g_render_current_world_record + 30) >= 100)
        bucket -= 92;
    heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
    if (bucket < 0) bucket = 0;
    if (bucket >= 6000) bucket = 5999;
    node = (int32_t *)g_render_bucket_node_allocation_cursor;
    g_render_bucket_node_allocation_cursor = (int32_t)next_node;
    node[1] = heads[bucket];
    heads[bucket] = (int32_t)node;
done:
    g_render_current_command_cursor = (int32_t)(command + 11);
    return;
clipped:
    g_render_current_command_cursor = (int32_t)(command + 11);
}


/* Origine : 0x0044D030 EmitTriangleRendererBucketPayload36. */
/* No parameters or return value. Consume one command even when clipped.
 * Orientation uses the unshifted coordinates, unlike the adjacent family.
 */
void __cdecl ft_scene_emit_triangle_renderer_bucket_payload36(void)
{
    int32_t second;
    int first_x;
    int first;
    int32_t depth;
    int *vertices;
    int orientation;
    int third;
    int32_t extent;
    int bucket;
    int32_t *heads;
    int32_t *next_node;
    FtRendererTrianglePayload36 *payload;
    int32_t *node;
    int32_t first_y;
    int scratch;

    first = ((int32_t *)g_render_current_command_cursor)[1] * 3;
    vertices = (int *)g_render_current_triplet_table_base;
    second = ((int32_t *)g_render_current_command_cursor)[2] * 3;
    first_x = vertices[first];
    third = ((int32_t *)g_render_current_command_cursor)[3] * 3;
    extent = vertices[second];
    if (first_x >= extent) extent = first_x;
    scratch = vertices[third];
    if (scratch >= extent) extent = scratch;
    if (g_raster_clip_min_x_fixed > extent) goto clipped;
    extent = vertices[second];
    if (extent >= first_x) extent = first_x;
    scratch = vertices[third];
    if (scratch > extent) scratch = extent;
    if (scratch > g_raster_clip_max_x_fixed) goto clipped;

    first_y = vertices[first + 1];
    extent = vertices[second + 1];
    if (extent <= first_y) extent = first_y;
    scratch = vertices[third + 1];
    if (scratch >= extent) extent = scratch;
    if (extent < g_raster_clip_min_y_fixed) goto clipped;
    extent = vertices[second + 1];
    if (extent >= first_y) extent = first_y;
    scratch = vertices[third + 1];
    if (scratch > extent) scratch = extent;
    if (scratch > g_raster_clip_max_y_fixed) goto clipped;

    orientation = (vertices[second + 1] - first_y) *
        (vertices[third] - vertices[second]);
    scratch = first_x - vertices[second];
    orientation += (vertices[third + 1] - vertices[second + 1]) * scratch;
    orientation ^= g_render_triangle_orientation_xor_mask;
    depth = (vertices[third + 2] + vertices[second + 2]) + vertices[first + 2];
    if (depth <= 600 || orientation <= 0) goto done;

    payload = (FtRendererTrianglePayload36 *)*(int32_t *)g_render_bucket_node_allocation_cursor;
    payload->kind = 19;
    payload->first_x = first_x;
    payload->first_y = first_y;
    payload->second_x = vertices[second];
    payload->second_y = vertices[second + 1];
    payload->third_x = vertices[third];
    payload->third_y = vertices[third + 1];
    payload->command_value = ((int32_t *)g_render_current_command_cursor)[4];
    payload->render_data = (unsigned char *)g_race_world_render_data;
    if (*(short *)(g_render_current_world_record + 30) >= 100) {
        bucket = (depth >> 4) - 76;
        if (bucket < 0) bucket = 0;
    } else {
        bucket = depth >> 4;
    }
    node = (int32_t *)g_render_bucket_node_allocation_cursor;
    node[2] = (int32_t)(payload + 1);
    next_node = node + 2;
    if (bucket >= 6000) bucket = 5999;
    heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
    g_render_bucket_node_allocation_cursor = (int32_t)next_node;
    node[1] = heads[bucket];
    heads[bucket] = (int32_t)node;
done:
    g_render_current_command_cursor += 20;
    return;
clipped:
    g_render_current_command_cursor += 20;
}

/* Origine : 0x0044D220 EmitOpcode7RendererBucketPayload68. */
/* Emit a 68-byte opcode-7 payload and link it by depth when depth exceeds 200.
 * Parameters: none. Returns: nothing. Consume one 36-byte command.
 */
void __cdecl ft_scene_emit_opcode7_renderer_bucket_payload68(void)
{
    FtRendererOpcode7Command *command;
    int32_t triplet_offset;
    int32_t *triplet_base;
    FtRendererBucketNodeOpcode7 *node;
    FtRendererOpcode7Payload *payload;
    FtRendererBucketNodeOpcode7 *next_node;
    double perspective_factor;
    double depth;
    int32_t bucket_index;

    command = (FtRendererOpcode7Command *)g_render_current_command_cursor;
    triplet_offset = command->triplet_index_04 * 3;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;

    if (triplet_base[triplet_offset + 2] > 200) {
        uint32_t *bucket_heads;
        node = (FtRendererBucketNodeOpcode7 *)g_render_bucket_node_allocation_cursor;
        payload = (FtRendererOpcode7Payload *)node->payload;

        payload->kind_00 = 7;
        payload->first_pair_04 =
            &payload->half_delta_x_14;
        payload->second_pair_08 =
            &payload->perspective_a_34;
        payload->triplet_x_0c = triplet_base[triplet_offset];
        payload->triplet_y_10 = triplet_base[triplet_offset + 1];
        payload->half_delta_x_14 =
            (command->first_x_08 + command->second_x_10) / 2 -
            command->first_x_08;
        payload->half_delta_y_18 =
            (command->first_y_0c + command->second_y_14) / 2 -
            command->first_y_0c;
        payload->first_x_1c = command->first_x_08;
        payload->first_y_20 = command->first_y_0c;
        payload->second_x_24 = command->second_x_10;
        payload->second_y_28 = command->second_y_14;

        payload->render_data_30 = (unsigned char *)g_race_world_render_data;
        depth = triplet_base[triplet_offset + 2];
        perspective_factor = 4.0f / (float)depth;
        payload->perspective_a_34 =
            (int32_t)(perspective_factor * command->perspective_a_1c);
        payload->zero_38 = 0;
        payload->zero_3c = 0;
        payload->perspective_b_40 =
            (int32_t)(perspective_factor * command->perspective_b_20);

        bucket_index =
            ((int32_t)(depth * 2.8)) >> 4;
        payload->resource_offset_2c =
            *(int32_t *)(g_render_current_resource_data - 20) +
            command->resource_offset_18;
        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index -= 92;
            if (bucket_index < 0)
                bucket_index = 0;
        }
        next_node = node + 1;
        next_node->payload = (payload + 1);
        if (bucket_index >= 6000)
            bucket_index = 5999;

        bucket_heads = (uint32_t *)g_gfx_spatial_bucket_head_table_base;
        node->next = (FtRendererBucketNodeOpcode7 *)bucket_heads[bucket_index];
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        bucket_heads[bucket_index] = (uint32_t)node;
    }

    ++command;
    g_render_current_command_cursor = (uint32_t)command;
}

/* Origine : 0x0044D360 EmitRendererOpcode8Primitive. */
/*
 * Emits one opcode 8 renderer primitive into the depth bucket list when the
 * selected triplet depth is greater than 200.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void __cdecl ft_scene_emit_renderer_opcode8_primitive(void)
{
    FtRendererOpcode8Command *command;
    int32_t triplet_offset;
    int32_t *triplet_base;
    int32_t world_value;
    FtRendererBucketNodeOpcode8 *node;
    FtRendererOpcode8Payload *payload;
    int32_t bucket_index;
    int32_t *first_pair;

    command = (FtRendererOpcode8Command *)g_render_current_command_cursor;
    triplet_offset = command->triplet_index_04 * 3;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;

    if (triplet_base[triplet_offset + 2] > 200) {
        int32_t numerator;
        int32_t x_delta;
        int32_t y_delta;
        int32_t *bucket_heads;
        FtRendererBucketNodeOpcode8 *next_node;

        node = (FtRendererBucketNodeOpcode8 *)
            g_render_bucket_node_allocation_cursor;
        payload = (FtRendererOpcode8Payload *)node->payload;

        payload->kind_00 = 7;
        first_pair = &payload->half_delta_x_14;
        payload->first_pair_04 = first_pair;
        payload->second_pair_08 = &payload->converted_a_34;
        payload->triplet_x_0c = triplet_base[triplet_offset] & 0xffffff00UL;
        payload->triplet_y_10 = triplet_base[triplet_offset + 1] & 0xffffff00UL;

        x_delta = command->first_x_08 + command->second_x_10;
        *first_pair = x_delta / 2 - command->first_x_08;
        y_delta = command->first_y_0c + command->second_y_14;
        payload->half_delta_y_18 = y_delta / 2 - command->first_y_0c;
        payload->first_x_1c = command->first_x_08;
        payload->first_y_20 = command->first_y_0c;
        payload->second_x_24 = command->second_x_10;
        payload->second_y_28 = command->second_y_14;
        payload->render_data_30 = (unsigned char *)g_world_color_blend_table;

        world_value = *(int32_t *)(g_world_renderer_state + 132);
        numerator = (int32_t)((0.003952569328248501f * (float)world_value) *
                           (double)command->scale_a_1c);
        payload->zero_38 = 0;
        payload->zero_3c = 0;
        payload->converted_a_34 = numerator;
        payload->converted_b_40 = (int32_t)(((double)world_value * 0.004820206304829848) *
                                         (double)command->scale_b_20);

        bucket_index = ((int32_t)((double)triplet_base[triplet_offset + 2] *
                              2.8)) >> 4;
        payload->resource_offset_2c =
            *(int32_t *)(g_render_current_resource_data - 20) +
            command->resource_offset_18;
        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index -= 92;
            if (bucket_index < 0) {
                bucket_index = 0;
            }
        }

        next_node = node + 1;
        next_node->payload = (payload + 1);
        if (bucket_index >= 6000) {
            bucket_index = 5999;
        }

        bucket_heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
        node->next = (FtRendererBucketNodeOpcode8 *)bucket_heads[bucket_index];
        bucket_heads[bucket_index] = (int32_t)node;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
    }

    ++command;
    g_render_current_command_cursor = (uint32_t)command;
}


/* Origine : 0x0044D4D0 EmitPairedTripletRendererBucketPayload36. */
/* Emit a paired-triplet payload if the sum of depths exceeds 400.
 * Parameters: none. Returns: nothing. Always advance the command by 16 bytes.
 */
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload36(void)
{
    int32_t *command;
    int32_t second_index;
    int32_t first_index;
    FtRendererPairedTripletPayload36 *payload;
    int32_t *triplet_base;
    FtRendererBucketNodeType2 *node;
    FtRendererBucketNodeType2 *next_node;
    uint32_t *bucket_heads;
    int32_t bucket_index;

    command = (int32_t *)g_render_current_command_cursor;
    first_index = command[1] * 3;
    second_index = command[2] * 3;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;

    if (triplet_base[first_index + 2] + triplet_base[second_index + 2] > 400) {
        node = (FtRendererBucketNodeType2 *)g_render_bucket_node_allocation_cursor;
        payload = (FtRendererPairedTripletPayload36 *)node->payload;
        payload->command_tag = command[0] & 0xffff;
        payload->first_x = triplet_base[first_index];
        payload->first_y = triplet_base[first_index + 1];
        payload->zero_20 = 0;
        payload->second_x = triplet_base[second_index];
        payload->second_y = triplet_base[second_index + 1];
        payload->command_value = command[3];

        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index = ((triplet_base[first_index + 2] + triplet_base[second_index + 2] * 2) >> 4) - 92;
            if (bucket_index < 0) bucket_index = 0;
        } else {
            bucket_index = (triplet_base[first_index + 2] + triplet_base[second_index + 2] * 2) >> 4;
        }
        next_node = node + 1;
        next_node->payload = payload + 1;
        if (bucket_index >= 6000) {
            bucket_index = 5999;
        }

        bucket_heads = (uint32_t *)g_gfx_spatial_bucket_head_table_base;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        node->next = (FtRendererBucketNodeType2 *)bucket_heads[bucket_index];
        bucket_heads[bucket_index] = (uint32_t)node;
    }

    g_render_current_command_cursor = (uint32_t)(command + 4);
}


/* Origine : 0x0044D5A0 EmitPairedTripletRendererBucketPayload40. */
/* Emit a 40-byte paired-triplet payload when the depth sum exceeds 400.
 * Parameters: none. Returns: nothing. Always advance the command by 24 bytes.
 */
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload40(void)
{
    int32_t *command;
    FtRendererPairedTripletPayload40 *payload;
    int32_t first_offset;
    int32_t second_offset;
    int32_t *triplet_base;
    FtRendererBucketNodeType2 *next_node;
    int32_t bucket_index;
    FtRendererBucketNodeType2 *node;
    uint32_t *bucket_heads;

    command = (int32_t *)g_render_current_command_cursor;
    first_offset = command[1] * 3;
    second_offset = command[2] * 3;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;
    if (triplet_base[first_offset + 2] + triplet_base[second_offset + 2] > 400) {
        node = (FtRendererBucketNodeType2 *)g_render_bucket_node_allocation_cursor;
        payload = (FtRendererPairedTripletPayload40 *)node->payload;
        payload->command_tag = command[0] & 0xffff;
        payload->first_x = triplet_base[first_offset];
        payload->first_y = triplet_base[first_offset + 1];
        payload->second_x = triplet_base[second_offset];
        payload->second_y = triplet_base[second_offset + 1];
        payload->command_value_1c = command[5];
        payload->command_value_20 = command[3];
        payload->command_value_24 = command[4];
        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index = ((triplet_base[first_offset + 2] + triplet_base[second_offset + 2] * 2) >> 4) - 92;
            if (bucket_index < 0) bucket_index = 0;
        } else {
            bucket_index = (triplet_base[first_offset + 2] + triplet_base[second_offset + 2] * 2) >> 4;
        }
        next_node = node + 1;
        next_node->payload = payload + 1;
        if (bucket_index >= 6000) bucket_index = 5999;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        bucket_heads = (uint32_t *)g_gfx_spatial_bucket_head_table_base;
        node->next = (FtRendererBucketNodeType2 *)bucket_heads[bucket_index];
        bucket_heads[bucket_index] = (uint32_t)node;
    }
    g_render_current_command_cursor = (uint32_t)(command + 6);
}


/* Origine : 0x0044D680 ProcessRendererOpcode21. */
/* Consume consecutive 44-byte commands tagged21 and emit accepted triangles.
 * Parameters: none; command, triplet, world, resource and buckets are global.
 * Returns: nothing. Remaining count is decremented only when another type-21 command follows and count >=3.
 * Full clipping remains active after a clipped rejection, as in the ASM.
 */
void __cdecl ft_scene_process_renderer_opcode21(void)
{
    int32_t *command;
    int32_t *vertices;
    int32_t first;
    int32_t y;
    int32_t x;
    int32_t z;
    int32_t extent;
    int32_t second_x;
    int32_t second_y;
    int32_t third_x;
    int32_t third_y;
    int32_t second_z;
    int32_t third_z;
    int32_t depth_sum;
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t area;
    int32_t x1, y1, x2, y2, x3, y3;
    short world_kind;
    int32_t *payload;
    int32_t next_node;
    int32_t *heads;
    unsigned char tag;

    vertices = (int32_t *)g_render_current_triplet_table_base;
    command = (int32_t *)g_render_current_command_cursor;
    s_depth21_vertices = (int32_t)vertices;
    do {
        first = command[1];
        y = command[2];
        z = command[3];
        first *= 3;
        s_depth21_second_offset = y * 3;
        z *= 3;
        y = vertices[first + 1];
        x = vertices[first];
        extent = g_raster_clip_max_x_fixed;
        s_depth21_third_offset = z;
        extent -= x;
        z = g_raster_clip_max_y_fixed - y;
        z |= extent;
        z |= y - g_raster_clip_min_y_fixed;
        z |= x - g_raster_clip_min_x_fixed;
        if (z < 0) {
clip_triangle:
            x = vertices[first];
            y = vertices[s_depth21_second_offset];
            extent = x;
            if (extent <= y) extent = y;
            z = s_depth21_third_offset;
            s_depth21_clip_extent = extent;
            z = vertices[z];
            if (extent <= z) extent = z;
            s_depth21_first_offset = first;
            if (extent < g_raster_clip_min_x_fixed) goto rejected;
            if (x >= y) x = y;
            s_depth21_clip_extent = x;
            if (x >= z) x = z;
            else s_depth21_clip_extent = x;
            s_depth21_first_offset = first;
            if (g_raster_clip_max_x_fixed < x) goto rejected;

            x = vertices[first + 1];
            y = vertices[s_depth21_second_offset + 1];
            extent = x;
            if (extent <= y) extent = y;
            z = s_depth21_third_offset;
            s_depth21_clip_extent = extent;
            z = vertices[z + 1];
            if (extent <= z) extent = z;
            s_depth21_first_offset = first;
            if (extent < g_raster_clip_min_y_fixed) goto rejected;
            if (x >= y) x = y;
            s_depth21_clip_extent = x;
            if (x >= z) x = z;
            else s_depth21_clip_extent = x;
            s_depth21_first_offset = first;
            if (g_raster_clip_max_y_fixed >= x) goto accepted;
rejected:
            tag = *((unsigned char *)command + 44);
            command += 11;
            g_render_current_command_cursor = (int32_t)command;
            if (tag != 21 || s_command_list_remaining < 3) return;
            --s_command_list_remaining;
            first = command[1];
            y = command[2];
            z = command[3];
            first *= 3;
            s_depth21_second_offset = y * 3;
            s_depth21_third_offset = z * 3;
            goto clip_triangle;
        }
accepted:
        s_depth21_first_offset = first;
        second_y = vertices[s_depth21_second_offset + 1];
        third_x = vertices[s_depth21_third_offset];
        a = second_y >> 4;
        second_x = vertices[s_depth21_second_offset];
        b = second_x >> 4;
        third_y = vertices[s_depth21_third_offset + 1];
        c = vertices[first + 1] >> 4;
        area = a - c;
        c = (third_x >> 4) - b;
        area *= c;
        c = (third_y >> 4) - a;
        a = (vertices[first] >> 4) - b;
        area += c * a;
        z = s_depth21_third_offset;
        area ^= g_render_triangle_orientation_xor_mask;
        x = s_depth21_second_offset;
        s_depth21_orientation = area;
        third_z = vertices[z + 2];
        second_z = vertices[x + 2];
        depth_sum = third_z + second_z;
        depth_sum += vertices[first + 2];
        if (depth_sum > 600 && s_depth21_orientation > 0) {
            s_depth21_bucket = depth_sum >> 4;
            payload = *(int32_t **)g_render_bucket_node_allocation_cursor;
            /* Detail slot: screen area against texture-coordinate area. */
            if (g_scene_texture_detail_enabled == 1) {
                x1 = vertices[first] >> 8;
                y1 = vertices[first + 1] >> 8;
                x2 = second_x >> 8;
                y2 = second_y >> 8;
                x3 = third_x >> 8;
                y3 = third_y >> 8;
                area = (y2 + y1) * (x2 - x1) + (y1 + y3) * (x1 - x3) + (y2 + y3) * (x3 - x2);
                s_depth21_screen_area = abs((area * 3) >> 1);

                x1 = command[4] >> 8;
                y1 = command[5] >> 8;
                x2 = command[6] >> 8;
                y2 = command[7] >> 8;
                x3 = command[8] >> 8;
                y3 = command[9] >> 8;
                area = abs((y3 + y1) * (x1 - x3) + (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1));
                s_depth21_detail_slot = area;
                if (s_depth21_screen_area > area) {
                    s_depth21_detail_slot = -5;
                } else {
                    s_depth21_detail_slot = (s_depth21_screen_area * 4 <= area) - 4;
                }
            } else {
                s_depth21_detail_slot = -5;
            }
            if (*(int32_t *)(g_world_renderer_state + 88) == 0) goto simple_payload;
            z = *(short *)(g_render_current_world_record + 30);
            s_depth21_world_kind = z;
            if (s_depth21_bucket <= 720 &&
                (z < 100 || z == 200 || (z >= 300 && z <= 302))) {
                if (s_depth21_bucket <= 480) {
                    payload[4] = vertices[first + 2];
                    payload[7] = second_z;
                    payload[10] = third_z;
                } else {
                    s_depth21_average_depth = depth_sum / 3;
                    x = 720 - s_depth21_bucket;
                    y = vertices[first + 2] - s_depth21_average_depth;
                    s_depth21_depth_factor = (float)x * 0.004166666883975267f;
                    payload[4] = (int32_t)((float)y * s_depth21_depth_factor) + s_depth21_average_depth;
                    payload[7] = (int32_t)((float)(second_z - s_depth21_average_depth) * s_depth21_depth_factor) + s_depth21_average_depth;
                    s_depth21_third_depth = third_z;
                    payload[10] = (int32_t)((float)(third_z - s_depth21_average_depth) * s_depth21_depth_factor) + s_depth21_average_depth;
                }
                x = vertices[first];
                y = vertices[first + 1];
                s_depth21_payload = (int32_t)payload;
                payload[0] = 20;
                payload[2] = x;
                payload[3] = y;
                payload[5] = second_x;
                payload[6] = second_y;
                payload[8] = third_x;
                payload[9] = third_y;
                payload[11] = command[4];
                payload[12] = command[5];
                payload[13] = command[6];
                payload[14] = command[7];
                payload[15] = command[8];
                payload[16] = command[9];
                a = s_depth21_detail_slot;
                payload += 17;
                b = g_render_current_resource_data;
                c = command[10];
                x = ((int32_t *)b)[a] + c;
                next_node = g_render_bucket_node_allocation_cursor + 8;
                payload[-16] = x;
            } else {
simple_payload:
                x = vertices[first];
                y = vertices[first + 1];
                s_depth21_payload = (int32_t)payload;
                payload[0] = 17;
                payload[1] = x;
                payload[2] = y;
                payload[3] = second_x;
                b = g_render_current_resource_data;
                payload[4] = second_y;
                payload[5] = third_x;
                a = s_depth21_detail_slot;
                payload[6] = third_y;
                payload[7] = (int32_t)(command + 4);
                x = ((int32_t *)b)[a];
                payload += 9;
                x += command[10];
                next_node = g_render_bucket_node_allocation_cursor + 8;
                payload[-1] = x;
            }
            /* This callback applies -80 even for world kinds below100. */
            x = s_depth21_bucket - 80;
            *(int32_t *)next_node = (int32_t)payload;
            s_depth21_bucket = x;
            world_kind = *(short *)(g_render_current_world_record + 30);
            if (world_kind >= 100) {
                if (world_kind == 210) s_depth21_bucket -= 84;
                else s_depth21_bucket -= 92;
            }
            if (s_depth21_bucket < 0) s_depth21_bucket = 0;
            if (s_depth21_bucket >= 6000) s_depth21_bucket = 5999;
            heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
            x = s_depth21_bucket;
            ((int32_t *)g_render_bucket_node_allocation_cursor)[1] = heads[x];
            heads[x] = (int32_t)g_render_bucket_node_allocation_cursor;
            g_render_bucket_node_allocation_cursor = next_node;
        }
        tag = *((unsigned char *)command + 44);
        command += 11;
        g_render_current_command_cursor = (int32_t)command;
        if (tag != 21 || s_command_list_remaining < 3) return;
        --s_command_list_remaining;
    } while (1);
}

/* Origine : 0x0044DCE0 EmitType2RendererBucketPayload. */
/*
 * Emit a type-2 payload and link it into the clamped depth bucket when depth>200.
 * Parameters: none. Returns: nothing. Always advance the command by 12 bytes.
 */
void __cdecl ft_scene_emit_type2_renderer_bucket_payload(void)
{
    int32_t triplet_offset;
    int32_t *command;
    int32_t *triplet_base;
    FtRendererType2Payload *payload;
    uint32_t *bucket_heads;
    FtRendererBucketNodeType2 *next_node;
    int32_t bucket_index;
    FtRendererBucketNodeType2 *node;

    command = (int32_t *)g_render_current_command_cursor;
    triplet_base = (int32_t *)g_render_current_triplet_table_base;
    triplet_offset = command[1] * 3;
    bucket_index = triplet_base[triplet_offset + 2];
    if (bucket_index > 200) {
        node = (FtRendererBucketNodeType2 *)g_render_bucket_node_allocation_cursor;
        payload = (FtRendererType2Payload *)node->payload;
        payload->kind = 2;
        payload->triplet_x = triplet_base[triplet_offset];
        payload->triplet_y = triplet_base[triplet_offset + 1];
        payload->command_value = command[2];
        payload->render_data =
            (unsigned char *)g_race_world_render_data;
        bucket_index *= 3;
        if (*(short *)(g_render_current_world_record + 30) >= 100) {
            bucket_index = (bucket_index >> 4) - 92;
            if (bucket_index < 0) bucket_index = 0;
        } else {
            bucket_index >>= 4;
        }
        next_node = node + 1;
        next_node->payload = (void *)(1 + payload);
        if (6000 <= bucket_index) bucket_index = 5999;
        bucket_heads = (uint32_t *)g_gfx_spatial_bucket_head_table_base;
        g_render_bucket_node_allocation_cursor = (uint32_t)next_node;
        node->next = (FtRendererBucketNodeType2 *)bucket_heads[bucket_index];
        bucket_heads[bucket_index] = (uint32_t)node;
    }
    g_render_current_command_cursor = (uint32_t)(command + 3);
}


/* Origine : 0x0044DD90 RasterizeWorldRendererTriangleVariantDD90. */
/* Consume consecutive 44-byte commands tagged17 and emit accepted triangles.
 * Parameters: none; command, triplet, world, resource and buckets are global.
 * Returns: nothing. Remaining count includes the first unconsumed command.
 * Full clipping remains active after a clipped rejection, as in the ASM.
 */
void __cdecl ft_scene_rasterize_world_renderer_triangle_variant_dd_90(void)
{
    int32_t *command;
    int32_t *vertices;
    int first;
    int32_t y;
    int z;
    int32_t x;
    int32_t extent;
    int32_t third_x;
    int second_y;
    int32_t third_y;
    int32_t depth_sum;
    int32_t area;
    int32_t bucket;
    int32_t slot;
    int32_t second_x;
    short kind;
    int32_t first_z;
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t x1, y1, x2, y2, x3, y3;
    int32_t screen_area;
    int32_t *resource_data;
    int32_t *payload;
    int32_t next_node;
    unsigned char tag;
    int32_t *heads;

    vertices = (int32_t *)g_render_current_triplet_table_base;
    command = (int32_t *)g_render_current_command_cursor;
    s_texel17_vertices = (int32_t)vertices;
    do {
        first = command[1] * 3;
        s_texel17_second_offset = command[2] * 3;
        z = command[3] * 3;
        y = vertices[first + 1];
        x = vertices[first];
        extent = g_raster_clip_max_x_fixed;
        s_texel17_third_offset = z;
        extent -= x;
        z = g_raster_clip_max_y_fixed - y;
        z |= extent;
        z |= y - g_raster_clip_min_y_fixed;
        z |= x - g_raster_clip_min_x_fixed;
        if (z < 0) {
clip_triangle:
            x = vertices[first];
            y = vertices[s_texel17_second_offset];
            extent = x;
            if (extent <= y) extent = y;
            z = s_texel17_third_offset;
            s_texel17_clip_extent = extent;
            z = vertices[z];
            if (extent <= z) extent = z;
            s_texel17_first_offset = first;
            if (extent < g_raster_clip_min_x_fixed) goto rejected;
            if (x >= y) x = y;
            s_texel17_clip_extent = x;
            if (x >= z) x = z;
            else s_texel17_clip_extent = x;
            s_texel17_first_offset = first;
            if (g_raster_clip_max_x_fixed < x) goto rejected;

            x = vertices[first + 1];
            y = vertices[s_texel17_second_offset + 1];
            extent = x;
            if (extent <= y) extent = y;
            z = s_texel17_third_offset;
            s_texel17_clip_extent = extent;
            z = vertices[z + 1];
            if (extent <= z) extent = z;
            s_texel17_first_offset = first;
            if (extent < g_raster_clip_min_y_fixed) goto rejected;
            if (x >= y) x = y;
            s_texel17_clip_extent = x;
            if (x >= z) x = z;
            else s_texel17_clip_extent = x;
            s_texel17_first_offset = first;
            if (g_raster_clip_max_y_fixed >= x) goto accepted;
rejected:
            tag = *((unsigned char *)command + 44);
            command += 11;
            g_render_current_command_cursor = (int32_t)command;
            --s_command_list_remaining;
            if (tag != 17 || s_command_list_remaining <= 0) {
                ++s_command_list_remaining;
                return;
            }
            first = command[1];
            y = command[2];
            z = command[3];
            first *= 3;
            s_texel17_second_offset = y * 3;
            s_texel17_third_offset = z * 3;
            goto clip_triangle;
        }
accepted:
        s_texel17_first_offset = first;
        second_y = vertices[s_texel17_second_offset + 1];
        third_x = vertices[s_texel17_third_offset];
        a = second_y >> 4;
        second_x = vertices[s_texel17_second_offset];
        b = second_x >> 4;
        third_y = vertices[s_texel17_third_offset + 1];
        c = vertices[first + 1] >> 4;
        area = a - c;
        c = (third_x >> 4) - b;
        area *= c;
        c = (third_y >> 4) - a;
        a = (vertices[first] >> 4) - b;
        first_z = vertices[first + 2];
        area += c * a;
        z = s_texel17_third_offset;
        area ^= g_render_triangle_orientation_xor_mask;
        x = s_texel17_second_offset;
        s_texel17_clip_extent = area;
        depth_sum = first_z + vertices[z + 2];
        depth_sum += vertices[x + 2];
        if (depth_sum > 600 && s_texel17_clip_extent > 0) {
            bucket = depth_sum >> 4;
            payload = *(int32_t **)g_render_bucket_node_allocation_cursor;
            /* Detail slot: screen area against texture-coordinate area. */
            x1 = vertices[first] >> 8;
            y1 = vertices[first + 1] >> 8;
            x2 = second_x >> 8;
            y2 = second_y >> 8;
            x3 = third_x >> 8;
            y3 = third_y >> 8;
            area = (y1 + y3) * (x1 - x3) + (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1);
            s_texel17_screen_area = abs((area * 3) >> 1);

            x1 = command[4] >> 8;
            y1 = command[5] >> 8;
            x2 = command[6] >> 8;
            y2 = command[7] >> 8;
            x3 = command[8] >> 8;
            y3 = command[9] >> 8;
            area = abs((y1 + y3) * (x1 - x3) + (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1));
            s_texel17_detail_slot = area;
            screen_area = s_texel17_screen_area;
            if (screen_area > area) {
                slot = -5;
            } else if ((screen_area << 2) > area) {
                slot = -4;
            } else {
                slot = ((screen_area << 4) <= area) - 3;
            }
            payload[1] = vertices[first];
            payload[2] = vertices[first + 1];
            payload[3] = second_x;
            payload[4] = second_y;
            payload[5] = third_x;
            payload[6] = third_y;
            payload[7] = (int32_t)(command + 4);
            resource_data = (int32_t *)g_render_current_resource_data;
            s_texel17_detail_slot = slot;
            if (slot == -5 && resource_data[-5] != resource_data[0]) {
                /* Type 22: texel address taken from the first UV pair. */
                x = command[4] >> 14;
                y = command[5] >> 14;
                payload[0] = 22;
                s_texel17_texel_column = x;
                s_texel17_texel_row = y;
                payload[8] = ((command[10] + (y << 14)) << 2) +
                             *(int32_t *)((unsigned char *)resource_data + (x << 4));
            } else {
                payload[0] = 17;
                payload[8] = resource_data[slot] + command[10];
            }
            next_node = g_render_bucket_node_allocation_cursor + 8;
            kind = *(short *)(g_render_current_world_record + 30);
            s_texel17_payload = (int32_t)payload;
            payload += 9;
            *(int32_t *)next_node = (int32_t)payload;
            if (kind >= 100) {
                if (kind == 210) bucket -= 84;
                else bucket -= 92;
                s_texel17_bucket = bucket;
                if (bucket < 0) bucket = 0;
            }
            s_texel17_bucket = bucket;
            if (bucket >= 6000) bucket = 5999;
            heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
            s_texel17_bucket = bucket;
            ((int32_t *)g_render_bucket_node_allocation_cursor)[1] = heads[bucket];
            heads[bucket] = (int32_t)g_render_bucket_node_allocation_cursor;
            g_render_bucket_node_allocation_cursor = next_node;
        }
        tag = *((unsigned char *)command + 44);
        command += 11;
        g_render_current_command_cursor = (int32_t)command;
        --s_command_list_remaining;
    } while (tag == 17 && s_command_list_remaining > 0);
    ++s_command_list_remaining;
}

/* Origine : 0x0044E2E0 EmitResourceDetailInterpolatedTriangleCommands. */
/* Consume consecutive 44-byte commands tagged17 and emit accepted triangles.
 * Parameters: none; command, triplet, world, resource and buckets are global.
 * Returns: nothing. Remaining count includes the first unconsumed command.
 * Full clipping remains active after a clipped rejection, as in the ASM.
 */
void __cdecl ft_scene_emit_resource_detail_interpolated_triangle_commands(void)
{
    int32_t *vertices;
    int32_t *command;
    int32_t first;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t extent;
    int32_t second_x;
    int32_t second_y;
    int32_t third_x;
    int32_t third_y;
    int32_t second_z;
    int32_t third_z;
    int32_t depth_sum;
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t area;
    int32_t x1, y1, x2, y2, x3, y3;
    int32_t screen_area;
    short world_kind;
    int32_t *payload;
    int32_t next_node;
    int32_t *heads;
    unsigned char tag;

    vertices = (int32_t *)g_render_current_triplet_table_base;
    command = (int32_t *)g_render_current_command_cursor;
    s_texel_depth17_vertices = (int32_t)vertices;
    do {
        first = command[1];
        y = command[2];
        z = command[3];
        first *= 3;
        s_texel_depth17_second_offset = y * 3;
        z *= 3;
        y = vertices[first + 1];
        x = vertices[first];
        extent = g_raster_clip_max_x_fixed;
        s_texel_depth17_third_offset = z;
        extent -= x;
        z = g_raster_clip_max_y_fixed - y;
        z |= extent;
        z |= y - g_raster_clip_min_y_fixed;
        z |= x - g_raster_clip_min_x_fixed;
        if (z < 0) {
clip_triangle:
            x = vertices[first];
            y = vertices[s_texel_depth17_second_offset];
            extent = y;
            if (extent <= x) extent = x;
            z = s_texel_depth17_third_offset;
            s_texel_depth17_clip_extent = extent;
            z = vertices[z];
            if (extent <= z) extent = z;
            s_texel_depth17_first_offset = first;
            if (extent < g_raster_clip_min_x_fixed) goto rejected;
            if (y >= x) y = x;
            s_texel_depth17_clip_extent = y;
            if (y >= z) y = z;
            else s_texel_depth17_clip_extent = y;
            s_texel_depth17_first_offset = first;
            if (g_raster_clip_max_x_fixed < y) goto rejected;

            y = vertices[s_texel_depth17_second_offset + 1];
            x = vertices[first + 1];
            extent = y;
            if (extent <= x) extent = x;
            z = s_texel_depth17_third_offset;
            s_texel_depth17_clip_extent = extent;
            z = vertices[z + 1];
            if (extent <= z) extent = z;
            s_texel_depth17_first_offset = first;
            if (extent < g_raster_clip_min_y_fixed) goto rejected;
            if (y >= x) y = x;
            s_texel_depth17_clip_extent = y;
            if (y >= z) y = z;
            else s_texel_depth17_clip_extent = y;
            s_texel_depth17_first_offset = first;
            if (g_raster_clip_max_y_fixed >= y) goto accepted;
rejected:
            tag = *((unsigned char *)command + 44);
            command += 11;
            g_render_current_command_cursor = (int32_t)command;
            --s_command_list_remaining;
            if (tag != 17 || s_command_list_remaining <= 0) {
                ++s_command_list_remaining;
                return;
            }
            first = command[1];
            y = command[2];
            z = command[3];
            first *= 3;
            s_texel_depth17_second_offset = y * 3;
            s_texel_depth17_third_offset = z * 3;
            goto clip_triangle;
        }
accepted:
        s_texel_depth17_first_offset = first;
        third_y = vertices[s_texel_depth17_third_offset + 1];
        second_y = vertices[s_texel_depth17_second_offset + 1];
        a = second_y >> 4;
        second_x = vertices[s_texel_depth17_second_offset];
        b = second_x >> 4;
        third_x = vertices[s_texel_depth17_third_offset];
        c = (vertices[first] >> 4) - b;
        area = ((third_y >> 4) - a) * c;
        c = vertices[first + 1] >> 4;
        a -= c;
        c = (third_x >> 4) - b;
        area += a * c;
        area ^= g_render_triangle_orientation_xor_mask;
        x = s_texel_depth17_second_offset;
        z = s_texel_depth17_third_offset;
        second_z = vertices[x + 2];
        (s_texel_depth17_orientation) = area;
        third_z = vertices[z + 2];
        depth_sum = second_z + vertices[first + 2];
        depth_sum += third_z;
        if (depth_sum > 600 && area > 0) {
            s_texel_depth17_bucket = depth_sum >> 4;
            payload = *(int32_t **)g_render_bucket_node_allocation_cursor;
            /* Detail slot: screen area against texture-coordinate area. */
            if (g_scene_texture_detail_enabled == 1) {
                x1 = vertices[first] >> 8;
                y1 = vertices[first + 1] >> 8;
                x2 = second_x >> 8;
                y2 = second_y >> 8;
                x3 = third_x >> 8;
                y3 = third_y >> 8;
                area = (y1 + y3) * (x1 - x3) + (y1 + y2) * (x2 - x1) + (y2 + y3) * (x3 - x2);
                s_texel_depth17_screen_area = abs((area * 3) >> 1);

                x1 = command[4] >> 8;
                y1 = command[5] >> 8;
                x2 = command[6] >> 8;
                y2 = command[7] >> 8;
                x3 = command[8] >> 8;
                y3 = command[9] >> 8;
                area = abs((y3 + y1) * (x1 - x3) + (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1));
                s_texel_depth17_detail_slot = area;
                screen_area = s_texel_depth17_screen_area;
                if (screen_area > area) {
                    s_texel_depth17_detail_slot = -5;
                } else if ((screen_area << 2) > area) {
                    s_texel_depth17_detail_slot = -4;
                } else {
                    s_texel_depth17_detail_slot = ((screen_area << 4) <= area) - 3;
                }
            } else {
                s_texel_depth17_detail_slot = -4;
            }
            world_kind = *(short *)(g_render_current_world_record + 30);
            z = world_kind;
            s_texel_depth17_world_kind = z;
            if (s_texel_depth17_bucket <= 720 &&
                (z < 100 || z == 200 ||
                 (z >= 300 && z <= 302))) {
                if (s_texel_depth17_bucket <= 480) {
                    payload[4] = vertices[first + 2];
                    payload[7] = second_z;
                    payload[10] = third_z;
                } else {
                    s_texel_depth17_average_depth = depth_sum / 3;
                    x = 720 - s_texel_depth17_bucket;
                    y = vertices[first + 2] - s_texel_depth17_average_depth;
                    s_texel_depth17_depth_factor = (float)x * 0.004166666883975267f;
                    payload[4] = (int32_t)((float)y * s_texel_depth17_depth_factor) + s_texel_depth17_average_depth;
                    payload[7] = (int32_t)((float)(second_z - s_texel_depth17_average_depth) * s_texel_depth17_depth_factor) + s_texel_depth17_average_depth;
                    s_texel_depth17_third_depth = third_z;
                    payload[10] = (int32_t)((float)(third_z - s_texel_depth17_average_depth) * s_texel_depth17_depth_factor) + s_texel_depth17_average_depth;
                }
                x = vertices[first];
                y = vertices[first + 1];
                payload[0] = 20;
                payload[2] = x;
                payload[3] = y;
                payload[5] = second_x;
                payload[6] = second_y;
                payload[8] = third_x;
                payload[9] = third_y;
                z = s_texel_depth17_detail_slot;
                if (z == -5 && ((int32_t *)g_render_current_resource_data)[-5] != ((int32_t *)g_render_current_resource_data)[0]) {
                    x = command[4];
                    y = command[5];
                    payload[11] = (x & 16383) << 2;
                    payload[12] = (y & 16383) << 2;
                    payload[13] = (command[6] & 16383) << 2;
                    payload[14] = (command[7] & 16383) << 2;
                    payload[15] = (command[8] & 16383) << 2;
                    x >>= 14;
                    y >>= 14;
                    s_texel_depth17_texel_column = x;
                    s_texel_depth17_texel_row = y;
                    payload[16] = (command[9] & 16383) << 2;
                    y <<= 14;
                    x <<= 4;
                    y += command[10];
                    z = *(int32_t *)(g_render_current_resource_data + x);
                    x = z + y * 4;
                } else {
                    payload[11] = command[4];
                    payload[12] = command[5];
                    payload[13] = command[6];
                    payload[14] = command[7];
                    payload[15] = command[8];
                    payload[16] = command[9];
                    x = ((int32_t *)g_render_current_resource_data)[s_texel_depth17_detail_slot] + command[10];
                }
                next_node = g_render_bucket_node_allocation_cursor + 8;
                payload[1] = x;
                s_texel_depth17_payload = (int32_t)payload;
                payload += 17;
            } else {
                x = vertices[first];
                y = vertices[first + 1];
                payload[1] = x;
                payload[2] = y;
                payload[3] = second_x;
                payload[4] = second_y;
                payload[5] = third_x;
                payload[6] = third_y;
                payload[7] = (int32_t)(command + 4);
                z = s_texel_depth17_detail_slot;
                if (z == -5 && ((int32_t *)g_render_current_resource_data)[-5] != ((int32_t *)g_render_current_resource_data)[0]) {
                    x = command[4] >> 14;
                    y = command[5] >> 14;
                    payload[0] = 22;
                    s_texel_depth17_texel_column = x;
                    s_texel_depth17_texel_row = y;
                    payload[8] = *(int32_t *)(g_render_current_resource_data + (x << 4)) +
                                 (command[10] + (y << 14)) * 4;
                } else {
                    payload[0] = 17;
                    payload[8] = ((int32_t *)g_render_current_resource_data)[z] + command[10];
                }
                next_node = g_render_bucket_node_allocation_cursor + 8;
                s_texel_depth17_payload = (int32_t)payload;
                payload += 9;
            }
            *(int32_t *)next_node = (int32_t)payload;
            if (world_kind >= 100) {
                if (world_kind == 210) s_texel_depth17_bucket -= 84;
                else s_texel_depth17_bucket -= 92;
                if (s_texel_depth17_bucket < 0) s_texel_depth17_bucket = 0;
            }
            if (s_texel_depth17_bucket >= 6000) s_texel_depth17_bucket = 5999;
            heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
            x = s_texel_depth17_bucket;
            ((int32_t *)g_render_bucket_node_allocation_cursor)[1] = heads[x];
            heads[x] = (int32_t)g_render_bucket_node_allocation_cursor;
            g_render_bucket_node_allocation_cursor = next_node;
        }
        tag = *((unsigned char *)command + 44);
        command += 11;
        g_render_current_command_cursor = (int32_t)command;
        --s_command_list_remaining;
    } while (tag == 17 && s_command_list_remaining > 0);
    ++s_command_list_remaining;
}

/* Origine : 0x0044EA30 EmitBiasedResourceDetailTriangleCommands. */
/* Consume consecutive 44-byte commands tagged17 and emit accepted triangles.
 * Parameters: none; command, triplet, world, resource and buckets are global.
 * Returns: nothing. Remaining count includes the first unconsumed command.
 * Full clipping remains active after a clipped rejection, as in the ASM.
 */
void __cdecl ft_scene_emit_biased_resource_detail_triangle_commands(void)
{
    int32_t *vertices;
    int32_t *command;
    int32_t first;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t extent;
    int32_t second_x;
    int32_t second_y;
    int32_t third_x;
    int32_t third_y;
    int32_t second_z;
    int32_t third_z;
    int32_t depth_sum;
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t area;
    int32_t x1, y1, x2, y2, x3, y3;
    int32_t screen_area;
    short kind;
    int32_t *payload;
    int32_t next_node;
    int32_t *heads;
    unsigned char tag;

    vertices = (int32_t *)g_render_current_triplet_table_base;
    command = (int32_t *)g_render_current_command_cursor;
    s_texel_depth21_vertices = (int32_t)vertices;
    do {
        first = command[1];
        y = command[2];
        z = command[3];
        first *= 3;
        s_texel_depth21_second_offset = y * 3;
        z *= 3;
        y = vertices[first + 1];
        x = vertices[first];
        extent = g_raster_clip_max_x_fixed;
        s_texel_depth21_third_offset = z;
        extent -= x;
        z = g_raster_clip_max_y_fixed - y;
        z |= extent;
        z |= y - g_raster_clip_min_y_fixed;
        z |= x - g_raster_clip_min_x_fixed;
        if (z < 0) {
clip_triangle:
            x = vertices[first];
            y = vertices[s_texel_depth21_second_offset];
            extent = y;
            if (extent <= x) extent = x;
            z = s_texel_depth21_third_offset;
            s_texel_depth21_clip_extent = extent;
            z = vertices[z];
            if (extent <= z) extent = z;
            s_texel_depth21_first_offset = first;
            if (extent < g_raster_clip_min_x_fixed) goto rejected;
            if (y >= x) y = x;
            s_texel_depth21_clip_extent = y;
            if (y >= z) y = z;
            else s_texel_depth21_clip_extent = y;
            s_texel_depth21_first_offset = first;
            if (g_raster_clip_max_x_fixed < y) goto rejected;

            y = vertices[s_texel_depth21_second_offset + 1];
            x = vertices[first + 1];
            extent = y;
            if (extent <= x) extent = x;
            z = s_texel_depth21_third_offset;
            s_texel_depth21_clip_extent = extent;
            z = vertices[z + 1];
            if (extent <= z) extent = z;
            s_texel_depth21_first_offset = first;
            if (extent < g_raster_clip_min_y_fixed) goto rejected;
            if (y >= x) y = x;
            s_texel_depth21_clip_extent = y;
            if (y >= z) y = z;
            else s_texel_depth21_clip_extent = y;
            s_texel_depth21_first_offset = first;
            if (g_raster_clip_max_y_fixed >= y) goto accepted;
rejected:
            tag = *((unsigned char *)command + 44);
            command += 11;
            g_render_current_command_cursor = (int32_t)command;
            --s_command_list_remaining;
            if (tag != 17 || s_command_list_remaining <= 0) {
                ++s_command_list_remaining;
                return;
            }
            first = command[1];
            y = command[2];
            z = command[3];
            first *= 3;
            s_texel_depth21_second_offset = y * 3;
            s_texel_depth21_third_offset = z * 3;
            goto clip_triangle;
        }
accepted:
        s_texel_depth21_first_offset = first;
        third_y = vertices[s_texel_depth21_third_offset + 1];
        second_y = vertices[s_texel_depth21_second_offset + 1];
        a = second_y >> 4;
        second_x = vertices[s_texel_depth21_second_offset];
        b = second_x >> 4;
        third_x = vertices[s_texel_depth21_third_offset];
        c = (vertices[first] >> 4) - b;
        area = ((third_y >> 4) - a) * c;
        c = vertices[first + 1] >> 4;
        a -= c;
        c = (third_x >> 4) - b;
        area += a * c;
        area ^= g_render_triangle_orientation_xor_mask;
        x = s_texel_depth21_second_offset;
        z = s_texel_depth21_third_offset;
        second_z = vertices[x + 2];
        s_texel_depth21_orientation = area;
        third_z = vertices[z + 2];
        depth_sum = second_z + third_z;
        depth_sum += vertices[first + 2];
        if (depth_sum > 600 && area > 0) {
            s_texel_depth21_bucket = depth_sum >> 4;
            payload = *(int32_t **)g_render_bucket_node_allocation_cursor;
            /* Detail slot: screen area against texture-coordinate area. */
            if (g_scene_texture_detail_enabled == 1) {
                x1 = vertices[first] >> 8;
                y1 = vertices[first + 1] >> 8;
                x2 = second_x >> 8;
                y2 = second_y >> 8;
                x3 = third_x >> 8;
                y3 = third_y >> 8;
                area = (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1) + (y1 + y3) * (x1 - x3);
                s_texel_depth21_screen_area = abs((area * 3) >> 1);

                x1 = command[4] >> 8;
                y1 = command[5] >> 8;
                x2 = command[6] >> 8;
                y2 = command[7] >> 8;
                x3 = command[8] >> 8;
                y3 = command[9] >> 8;
                area = abs((y3 + y1) * (x1 - x3) + (y3 + y2) * (x3 - x2) + (y2 + y1) * (x2 - x1));
                s_texel_depth21_detail_slot = area;
                screen_area = s_texel_depth21_screen_area;
                if (screen_area > area) {
                    s_texel_depth21_detail_slot = -5;
                } else if ((screen_area << 2) > area) {
                    s_texel_depth21_detail_slot = -4;
                } else {
                    s_texel_depth21_detail_slot = ((screen_area << 4) <= area) - 3;
                }
            } else {
                s_texel_depth21_detail_slot = -4;
            }
            kind = *(short *)(g_render_current_world_record + 30);
            z = kind;
            s_texel_depth21_world_kind = z;
            if (s_texel_depth21_bucket <= 720 &&
                (z < 100 || z == 200 ||
                 (z >= 300 && z <= 302))) {
                if (s_texel_depth21_bucket <= 480) {
                    payload[4] = vertices[first + 2];
                    payload[7] = second_z;
                    payload[10] = third_z;
                } else {
                    s_texel_depth21_average_depth = depth_sum / 3;
                    x = 720 - s_texel_depth21_bucket;
                    y = vertices[first + 2] - s_texel_depth21_average_depth;
                    s_texel_depth21_depth_factor = (float)x * 0.004166666883975267f;
                    payload[4] = (int32_t)((float)y * s_texel_depth21_depth_factor) + s_texel_depth21_average_depth;
                    payload[7] = (int32_t)((float)(second_z - s_texel_depth21_average_depth) * s_texel_depth21_depth_factor) + s_texel_depth21_average_depth;
                    s_texel_depth21_third_depth = third_z;
                    payload[10] = (int32_t)((float)(third_z - s_texel_depth21_average_depth) * s_texel_depth21_depth_factor) + s_texel_depth21_average_depth;
                }
                x = vertices[first];
                y = vertices[first + 1];
                payload[0] = 20;
                payload[2] = x;
                payload[3] = y;
                payload[5] = second_x;
                payload[6] = second_y;
                payload[8] = third_x;
                payload[9] = third_y;
                z = s_texel_depth21_detail_slot;
                if (z == -5 && ((int32_t *)g_render_current_resource_data)[-5] != ((int32_t *)g_render_current_resource_data)[0]) {
                    x = command[4];
                    y = command[5];
                    payload[11] = (x & 16383) << 2;
                    payload[12] = (y & 16383) << 2;
                    payload[13] = (command[6] & 16383) << 2;
                    payload[14] = (command[7] & 16383) << 2;
                    payload[15] = (command[8] & 16383) << 2;
                    x >>= 14;
                    y >>= 14;
                    s_texel_depth21_texel_column = x;
                    s_texel_depth21_texel_row = y;
                    payload[16] = (command[9] & 16383) << 2;
                    y <<= 14;
                    x <<= 4;
                    y += command[10];
                    z = *(int32_t *)(g_render_current_resource_data + x);
                    x = z + y * 4;
                } else {
                    payload[11] = command[4];
                    payload[12] = command[5];
                    payload[13] = command[6];
                    payload[14] = command[7];
                    payload[15] = command[8];
                    payload[16] = command[9];
                    x = ((int32_t *)g_render_current_resource_data)[s_texel_depth21_detail_slot] + command[10];
                }
                next_node = g_render_bucket_node_allocation_cursor + 8;
                payload[1] = x;
                s_texel_depth21_payload = (int32_t)payload;
                payload += 17;
            } else {
                x = vertices[first];
                y = vertices[first + 1];
                payload[1] = x;
                payload[2] = y;
                payload[3] = second_x;
                payload[4] = second_y;
                payload[5] = third_x;
                payload[6] = third_y;
                payload[7] = (int32_t)(command + 4);
                z = s_texel_depth21_detail_slot;
                if (z == -5 && ((int32_t *)g_render_current_resource_data)[-5] != ((int32_t *)g_render_current_resource_data)[0]) {
                    x = command[4] >> 14;
                    y = command[5] >> 14;
                    payload[0] = 22;
                    s_texel_depth21_texel_column = x;
                    s_texel_depth21_texel_row = y;
                    payload[8] = *(int32_t *)(g_render_current_resource_data + (x << 4)) +
                                 (command[10] + (y << 14)) * 4;
                } else {
                    payload[0] = 17;
                    payload[8] = ((int32_t *)g_render_current_resource_data)[z] + command[10];
                }
                next_node = g_render_bucket_node_allocation_cursor + 8;
                s_texel_depth21_payload = (int32_t)payload;
                payload += 9;
            }
            *(int32_t *)next_node = (int32_t)payload;
            /* This variant biases every bucket before the world-kind bias. */
            s_texel_depth21_bucket -= 80;
            if (kind >= 100) {
                if (kind == 210) s_texel_depth21_bucket -= 84;
                else s_texel_depth21_bucket -= 92;
            }
            if (s_texel_depth21_bucket < 0) s_texel_depth21_bucket = 0;
            if (s_texel_depth21_bucket >= 6000) s_texel_depth21_bucket = 5999;
            heads = (int32_t *)g_gfx_spatial_bucket_head_table_base;
            x = s_texel_depth21_bucket;
            ((int32_t *)g_render_bucket_node_allocation_cursor)[1] = heads[x];
            heads[x] = (int32_t)g_render_bucket_node_allocation_cursor;
            g_render_bucket_node_allocation_cursor = next_node;
        }
        tag = *((unsigned char *)command + 44);
        command += 11;
        g_render_current_command_cursor = (int32_t)command;
        --s_command_list_remaining;
    } while (tag == 17 && s_command_list_remaining > 0);
    ++s_command_list_remaining;
}


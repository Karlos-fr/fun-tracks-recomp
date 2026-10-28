/**
 * @file world_context.h
 * @brief Recomp (docs/MENU_DEMO_PLAN.md, étape 3) : contexte de monde, pour garder plusieurs
 * mondes de dessin en mémoire.
 *
 * Le code d'origine n'a qu'un monde : ses réserves, sa grille spatiale et l'état de sa caméra sont
 * des globales, créées par ft_scene_initialize_world_memory_pools et
 * ft_scene_initialize_world_spatial_index (render/world/world_scene.c). Le menu et la course
 * créent chacun le leur et remplacent le précédent. Un contexte de monde range ces globales :
 * on range le monde actif, on en remet un autre, et le code d'origine dessine sans changement
 * celui que ses globales désignent (comme le « contexte courant » d'OpenGL).
 *
 * Le contexte couvre le dessin seulement : la simulation d'une course reste unique.
 */
#ifndef FUNTRACKS_WORLD_CONTEXT_H
#define FUNTRACKS_WORLD_CONTEXT_H

#include "render/world/world_scene.h"

/** Globales d'un monde de dessin. La liste n'existe qu'ici : toute globale d'un monde y figure. */
typedef struct FtWorldContext {
    /* Réserves (ft_scene_initialize_world_memory_pools) et leurs allocations. */
    void **owned_allocation_table;
    int32_t owned_allocation_count;
    FtWorldMemoryRegionDescriptor memory_region_descriptors[500];
    int32_t memory_pool_descriptor_count;
    FtSpatialObject **visible_objects;            /* g_world_dword_pool1500 */
    struct FtRendererCommandListEntry *object_command_lists;
    FtRendererBucketNode **bucket_heads;          /* g_gfx_spatial_bucket_head_table_base */
    FtWorldRendererState *renderer_state;
    FtWorldRendererState *main_renderer_state;    /* g_game_main_render_state_address */
    int32_t *projected_vertices;
    FtRendererBucketNode *bucket_nodes;           /* g_world_eight_byte_record_pool */
    uint8_t **textures;                           /* g_world_dword_pool1000 */
    void **record_pool;                           /* g_world_record_pool_base */
    uint8_t *command_write_cursor;                /* g_render_command_write_cursor */
    float *sine_table;
    float *sine_table_offset900;
    int32_t memory_sample_frame;
    int32_t texture_detail_enabled;
    /* Grille spatiale (ft_scene_initialize_world_spatial_index). */
    FtSpatialObject **spatial_cell_heads;
    int32_t spatial_grid_width;
    int32_t spatial_grid_height;
    FtSpatialObject **spatial_free_list;
    FtSpatialObject *spatial_object_pool;
    FtSpatialObject **spatial_free_cursor;
    int32_t spatial_width_units;
    int32_t spatial_height_units;
    /* Tables de couleurs et palette lues par le dessin du monde. */
    uint8_t *transparent_overlay_table;           /* g_world_transparent_overlay_table */
    uint8_t *color_blend_table;                   /* g_world_color_blend_table */
    uint8_t *overlay_table;                       /* g_race_world_render_data */
    int32_t object_filter;                        /* g_render_world_object_filter */
    const unsigned char *scene_palette;           /* g_world_scene_palette */
} FtWorldContext;

/**
 * @brief Range le monde actif dans context, puis vide ses globales (un monde vide, comme au
 *        lancement du jeu) : un autre monde peut être créé ou remis.
 * @param context Reçoit le monde actif.
 */
void ft_world_context_store(FtWorldContext *context);

/**
 * @brief Vide les globales du monde actif (un monde vide, comme au lancement du jeu), quand sa
 *        mémoire vient d'être libérée : plus aucun pointeur vers elle (tables de couleurs de la
 *        course, lues sinon par la vue de l'aperçu des menus).
 */
void ft_world_context_clear(void);

/**
 * @brief Remet un monde rangé : ses globales redeviennent celles du code d'origine.
 * @param context Monde rangé par ft_world_context_store (le monde actif doit avoir été rangé avant).
 */
void ft_world_context_restore(const FtWorldContext *context);

#endif

/**
 * @file world_context.c
 * @brief Recomp (docs/MENU_DEMO_PLAN.md, étape 3) : contexte de monde (voir world_context.h).
 */
#include <string.h>

#include "render/world/world_context.h"
#include "game/data/global_data_links.h"
#include "game/application/race_session_loading.h"
#include "game/renderer/empty_render_submission.h"
#include "game/renderer/renderer_bucket_flush.h"
#include "game/renderer/renderer_byte_lookup.h"

/** @brief Range le monde actif dans context, puis vide ses globales (voir world_context.h). */
void ft_world_context_store(FtWorldContext *context)
{
    context->owned_allocation_table = g_world_owned_allocation_table;
    context->owned_allocation_count = g_world_owned_allocation_count;
    memcpy(context->memory_region_descriptors, g_world_memory_region_descriptors,
           sizeof(context->memory_region_descriptors));
    context->memory_pool_descriptor_count = g_world_memory_pool_descriptor_count;
    context->visible_objects = g_world_dword_pool1500;
    context->object_command_lists = g_world_object_command_lists;
    context->bucket_heads = g_gfx_spatial_bucket_head_table_base;
    context->renderer_state = g_world_renderer_state;
    context->main_renderer_state = g_game_main_render_state_address;
    context->projected_vertices = g_world_projected_vertices;
    context->bucket_nodes = g_world_eight_byte_record_pool;
    context->textures = g_world_dword_pool1000;
    context->record_pool = g_world_record_pool_base;
    context->command_write_cursor = g_render_command_write_cursor;
    context->sine_table = g_world_sine_table_base;
    context->sine_table_offset900 = g_world_sine_table_offset900;
    context->memory_sample_frame = g_scene_memory_sample_frame;
    context->texture_detail_enabled = g_scene_texture_detail_enabled;
    context->spatial_cell_heads = g_world_spatial_cell_heads;
    context->spatial_grid_width = g_world_spatial_grid_width;
    context->spatial_grid_height = g_world_spatial_grid_height;
    context->spatial_free_list = g_world_spatial_free_list;
    context->spatial_object_pool = g_world_spatial_object_pool;
    context->spatial_free_cursor = g_world_spatial_free_cursor;
    context->spatial_width_units = g_world_spatial_width_units;
    context->spatial_height_units = g_world_spatial_height_units;
    context->transparent_overlay_table = g_world_transparent_overlay_table;
    context->color_blend_table = g_world_color_blend_table;
    context->overlay_table = g_race_world_render_data;
    context->object_filter = g_render_world_object_filter;
    context->scene_palette = g_world_scene_palette;
    ft_world_context_clear();
}

/** @brief Vide les globales du monde actif (voir world_context.h). */
void ft_world_context_clear(void)
{
    static const FtWorldContext empty = { 0 };
    FtWorldContext initial = empty;

    /* Monde vide : les valeurs des globales au lancement du jeu. */
    initial.memory_sample_frame = 1;
    ft_world_context_restore(&initial);
}

/** @brief Remet un monde rangé (voir world_context.h). */
void ft_world_context_restore(const FtWorldContext *context)
{
    g_world_owned_allocation_table = context->owned_allocation_table;
    g_world_owned_allocation_count = context->owned_allocation_count;
    memcpy(g_world_memory_region_descriptors, context->memory_region_descriptors,
           sizeof(g_world_memory_region_descriptors));
    g_world_memory_pool_descriptor_count = context->memory_pool_descriptor_count;
    g_world_dword_pool1500 = context->visible_objects;
    g_world_object_command_lists = context->object_command_lists;
    g_gfx_spatial_bucket_head_table_base = context->bucket_heads;
    g_world_renderer_state = context->renderer_state;
    g_game_main_render_state_address = context->main_renderer_state;
    g_world_projected_vertices = context->projected_vertices;
    g_world_eight_byte_record_pool = context->bucket_nodes;
    g_world_dword_pool1000 = context->textures;
    g_world_record_pool_base = context->record_pool;
    g_render_command_write_cursor = context->command_write_cursor;
    g_world_sine_table_base = context->sine_table;
    g_world_sine_table_offset900 = context->sine_table_offset900;
    g_scene_memory_sample_frame = context->memory_sample_frame;
    g_scene_texture_detail_enabled = context->texture_detail_enabled;
    g_world_spatial_cell_heads = context->spatial_cell_heads;
    g_world_spatial_grid_width = context->spatial_grid_width;
    g_world_spatial_grid_height = context->spatial_grid_height;
    g_world_spatial_free_list = context->spatial_free_list;
    g_world_spatial_object_pool = context->spatial_object_pool;
    g_world_spatial_free_cursor = context->spatial_free_cursor;
    g_world_spatial_width_units = context->spatial_width_units;
    g_world_spatial_height_units = context->spatial_height_units;
    g_world_transparent_overlay_table = context->transparent_overlay_table;
    g_world_color_blend_table = context->color_blend_table;
    g_race_world_render_data = context->overlay_table;
    g_render_world_object_filter = context->object_filter;
    g_world_scene_palette = context->scene_palette;
}

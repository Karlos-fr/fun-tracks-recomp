/* Audit 2026-10-17: reconstructed bodies 0x00412580-0x00412EF8 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Load, serialize and collect world geometry.
 * Canonical grouping 00412580..00412CB0; original object boundary unproven.
 */
#include "world/world_geometry_pipeline.h"
#include "game/math/fixed_point.h"

/* Origine : 0x0049379C g_FtLoadedSrfBuffer. */
uint8_t *g_track_loaded_srf_buffer = 0;
/* Origine : 0x004125B0 LoadSrfLevelData. */
/*
 * Loads an SRF file and turns its stored offsets back into pointers.
 * Parameters: file_name selects the SRF file; owner_base relocates the
 * owner of each 24-byte record. Returns 1 after relocation.
 */
int32_t ft_track_load_srf_level_data(const char *file_name, FtSpatialObject *owner_base)
{
    uint8_t *file_base;
    const int32_t *header;
    FtWorldGeometryState *state = &g_world_geometry_collection_state;
    int32_t record_count;
    int32_t list_a_count;
    int32_t list_b_count;
    int32_t index;

    file_base = ft_file_load_file_into_tracked_allocation(file_name);
    g_track_loaded_srf_buffer = file_base;

    header = (const int32_t *)file_base;
    state->view_width = header[0];
    state->view_height = header[1];
    state->cell_height = header[2];
    state->cell_width = header[3];
    state->column_count = header[4];
    state->row_count = header[5];
    record_count = header[6];
    list_a_count = header[7];
    list_b_count = header[8];

    /* Après les neuf mots d'en-tête : la grille, les bords, puis les deux listes de bords. */
    state->grid_allocation = (FtSpatialCell *)(header + 9);
    state->record_base = (FtSpatialBoundItem *)(state->grid_allocation + state->column_count * state->row_count);
    state->list_a_allocation = (FtSpatialBoundItem **)(state->record_base + record_count);
    state->list_b_allocation = state->list_a_allocation + list_a_count;

    /* Le fichier range des décalages dans ses champs de pointeur. Une liste vide garde un
     * décalage sans objet, jamais lu : elle n'est pas relogée. */
    for (index = 0; index < state->column_count * state->row_count; ++index) {
        if (state->grid_allocation[index].lower_count != 0) {
            FT_RELOCATE_POINTER(state->grid_allocation[index].lower_items, state->list_b_allocation);
        }
        if (state->grid_allocation[index].upper_count != 0) {
            FT_RELOCATE_POINTER(state->grid_allocation[index].upper_items, state->list_a_allocation);
        }
    }

    for (index = 0; index < record_count; ++index) {
        FT_RELOCATE_POINTER(state->record_base[index].owner, owner_base);
    }

    for (index = 0; index < list_a_count + list_b_count; ++index) {
        FT_RELOCATE_POINTER(state->list_a_allocation[index], state->record_base);
    }

    return 1;
}

/* Origine : 0x004126E0 ReleaseLoadedSrfBuffer. */
void ft_track_release_loaded_srf_buffer(void)
{
    if (g_track_loaded_srf_buffer != 0) {
        ft_platform_release_tracked_allocation(0, g_track_loaded_srf_buffer);
        g_track_loaded_srf_buffer = 0;
    }
}

/* Origine : 0x004C53A4 g_FtWorldGeometryCollectionState. */
FtWorldGeometryState g_world_geometry_collection_state;

/**
 * @file world_geometry_pipeline.c
 * @brief Chargement et libération de la grille SRF du circuit (0x00412580-0x00412EF8).
 */
#include "game/world/world_geometry_pipeline.h"
#include "game/math/fixed_point.h"

/* Origine : 0x004125B0 LoadSrfLevelData. */
/*
 * Charge un fichier SRF et le lit dans la grille du circuit (game/world/srf_file.c) ; chaque bord
 * est relié à son objet dans la réserve d'objets spatiaux owner_base. Rend 1, ou 0 si le fichier
 * manque ou est incohérent (l'original ne contrôlait rien).
 */
/**
 * @brief Charge un fichier SRF et le lit dans la grille du circuit (game/world/srf_file.c)
 *        (voir world_geometry_pipeline.h).
 */
int32_t ft_track_load_srf_level_data(const char *file_name, FtSpatialObject *owner_base)
{
    uint8_t *file_base;
    int32_t loaded;

    ft_srf_release(&g_world_geometry_collection_state);
    file_base = ft_file_load_file_into_tracked_allocation(file_name);
    if (file_base == 0) {
        return 0;
    }
    loaded = ft_srf_parse(file_base, ft_file_get_file_size_by_path(file_name),
                          &g_world_geometry_collection_state);
    ft_platform_release_tracked_allocation(0, file_base);
    if (loaded) {
        ft_srf_bind_owners(&g_world_geometry_collection_state, owner_base, sizeof(FtSpatialObject));
    }
    return loaded;
}

/* Origine : 0x004126E0 ReleaseLoadedSrfBuffer. */
/** Libère la grille SRF du circuit (fin de course). */
void ft_track_release_loaded_srf_buffer(void)
{
    ft_srf_release(&g_world_geometry_collection_state);
}

/* Origine : 0x004C53A4 g_FtWorldGeometryCollectionState. */
FtSrfLevel g_world_geometry_collection_state;

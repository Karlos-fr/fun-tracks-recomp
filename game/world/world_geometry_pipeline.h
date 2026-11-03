/**
 * @file world_geometry_pipeline.h
 * @brief Chargement des données SRF du circuit (grille des triangles qui sert à trouver le sol).
 */
#ifndef FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H
#define FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H

#include "game/base_types.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/file_utility.h"
#include "game/world/world.h"
#include "game/world/srf_file.h"
#include <stdlib.h>
#include <string.h>

/** Grille du circuit courant (0x004C53A4 dans l'original, 13 mots remplis par le chargeur SRF). */
extern FtSrfLevel g_world_geometry_collection_state;


/**
 * @brief Charge un fichier SRF et le lit dans la grille du circuit (game/world/srf_file.c) ; chaque bord est
 *        relié à son objet dans la réserve d'objets spatiaux.
 * @param file_name Chemin du jeu du fichier.
 * @param owner_base Réserve d'objets spatiaux.
 * @return 1, ou 0 si le fichier manque ou est incohérent (l'original ne contrôlait rien).
 */
int32_t ft_track_load_srf_level_data(const char *file_name, FtSpatialObject *owner_base);
/** Libère la grille SRF du circuit (fin de course). */
void ft_track_release_loaded_srf_buffer(void);

#endif /* FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H */

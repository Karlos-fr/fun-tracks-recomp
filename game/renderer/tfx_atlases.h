/**
 * @file tfx_atlases.h
 * @brief Recomp (docs/3DFX_PLAN.md, étapes 3 et 4) : images de l'édition 3dfx de 1997 (fichiers
 *        `.TFX`) chargées dans les pages de texture d'une course, comme le faisait `fun_3dfx.exe`.
 *
 * Origine : aucune ; ajout de la recomp, d'après le chargeur commun `0x00409CE0` et le chargement
 * d'un circuit `0x00413ED0` / `0x00415460` de `fun_3dfx.exe` (docs/analysis/3dfx/LINKS.md) :
 * - réglage EFFETS : les atlas d'effets (étincelles et repères, éclats, fumée, explosions) sont lus
 *   dans leurs `.TFX` (la fumée sombre aussi dans `SMOKE.TFX`), et leurs sprites sont déclarés au
 *   rendu avec le mélange du 3dfx (fumée et étincelles additives, fumée sombre assombrissante) ;
 * - réglage DÉCOR : les cases de 64 × 64 redessinées du `.TFX` d'un circuit remplacent leurs cases
 *   dans l'atlas du circuit (nuages, feuillage, eau, grilles, drapeaux).
 * Seulement avec le moteur 3D : le moteur logiciel et le harnais gardent les images de 1997.
 */
#ifndef FUNTRACKS_RENDERER_TFX_ATLASES_H
#define FUNTRACKS_RENDERER_TFX_ATLASES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Remplace les cases redessinées de l'atlas du circuit par celles de son `.TFX` (réglage
 *        DÉCOR), juste après la lecture de l'atlas.
 * @param texture_path Chemin de l'atlas du circuit lu (`LEVELS\<circuit>\<RÉGION>.TEX`).
 * @param atlas Atlas du circuit en mémoire.
 * @param atlas_bytes Taille de l'atlas.
 */
void ft_tfx_apply_track_supplement(const char *texture_path, uint8_t *atlas, size_t atlas_bytes);

/**
 * @brief Remplace les atlas d'effets par leurs `.TFX` et déclare leurs mélanges au rendu (réglage
 *        EFFETS), ou retire ces déclarations, une fois les pages de la course lues.
 * @param general_directory Dossier des atlas communs (`GENERAL\`).
 * @param atlases Adresses des pages de la course (g_race_level_texture_addresses) : 2 DIVSPR,
 *        3 LIGHT, 4 SMOKE, 5 fumée sombre, 6 BOOM, 7 EXSMOKE, 8 fin.
 */
void ft_tfx_apply_effect_atlases(const char *general_directory, uint8_t *const *atlases);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_RENDERER_TFX_ATLASES_H */

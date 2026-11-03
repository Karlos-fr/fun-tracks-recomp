/**
 * @file spatial_bounds.c
 * @brief Recherche des triangles sous un point par les bornes d'une cellule, à l'identique de
 * l'assembleur d'origine.
 *
 * Origine : FUN_WIN.EXE 0x004466A8-0x0044677A (world_spatial_non_fpo_helpers_asm.asm du decomp).
 * Vérifié contre l'assembleur d'origine par tests/units/spatial_bounds_test.c.
 */
#include "game/simulation/spatial_bounds.h"

/**
 * @brief Dit si la position reste entre les deux droites de la borne à la profondeur du point. Produits sur
 *        32 bits (IMUL à deux opérandes) décalés de 16 bits, comme l'original.
 * @param bound Borne.
 * @param offset Écart de profondeur du point.
 * @param position Position comparée.
 * @return Non nul si elle est entre les deux droites.
 */
static int is_position_inside(const FtSpatialBound *bound, int32_t offset, int32_t position)
{
    int32_t first = (int32_t)((uint32_t)offset * (uint32_t)bound->first_slope) >> 16;
    int32_t second = (int32_t)((uint32_t)offset * (uint32_t)bound->second_slope) >> 16;

    return (int32_t)((uint32_t)first + (uint32_t)bound->base_position) <= position &&
           (int32_t)((uint32_t)second + (uint32_t)bound->base_position) >= position;
}

/**
 * @brief Écrit le candidat d'une borne retenue.
 * @param bound Borne retenue.
 * @param out Place du candidat.
 * @return La place suivante.
 */
static FtSpatialHit *write_hit(const FtSpatialBound *bound, FtSpatialHit *out)
{
    out->owner = bound->owner;
    out->triplet = bound->owner->mesh_words + bound->triplet_index;
    return out + 1;
}

/**
 * @brief Candidats des bornes basses : start_depth ≤ z ≤ start_depth + span.
 * @param bounds Bornes de la cellule.
 * @param count Nombre de bornes.
 * @param depth Profondeur z du point.
 * @param position Position x du point.
 * @param out Premier candidat à écrire.
 * @return Fin des candidats écrits. Origine : 0x004466A8.
 */
FtSpatialHit *ft_sim_collect_lower_bound_hits(const FtSpatialBound *const *bounds, int count,
                                              int32_t depth, int32_t position, FtSpatialHit *out)
{
    int index;

    for (index = 0; index < count; ++index) {
        const FtSpatialBound *bound = bounds[index];
        int32_t end = (int32_t)((uint32_t)bound->start_depth + (uint32_t)(int32_t)bound->span);

        if (depth >= bound->start_depth && end >= depth &&
            is_position_inside(bound, (int32_t)((uint32_t)depth - (uint32_t)bound->start_depth), position)) {
            out = write_hit(bound, out);
        }
    }
    return out;
}

/**
 * @brief Candidats des bornes hautes : start_depth + span ≤ z ≤ start_depth.
 * @param bounds Bornes de la cellule.
 * @param count Nombre de bornes.
 * @param depth Profondeur z du point.
 * @param position Position x du point.
 * @param out Premier candidat à écrire.
 * @return Fin des candidats écrits. Origine : 0x00446711.
 */
FtSpatialHit *ft_sim_collect_upper_bound_hits(const FtSpatialBound *const *bounds, int count,
                                              int32_t depth, int32_t position, FtSpatialHit *out)
{
    int index;

    for (index = 0; index < count; ++index) {
        const FtSpatialBound *bound = bounds[index];
        int32_t end = (int32_t)((uint32_t)bound->start_depth + (uint32_t)(int32_t)bound->span);

        if (depth <= bound->start_depth && end <= depth &&
            is_position_inside(bound, (int32_t)((uint32_t)depth - (uint32_t)bound->start_depth), position)) {
            out = write_hit(bound, out);
        }
    }
    return out;
}

/**
 * @file spatial_bounds.h
 * @brief Recherche des triangles de piste sous un point, par les bornes d'une cellule de la grille.
 *
 * Origine : FUN_WIN.EXE 0x004466A8 et 0x00446711 (aides assembleur de BuildCarCollisionSpatialObject
 * 0x00412F00). Chaque cellule de la grille du monde tient deux listes de bornes : des bornes
 * basses et des bornes hautes. Une borne couvre, le long de la profondeur z, un intervalle qui
 * part de son départ ; sur cet intervalle, la position x du triangle est comprise entre deux
 * droites (pentes en virgule fixe 16 bits). Une borne qui encadre le point (x, z) donne un
 * candidat : son propriétaire (l'objet du monde) et l'adresse du triangle dans son maillage.
 */
#ifndef FT_SPATIAL_BOUNDS_H
#define FT_SPATIAL_BOUNDS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Début d'un objet du monde lu par la recherche : son maillage. */
typedef struct FtSpatialBoundOwner {
    int32_t record_id;         /**< Identifiant de l'objet (non lu ici). */
    const int32_t *mesh_words; /**< Maillage de l'objet, en mots de 32 bits. */
} FtSpatialBoundOwner;

/** Borne d'une cellule. */
typedef struct FtSpatialBound {
    int32_t base_position;    /**< Position x des deux droites au départ de la borne. */
    int32_t start_depth;      /**< Profondeur z du départ. */
    int32_t first_slope;      /**< Pente de la droite qui doit rester en deçà de x (16 bits de fraction). */
    int32_t second_slope;     /**< Pente de la droite qui doit rester au-delà de x. */
    int16_t span;             /**< Étendue le long de z (positive : bornes basses ; négative : hautes). */
    uint16_t triplet_index;   /**< Mot du maillage où commence le triangle. */
    const FtSpatialBoundOwner *owner; /**< Objet du monde propriétaire du triangle. */
} FtSpatialBound;

/** Candidat trouvé : objet et triangle. */
typedef struct FtSpatialHit {
    const FtSpatialBoundOwner *owner; /**< Objet du monde. */
    const int32_t *triplet;           /**< Triangle dans le maillage de l'objet. */
} FtSpatialHit;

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
                                              int32_t depth, int32_t position, FtSpatialHit *out);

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
                                              int32_t depth, int32_t position, FtSpatialHit *out);

#ifdef __cplusplus
}
#endif

#endif /* FT_SPATIAL_BOUNDS_H */

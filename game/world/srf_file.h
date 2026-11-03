/**
 * @file srf_file.h
 * @brief Fichier .SRF d'un circuit : grille des bords de triangles qui sert à trouver le sol.
 *
 * Disposition du fichier (entiers petit-boutistes) :
 * - en-tête de 9 mots : largeur et hauteur de vue, hauteur et largeur d'une cellule, colonnes,
 *   lignes, nombre de bords, longueurs des listes hautes puis basses ;
 * - une cellule par colonne et par ligne (12 octets) : décalage de sa liste basse dans la liste
 *   basse, décalage de sa liste haute dans la liste haute (en octets, 4 par entrée), nombre
 *   d'entrées hautes, nombre d'entrées basses (16 bits chacun) ;
 * - les bords (24 octets, voir FtSpatialBound) dont le dernier mot est le décalage de l'objet du
 *   monde propriétaire dans la réserve d'objets spatiaux, en octets de 42 par objet ;
 * - la liste haute puis la liste basse : décalages de bords, en octets de 24 par bord.
 * Le jeu de 1997 relogeait ces décalages en pointeurs de 32 bits dans le fichier chargé ; ici le
 * fichier est lu dans des tableaux à part, ce qui marche aussi en 64 bits.
 */
#ifndef FT_SRF_FILE_H
#define FT_SRF_FILE_H

#include <stddef.h>
#include <stdint.h>

#include "game/simulation/spatial_bounds.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Taille d'un objet spatial du monde dans les décalages du fichier (sa taille en 32 bits). */
#define FT_SRF_FILE_OWNER_SIZE 42

/** Cellule de la grille : ses bornes basses et hautes. */
typedef struct FtSpatialCell {
    const FtSpatialBound *const *lower_items; /**< Bornes basses (0 si aucune). */
    const FtSpatialBound *const *upper_items; /**< Bornes hautes (0 si aucune). */
    uint16_t upper_count;                     /**< Nombre de bornes hautes. */
    uint16_t lower_count;                     /**< Nombre de bornes basses. */
} FtSpatialCell;

/** Contenu lu d'un fichier .SRF. */
typedef struct FtSrfLevel {
    int32_t view_width;          /**< En-tête, mot 0. */
    int32_t view_height;         /**< En-tête, mot 1. */
    int32_t cell_height;         /**< Profondeur z d'une cellule. */
    int32_t cell_width;          /**< Largeur x d'une cellule. */
    int32_t column_count;        /**< Cellules par ligne. */
    int32_t row_count;           /**< Lignes de cellules. */
    int32_t bound_count;         /**< Nombre de bords. */
    int32_t upper_list_count;    /**< Entrées de la liste haute. */
    int32_t lower_list_count;    /**< Entrées de la liste basse. */
    FtSpatialCell *cells;        /**< column_count × row_count cellules, ligne par ligne. */
    FtSpatialBound *bounds;      /**< Les bords ; owner reste 0 tant que ft_srf_bind_owners n'est pas appelé. */
    uint32_t *owner_indices;     /**< Rang de l'objet propriétaire de chaque bord. */
    const FtSpatialBound **upper_list; /**< Liste haute. */
    const FtSpatialBound **lower_list; /**< Liste basse. */
} FtSrfLevel;

/**
 * @brief Lit un fichier .SRF chargé.
 * @param data Octets du fichier.
 * @param size Taille du fichier.
 * @param level Rempli ; ses tableaux sont alloués (ft_srf_release les libère).
 * @return 1 si le fichier est complet et cohérent, 0 sinon (level est alors vide).
 */
int ft_srf_parse(const void *data, size_t size, FtSrfLevel *level);

/**
 * @brief Relie chaque bord à son objet propriétaire : owner_base + rang × owner_stride.
 * @param level Fichier lu.
 * @param owner_base Premier objet de la réserve d'objets spatiaux.
 * @param owner_stride Taille d'un objet de la réserve dans ce programme.
 */
void ft_srf_bind_owners(FtSrfLevel *level, const void *owner_base, size_t owner_stride);

/**
 * @brief Libère les tableaux d'un fichier lu et remet la structure à zéro.
 * @param level Fichier lu.
 */
void ft_srf_release(FtSrfLevel *level);

#ifdef __cplusplus
}
#endif

#endif /* FT_SRF_FILE_H */

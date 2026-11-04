/**
 * @file ft_render_smooth_normals.h
 * @brief Normales lissées des maillages du jeu (réglages SURFACES LISSES et FORMES ARRONDIES) : pour chaque
 *        coin de face, la moyenne des faces qui touchent ce sommet sans faire avec la face un angle
 *        trop vif (une arête franche reste franche) ; et les sommets « libres », où toutes les faces
 *        voisines vont ensemble, seuls à pouvoir être bombés sans ouvrir de fente.
 *
 * Les sommets sont reconnus par leur position (un maillage du jeu répète souvent un sommet d'une face
 * à l'autre). Le rendu 3D l'applique à tout le circuit d'un coup, dans le repère du monde (les tronçons
 * sont des maillages étroits : presque tous leurs sommets sont au bord), sinon à un maillage seul.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_SMOOTH_NORMALS_H
#define FT_RENDER_SMOOTH_NORMALS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Une face triangulaire d'un maillage. */
typedef struct FtSmoothFace {
    int32_t corners[3][3]; /**< Position de chaque coin, en unités du jeu. */
    int is_used;           /**< Non nul pour une face tracée (sinon ignorée : indice de sommet faux). */
    int is_roundable;      /**< Non nul si la face peut être bombée (FORMES ARRONDIES). */
} FtSmoothFace;

/** Normales et sommets libres des coins d'une face. */
typedef struct FtSmoothCorners {
    float normals[3][3];   /**< Normale lissée de chaque coin (unitaire ; nulle pour une face ignorée). */
    unsigned char is_free[3]; /**< Non nul si le sommet du coin peut être bombé : toutes ses faces sont
                                   bombables et vont ensemble (aucune arête franche). */
} FtSmoothCorners;

/**
 * @brief Calcule les normales lissées et les sommets libres des faces d'un maillage.
 * @param faces Faces.
 * @param count Nombre de faces.
 * @param cosine Deux faces vont ensemble si le cosinus de l'angle de leurs normales atteint cette valeur
 *        (0,7071 : 45°) ; au-delà, l'arête est franche.
 * @param corners Reçoit, pour chaque face, ses coins (count places).
 * @return 1 en cas de succès, 0 si la mémoire manque (corners reçoit alors les normales des faces).
 */
int ft_render_smooth_normals(const FtSmoothFace *faces, int count, double cosine, FtSmoothCorners *corners);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_SMOOTH_NORMALS_H */

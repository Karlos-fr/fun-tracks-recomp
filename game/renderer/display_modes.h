#ifndef FUNTRACKS_DISPLAY_MODES_H
#define FUNTRACKS_DISPLAY_MODES_H

#include "game/base_types.h"

/* Recomp (étape 8.3) : une seule déclaration des trois modes d'affichage du jeu ; le code
 * importé en avait quatre vues (octets, mots, paires signées ou non). */

/** Largeur et hauteur d'un mode d'affichage, en pixels. */
typedef struct FtDisplayDimensions {
    int32_t width;
    int32_t height;
} FtDisplayDimensions;

/** Les trois modes : 320 × 200, 640 × 480, 800 × 600. Origine : 0x0047DC28. */
extern FtDisplayDimensions g_display_dimensions[3];

#endif

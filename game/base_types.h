/**
 * @file base_types.h
 * @brief Types de base du jeu (entiers de taille fixe, booléens).
 */
#ifndef FUNTRACKS_BASE_TYPES_H
#define FUNTRACKS_BASE_TYPES_H

#include <stddef.h>
/* Recomp (étape 8) : types entiers de <stdint.h> (MSVC 4.2 n'en avait pas ; le decomp les
 * définissait ici, int32_t en long, de même taille que int en 32 bits). */
#include <stdint.h>

/* Adresse rangée dans un mot de commande du rastériseur logiciel d'origine, qui n'existe qu'en
 * 32 bits (les listes de commandes ont des mots de 4 octets). */
#define FT_RASTER_WORD(address) ((uint32_t)(uintptr_t)(address))

/** Adresse arrondie au multiple de alignment (puissance de 2) supérieur ou égal. */
static __inline uint8_t *ft_align_address(uint8_t *address, uintptr_t alignment)
{
    return (uint8_t *)(((uintptr_t)address + alignment - 1u) & ~(alignment - 1u));
}

/* Champ de pointeur d'un fichier chargé qui contient un décalage depuis base : il devient l'adresse
 * base + décalage (champ de 4 octets du fichier, donc 32 bits seulement ; étape 8.4). */
#define FT_RELOCATE_POINTER(field, base) \
    ((field) = (void *)((uint8_t *)(base) + (uintptr_t)(field)))

typedef struct FtVec3d {
    double x;
    double y;
    double z;
} FtVec3d;


#endif /* FUNTRACKS_BASE_TYPES_H */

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

/**
 * @brief Adresse arrondie au multiple supérieur ou égal d'un alignement.
 * @param address Adresse.
 * @param alignment Alignement (puissance de 2).
 * @return L'adresse alignée.
 */
static __inline uint8_t *ft_align_address(uint8_t *address, uintptr_t alignment)
{
    return (uint8_t *)(((uintptr_t)address + alignment - 1u) & ~(alignment - 1u));
}

/* Contrôle à la compilation de la disposition d'une structure du jeu de 1997 : taille et décalages
 * d'origine, vrais en 32 bits. En 64 bits, les pointeurs passent à 8 octets et la disposition change ;
 * le code n'en dépend plus (accès par les champs), le contrôle ne s'applique donc qu'en 32 bits. */
#define FT_LAYOUT32_CHECK(name, condition) \
    typedef char name[(sizeof(void *) != 4 || (condition)) ? 1 : -1]

typedef struct FtVec3d {
    double x;
    double y;
    double z;
} FtVec3d;


#endif /* FUNTRACKS_BASE_TYPES_H */

#ifndef FUNTRACKS_BASE_TYPES_H
#define FUNTRACKS_BASE_TYPES_H

#include <stddef.h>
/* Recomp (étape 8) : types entiers de <stdint.h> (MSVC 4.2 n'en avait pas ; le decomp les
 * définissait ici, int32_t en long, de même taille que int en 32 bits). */
#include <stdint.h>

/*
 * FUN_WIN.EXE is a 32-bit x86 program. Keep on-disk / in-memory addresses
 * explicit instead of using host-sized pointers in evidence structures.
 */
typedef uint8_t *FtAddress32;
/* Adresse d'une routine (case de table d'appels) ; appelée après conversion vers son vrai type. */
typedef void (*FtCodePtr32)(void);

/*
 * Recomp (étape 8.3) : fichiers chargés en mémoire dont des champs passent d'un décalage (dans le
 * fichier) à une adresse (en mémoire) et inversement. Valable en 32 bits seulement : en 64 bits,
 * ces champs ne peuvent pas contenir une adresse (lecteurs explicites de l'étape 8.4).
 */
/* Adresse arrondie au multiple de alignment (puissance de 2) supérieur ou égal. */
/* Adresse rangée dans un mot de commande du rastériseur logiciel d'origine, qui n'existe qu'en
 * 32 bits (les listes de commandes ont des mots de 4 octets). */
#define FT_RASTER_WORD(address) ((uint32_t)(uintptr_t)(address))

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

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

static __inline FtAddress32 ft_align_address(FtAddress32 address, uintptr_t alignment)
{
    return (FtAddress32)(((uintptr_t)address + alignment - 1u) & ~(alignment - 1u));
}

static __inline void ft_relocate_address(FtAddress32 *field, FtAddress32 base)
{
    *field = base + (uintptr_t)*field;
}

static __inline void ft_unrelocate_address(FtAddress32 *field, FtAddress32 base)
{
    *field = (FtAddress32)(uintptr_t)(*field - base);
}

typedef struct FtVec3d {
    double x;
    double y;
    double z;
} FtVec3d;


#endif /* FUNTRACKS_BASE_TYPES_H */

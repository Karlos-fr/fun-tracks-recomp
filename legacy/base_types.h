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
typedef uint32_t FtAddress32;
typedef uint32_t FtCodePtr32;

typedef struct FtVec3d {
    double x;
    double y;
    double z;
} FtVec3d;


#endif /* FUNTRACKS_BASE_TYPES_H */

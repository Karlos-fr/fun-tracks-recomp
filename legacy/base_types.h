#ifndef FUNTRACKS_BASE_TYPES_H
#define FUNTRACKS_BASE_TYPES_H

#include <stddef.h>

typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed long int32_t;
typedef unsigned long uint32_t;
/* MSVC 4.2 ne fournissait pas uintptr_t ; les compilateurs récents le définissent dans
 * vcruntime.h (que le stddef.h de clang-cl n'inclut pas). */
#if !defined(_MSC_VER) || _MSC_VER < 1300
typedef unsigned long uintptr_t;
#else
#include <vcruntime.h>
#endif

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

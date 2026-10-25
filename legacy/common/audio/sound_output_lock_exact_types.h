#ifndef FT_00467640_TYPES_H
#define FT_00467640_TYPES_H
/* Matching-only 32-bit ABI view. Keep these declaration types AND order:
 * MSVC 4.2 uses them when assigning registers and scheduling memory reads.
 * GetCurrentPosition writes DWORD-sized bits; this executable subsequently
 * interprets its cursor storage with signed comparisons.
 */
#include <stddef.h>
typedef signed long FtI32;
typedef unsigned long FtU32;
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#else
#define FT_STDCALL __attribute__((stdcall))
#endif
typedef struct FtLockDSBuffer FtLockDSBuffer;
typedef struct FtLockDSVtable {
    FtU32 unused_00_0c[4];
    FtI32 (FT_STDCALL *get_position_10)(FtLockDSBuffer *, FtI32 *, FtI32 *);
    FtU32 unused_14_28[6];
    FtI32 (FT_STDCALL *lock_2c)(FtLockDSBuffer *, FtU32, FtU32, void **, FtU32 *, void **, FtU32 *, FtU32);
    FtI32 (FT_STDCALL *play_30)(FtLockDSBuffer *, FtU32, FtU32, FtU32);
    FtU32 unused_34_4c[7];
    FtI32 (FT_STDCALL *restore_50)(FtLockDSBuffer *);
} FtLockDSVtable;
struct FtLockDSBuffer { FtLockDSVtable *vtable; };
typedef struct FtSoundWriteRegions {
    void *region1;
    void *region2;
    FtU32 frames1;
    FtU32 frames2;
} FtSoundWriteRegions;
typedef char ft_i32_size[(sizeof(FtI32)==4) ? 1:-1];
typedef char ft_pointer_size[(sizeof(void*)==4) ? 1:-1];
typedef char ft_lock_offset[(offsetof(FtLockDSVtable,lock_2c)==0x2c) ? 1:-1];
typedef char ft_play_offset[(offsetof(FtLockDSVtable,play_30)==0x30) ? 1:-1];
typedef char ft_restore_offset[(offsetof(FtLockDSVtable,restore_50)==0x50) ? 1:-1];
typedef char ft_output_size[(sizeof(FtSoundWriteRegions)==16) ? 1:-1];
extern FtI32 g_FtLockPlaying;
extern FtI32 g_FtLockInitialized;
extern FtI32 g_FtLockLeadBytes;
extern FtI32 g_FtLockGuardEnd;
extern FtI32 g_FtLockWriteCursor;
extern void *g_FtLockRegion1;
extern void *g_FtLockRegion2;
extern FtI32 g_FtLockBufferSelector;
extern FtI32 g_FtLockResult;
extern FtI32 g_FtLockCapacityBytes;
extern FtI32 g_FtLockPlayCursor;
extern FtU32 g_FtLockBytes1;
extern FtU32 g_FtLockBytes2;
extern FtI32 g_FtLockBytesPerFrame; /* signed storage; unsigned division via FtU32 numerator */
extern FtI32 g_FtLockGuardStart;
extern FtU32 g_FtLockFrameCount;
extern FtLockDSBuffer *g_FtLockBuffer0;
extern FtSoundWriteRegions g_FtLockOutput;
extern FtLockDSBuffer *g_FtLockBuffer1;
#define FT_BUFFER_LOST ((FtI32)0x88780096UL)
extern FtSoundWriteRegions *ft_audio_lock_sound_output_regions(void);
#endif

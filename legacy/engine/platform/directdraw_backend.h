#ifndef FUNTRACKS_DIRECTDRAW_BACKEND_H
#define FUNTRACKS_DIRECTDRAW_BACKEND_H

#include <windows.h>
#include <ddraw.h>
#include "base_types.h"

#ifndef FT_STDCALL
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif
#endif

/* Existing partial DirectDraw layouts, preserved from the unit source. */
struct FtDirectDrawInitialPalette { PALETTEENTRY entries[256]; };

typedef struct FtDirectDrawDisplayRecordInit {
    int32_t active, restore_pending;
    uint32_t unknown_08[5];
    int32_t width, height, color_depth;
    uint32_t pool_kind;
    FtAddress32 surface;
} FtDirectDrawDisplayRecordInit;

typedef struct FtDirectDrawDisplayRecordReinit {
    int32_t active;
    int32_t restore_pending;
    uint32_t unknown_08[5];
    int32_t width;
    int32_t height;
    int32_t color_depth;
    uint32_t pool_kind;
    FtAddress32 surface;
} FtDirectDrawDisplayRecordReinit;

typedef int32_t (FT_STDCALL *FtIUnknownReleaseFnReinit)(FtAddress32 interface_ptr);

typedef int32_t (FT_STDCALL *FtSetDisplayModeFn)(FtAddress32,int32_t,int32_t,int32_t);

typedef int32_t (FT_STDCALL *FtCreateSurfaceFn)(FtAddress32,DDSURFACEDESC *,LPDIRECTDRAWSURFACE *,void *);

typedef int32_t (FT_STDCALL *FtCreatePaletteFn)(FtAddress32,uint32_t,PALETTEENTRY *,LPDIRECTDRAWPALETTE *,void *);

typedef int32_t (FT_STDCALL *FtSetPaletteFn)(FtAddress32,FtAddress32);

typedef int32_t (FT_STDCALL *FtIUnknownReleaseFnShutdown)(FtAddress32 interface_ptr);

typedef struct FtDirectDrawSurfaceRecordBlt {
    int32_t active;
    uint8_t unknown_04[0x28];
    FtAddress32 surface;
} FtDirectDrawSurfaceRecordBlt;

typedef struct FtRect32Blt {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} FtRect32Blt;

typedef int32_t (FT_STDCALL *FtDirectDrawBltFastMethodBlt)(
    FtAddress32 destination_surface,
    int32_t destination_x,
    int32_t destination_y,
    FtAddress32 source_surface,
    const FtRect32Blt *source_rect,
    uint32_t flags);

typedef struct FtDirectDrawSurfaceRecordClear {
    int32_t active;
    int32_t restore_pending;
    int32_t locked;
    int32_t lock_mode;
    FtAddress32 lock_address;
    FtAddress32 pixels;
    int32_t row_stride_dwords;
    int32_t width_dwords;
    int32_t height;
    uint8_t unknown_24[8];
    FtAddress32 surface;
} FtDirectDrawSurfaceRecordClear;

typedef struct FtDirectDrawSurfaceRecordFlip {
    int32_t active;
    uint8_t unknown_04[0x24];
    int32_t surface_group;
    FtAddress32 surface;
} FtDirectDrawSurfaceRecordFlip;

typedef int32_t (FT_STDCALL *FtDirectDrawGetCapsMethodFlip)(
    FtAddress32 surface,
    uint32_t *caps);

typedef int32_t (FT_STDCALL *FtDirectDrawFlipMethodFlip)(
    FtAddress32 surface,
    FtAddress32 target,
    uint32_t flags);

typedef struct FtDirectDrawSurfaceRecordLock {
    int32_t active;
    int32_t restore_pending;
    int32_t locked;
    int32_t lock_mode;
    FtAddress32 lock_address;
    FtAddress32 pixels;
    int32_t row_stride_dwords;
    int32_t width_dwords;
    int32_t height;
    uint8_t unknown_24[8];
    FtAddress32 surface;
} FtDirectDrawSurfaceRecordLock;

typedef struct FtDirectDrawSurfaceDescriptionLock {
    uint32_t size;
    uint8_t unknown_04[0x0C];
    int32_t pitch;
    uint8_t unknown_14[0x10];
    FtAddress32 pixels;
    uint8_t unknown_28[0x44];
} FtDirectDrawSurfaceDescriptionLock;

typedef int32_t (FT_STDCALL *FtDirectDrawSurfaceMethodLock)(
    FtAddress32 surface);

typedef int32_t (FT_STDCALL *FtDirectDrawSurfaceUnlockMethodLock)(
    FtAddress32 surface,
    void *unlock_argument);

typedef int32_t (FT_STDCALL *FtDirectDrawSurfaceLockMethodLock)(
    FtAddress32 surface,
    const void *rectangle,
    FtDirectDrawSurfaceDescriptionLock *description,
    uint32_t flags,
    FtAddress32 event_handle);

typedef struct FtDirectDrawSurfaceRecordUnlock {
    int32_t active;
    int32_t restore_pending;
    int32_t locked;
    int32_t lock_mode;
    uint8_t lock_state[0x1c];
    FtAddress32 surface;
} FtDirectDrawSurfaceRecordUnlock;

typedef int32_t (FT_STDCALL *FtDirectDrawSurfaceUnlockFnUnlock)(
    FtAddress32 surface,
    void *unlock_argument);

typedef int32_t (FT_STDCALL *FtDirectDrawPaletteSetEntriesFnUpload)(
    FtAddress32 palette,
    uint32_t flags,
    uint32_t first_entry,
    uint32_t entry_count,
    const uint8_t *entries);

typedef struct FtDirectDrawSurfaceRecordRestore {
    int32_t active;
    int32_t restore_pending;
    uint8_t unknown_08[0x24];
    FtAddress32 surface;
} FtDirectDrawSurfaceRecordRestore;

typedef int32_t (FT_STDCALL *FtDirectDrawSurfaceMethodRestore)(FtAddress32 surface);

extern int32_t g_FtFullscreenGraphicsModeEnabled;
extern FtAddress32 g_FtSoundWindow;
extern FtAddress32 g_FtApplicationInstanceHandle;
extern char g_FtApplicationWindowClassName[11];
extern char g_FtApplicationWindowTitle[11];
extern int32_t g_FtDesktopColorDepth;
extern int32_t g_FtGraphicsWidth;
extern int32_t g_FtGraphicsHeight;
extern int32_t g_FtGraphicsColorDepth;
extern int32_t g_FtGraphicsOptionByOffset4BA6E4;
extern FtAddress32 g_FtMainWindow;
extern FtAddress32 g_FtDirectDrawClipperInterface;
extern FtAddress32 g_FtDirectDrawInterface;
extern FtAddress32 g_FtDirectDrawPaletteInterface;
extern uint8_t g_FtGraphicsSurfaceStateByOffset50E688[1248];
extern uint8_t g_FtDirectDrawPaletteEntries[1024];
extern uint8_t g_FtDirectDrawDefaultPaletteEntries[1024];
extern FtCodePtr32 g_FtGraphicsBackendSlot00ByOffset;
extern FtCodePtr32 g_FtGraphicsBackendInitialize;
extern FtCodePtr32 g_FtGraphicsBackendSlot08ByOffset;
extern FtCodePtr32 g_FtGraphicsBackendSlot0CByOffset;
extern FtCodePtr32 g_FtGraphicsBackendSlot10ByOffset;
extern FtCodePtr32 g_FtGraphicsBackendDispatch14;
extern FtCodePtr32 g_FtGraphicsBackendSlot18ByOffset;
extern FtCodePtr32 g_FtGraphicsBackendSlot1CByOffset;
extern FtCodePtr32 g_FtGraphicsBackendSlot20ByOffset;
extern FtCodePtr32 g_FtGraphicsBackendSlot24ByOffset;
extern FtCodePtr32 g_FtGraphicsBackendSlot28ByOffset;
extern FtCodePtr32 g_FtGraphicsBackendSlot2CByOffset;
extern FtCodePtr32 g_FtGraphicsBackendPaletteOrUpload;
extern FtCodePtr32 g_FtGraphicsBackendRestoreSurfaces;
extern struct FtDirectDrawInitialPalette g_FtDirectDrawInitialPalette;

int32_t ft_platform_register_direct_draw_backend_callbacks(void);

int32_t ft_platform_direct_draw_backend_callback00(void);

int32_t ft_platform_direct_draw_backend_callback10(void);

int32_t ft_platform_direct_draw_backend_callback24(void);

int32_t ft_platform_initialize_direct_draw_display(void);

int32_t ft_platform_reinitialize_direct_draw_display_resources(void);

int32_t ft_platform_shutdown_direct_draw_interfaces(void);

int32_t ft_platform_blit_direct_draw_surface_record_fast(
    FtDirectDrawSurfaceRecordBlt *source,
    int32_t source_left,
    int32_t source_top,
    int32_t source_width,
    int32_t source_height,
    FtDirectDrawSurfaceRecordBlt *destination,
    int32_t destination_x,
    int32_t destination_y);

int32_t ft_platform_clear_direct_draw_surface_record(
    FtDirectDrawSurfaceRecordClear *record);

int32_t ft_platform_flip_primary_direct_draw_surface_to_back_buffer(
    FtDirectDrawSurfaceRecordFlip *record);

int32_t ft_platform_lock_direct_draw_surface_record(
    FtDirectDrawSurfaceRecordLock *record,
    int32_t lock_mode);

int32_t ft_platform_unlock_direct_draw_surface_record(
    FtDirectDrawSurfaceRecordUnlock *record);

int32_t ft_platform_upload_rgb_palette_to_direct_draw(const uint8_t *source_rgb);

int32_t ft_platform_restore_lost_direct_draw_surfaces(void);

extern int32_t ft_render_initialize_direct_draw_surface_record_pools(void);
int32_t ft_platform_copy_direct_draw_surface_pixels(
    unsigned char *source,
    int32_t source_pitch,
    int32_t source_x,
    int32_t source_y,
    int32_t width,
    int32_t height,
    FtDirectDrawSurfaceRecordLock *surface,
    int32_t destination_x,
    int32_t destination_y);

#endif /* FUNTRACKS_DIRECTDRAW_BACKEND_H */

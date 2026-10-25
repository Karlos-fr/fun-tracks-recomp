/* Audit 2026-10-17: reconstructed bodies 0x0045B7C0-0x0045C912 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include <windows.h>
#include <ddraw.h>
#include <string.h>
#include "tests/harness/ft_harness.h"

#include "platform/directdraw_backend.h"

/*
 * DirectDraw backend registration, lifecycle, surface operations, palette upload, and restore.
 *
 * Probable original compilation unit: 0x0045B7C0-0x0045C8C5
 * Compiler profile: MSVC 4.2 /O2
 */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


#define g_FtDirectDrawBackendSlot00 g_graphics_backend_slot00_by_offset
#define g_FtDirectDrawBackendInitialize g_graphics_backend_initialize
#define g_FtDirectDrawBackendReinitialize g_graphics_backend_slot08_by_offset
#define g_FtDirectDrawBackendShutdown g_graphics_backend_slot0c_by_offset
#define g_FtDirectDrawBackendSlot10 g_graphics_backend_slot10_by_offset
#define g_FtDirectDrawBackendBlitFast g_graphics_backend_dispatch14
#define g_FtDirectDrawBackendCopyPixels g_graphics_backend_slot18_by_offset
#define g_FtDirectDrawBackendClearSurface g_graphics_backend_slot1c_by_offset
#define g_FtDirectDrawBackendFlipSurface g_graphics_backend_slot20_by_offset
#define g_FtDirectDrawBackendSlot24 g_graphics_backend_slot24_by_offset
#define g_FtDirectDrawBackendLockSurface g_graphics_backend_slot28_by_offset
#define g_FtDirectDrawBackendUnlockSurface g_graphics_backend_slot2c_by_offset
#define g_FtDirectDrawBackendUploadPalette g_graphics_backend_palette_or_upload
#define g_FtDirectDrawBackendRestoreSurfaces g_graphics_backend_restore_surfaces


/* Source: src/platform/directdraw_backend_registration_exact.c */
/*
 * FUN TRACK - 0x0045B7C0
 * ft_platform_register_direct_draw_backend_callbacks
 *
 * Verified with MSVC 4.2 (CL 10.20.6166), /O2 /G5.
 * After resolving the 28 COFF relocations to their original FUN_WIN.EXE
 * addresses, the generated function is byte-identical: 146/146 bytes.
 * No inline assembly or machine-code patching is used.
 */


/* DirectDraw backend implementations.  Generic slot names are retained where
 * the routine's semantics are not yet established by the repository evidence.
 */

/* Backend dispatch table at 0x0050EB68..0x0050EB9C. */

/* Origine : 0x0045B7C0 RegisterDirectDrawBackendCallbacks. */
int32_t ft_platform_register_direct_draw_backend_callbacks(void)
{
    g_FtDirectDrawBackendSlot00 = (FtCodePtr32)ft_platform_direct_draw_backend_callback00;
    g_FtDirectDrawBackendInitialize = (FtCodePtr32)ft_platform_initialize_direct_draw_display;
    g_FtDirectDrawBackendReinitialize = (FtCodePtr32)ft_platform_reinitialize_direct_draw_display_resources;
    g_FtDirectDrawBackendShutdown = (FtCodePtr32)ft_platform_shutdown_direct_draw_interfaces;
    g_FtDirectDrawBackendSlot10 = (FtCodePtr32)ft_platform_direct_draw_backend_callback10;
    g_FtDirectDrawBackendBlitFast = (FtCodePtr32)ft_platform_blit_direct_draw_surface_record_fast;
    g_FtDirectDrawBackendCopyPixels = (FtCodePtr32)ft_platform_copy_direct_draw_surface_pixels;
    g_FtDirectDrawBackendClearSurface = (FtCodePtr32)ft_platform_clear_direct_draw_surface_record;
    g_FtDirectDrawBackendFlipSurface = (FtCodePtr32)ft_platform_flip_primary_direct_draw_surface_to_back_buffer;
    g_FtDirectDrawBackendSlot24 = (FtCodePtr32)ft_platform_direct_draw_backend_callback24;
    g_FtDirectDrawBackendLockSurface = (FtCodePtr32)ft_platform_lock_direct_draw_surface_record;
    g_FtDirectDrawBackendUnlockSurface = (FtCodePtr32)ft_platform_unlock_direct_draw_surface_record;
    g_FtDirectDrawBackendUploadPalette = (FtCodePtr32)ft_platform_upload_rgb_palette_to_direct_draw;
    g_FtDirectDrawBackendRestoreSurfaces = (FtCodePtr32)ft_platform_restore_lost_direct_draw_surfaces;
    return 1;
}


/* Source: src/platform/directdraw_callbacks.c */

/*
 * These tiny callbacks are wired by ft_platform_register_direct_draw_backend_callbacks
 * (0x0045B7C0).  Their semantics are not yet named beyond their dispatch-slot
 * positions; the return values below are directly proven by the original x86.
 */
/* Origine : 0x0045B860 DirectDrawBackendCallback00. */
int32_t ft_platform_direct_draw_backend_callback00(void)
{
    return 2;
}

/* Source: src/platform/directdraw_initialization.c */


/* The native COM lvalue retains the window/this loads after the flag branch.
 * A value cast hoists the interface read and changes the vtable register. */
#define FT_DDRAW (*(LPDIRECTDRAW *)&g_direct_draw_interface)
#define FT_DDRAW_WINDOW ((HWND)(uintptr_t)g_game_main_window)
#define FT_DDRAW_PRIMARY_RECORD ((FtDirectDrawDisplayRecordInit *)(void *)(g_FtGraphicsSurfaceStateByOffset50E688 + 240))
#define FT_DDRAW_BACK_RECORDS ((FtDirectDrawDisplayRecordInit *)(void *)g_FtGraphicsSurfaceStateByOffset50E688)
#define FT_DDRAW_PRIMARY ((LPDIRECTDRAWSURFACE)(uintptr_t)FT_DDRAW_PRIMARY_RECORD->surface)
#define FT_DDRAW_PALETTE ((LPDIRECTDRAWPALETTE)(uintptr_t)g_direct_draw_palette_interface)
#define FT_DDRAW_CLIPPER ((LPDIRECTDRAWCLIPPER)(uintptr_t)g_direct_draw_clipper_interface)

static __inline void MarkDirectDrawDisplayRecordInit(FtDirectDrawDisplayRecordInit *record)
{
    record->active=1;
    record->restore_pending=1;
    record->width=g_graphics_width;
    record->height=g_graphics_height;
    record->color_depth=g_graphics_color_depth;
}

/* Native lvalue views retain the repeated HWND/COM reads in this initializer.
 * Keep their scope here: changing the shared macros also changes the exact
 * reinitialization routine below (measured with MSVC 4.2). */
#undef FT_DDRAW_WINDOW
#undef FT_DDRAW_PRIMARY
#undef FT_DDRAW_PALETTE
#undef FT_DDRAW_CLIPPER
#define FT_DDRAW_WINDOW (*(HWND *)&g_game_main_window)
#define FT_DDRAW_PRIMARY (*(LPDIRECTDRAWSURFACE *)&FT_DDRAW_PRIMARY_RECORD->surface)
#define FT_DDRAW_PALETTE (*(LPDIRECTDRAWPALETTE *)&g_direct_draw_palette_interface)
#define FT_DDRAW_CLIPPER (*(LPDIRECTDRAWCLIPPER *)&g_direct_draw_clipper_interface)

/* Origine : 0x0045B870 InitializeDirectDrawDisplay. */
/* Create the window and DirectDraw primary/backbuffer surfaces and palette.
 * Parameters: none.
 * Returns: 0 on initialization failure, 1 on success; the observed clipper
 * failure also returns 1 before restore/show (see the branch below).
 */
int32_t __cdecl ft_platform_initialize_direct_draw_display(void)
{
    /* Local order and early index setup retain the measured MSVC allocation. */
    LPDIRECTDRAWSURFACE attached_surface;
    HDC desktop;
    RECT work_area;
    DDSURFACEDESC description;
    PALETTEENTRY *entry;
    DDSCAPS attached_caps;
    RECT rectangle;
    int32_t index;
    /* Separate calls retain the original zero-test and literal COM flags. */
    HRESULT cooperative_result;

    ft_render_initialize_direct_draw_surface_record_pools();
    g_game_main_window=(FtAddress32)(uintptr_t)CreateWindowExA(
        0x40000,g_application_window_class_name,g_application_window_title,
        0x80080000,0,0,GetSystemMetrics(0),GetSystemMetrics(1),
        NULL,NULL,(HINSTANCE)(uintptr_t)g_application_instance_handle,NULL);
    g_sound_window=g_game_main_window;
    if(g_game_main_window == 0) return 0;
    UpdateWindow(FT_DDRAW_WINDOW);
    SetFocus(FT_DDRAW_WINDOW);
    if(DirectDrawCreate(NULL,(LPDIRECTDRAW *)&g_direct_draw_interface,NULL)!=0) return 0;
    if (g_app_fullscreen_graphics_mode_enabled) {
        cooperative_result = IDirectDraw_SetCooperativeLevel(FT_DDRAW,FT_DDRAW_WINDOW,0x53);
    } else {
        cooperative_result = IDirectDraw_SetCooperativeLevel(FT_DDRAW,FT_DDRAW_WINDOW,8);
    }
    if (cooperative_result != 0) return 0;


    // W12 PHASE: window_geometry BEGIN
    if(g_app_fullscreen_graphics_mode_enabled) {
        if(IDirectDraw_SetDisplayMode(FT_DDRAW,g_graphics_width,g_graphics_height,g_graphics_color_depth)!=0) return 0;
    } else {
        LONG window_style;
        desktop=GetDC(NULL);
        g_platform_desktop_color_depth=GetDeviceCaps(desktop,12)*GetDeviceCaps(desktop,14);
        ReleaseDC(NULL,desktop);
        /* Keep the two style operations separate, as in the original. */
        window_style=GetWindowLongA(FT_DDRAW_WINDOW,-16);
        window_style &= 0x7fffffff;
        window_style |= 0xc60000;
        SetWindowLongA(FT_DDRAW_WINDOW,-16,window_style);
        SetRect(&rectangle,0,0,640,480);
        AdjustWindowRectEx(&rectangle,GetWindowLongA(FT_DDRAW_WINDOW,-16),
            GetMenu(FT_DDRAW_WINDOW)!=NULL,GetWindowLongA(FT_DDRAW_WINDOW,-20));
        SetWindowPos(FT_DDRAW_WINDOW,NULL,0,0,rectangle.right-rectangle.left,
            rectangle.bottom-rectangle.top,0x16);
        SetWindowPos(FT_DDRAW_WINDOW,(HWND)-2,0,0,0,0,0x13);
        SystemParametersInfoA(0x30,0,&work_area,0);
        GetWindowRect(FT_DDRAW_WINDOW,&rectangle);
        if(rectangle.left<work_area.left) rectangle.left=work_area.left;
        if(rectangle.top < work_area.top) rectangle.top=work_area.top;
        SetWindowPos(FT_DDRAW_WINDOW,NULL,rectangle.left,rectangle.top,0,0,0x15);
    }
    // W12 PHASE: window_geometry END

    memset(&description,0,sizeof(description));
    description.dwSize=108;
    // W12 PHASE: surfaces BEGIN
    if(g_app_fullscreen_graphics_mode_enabled) {
        description.dwFlags=0x21;
        description.dwBackBufferCount=g_FtGraphicsOptionByOffset4BA6E4;
        description.ddsCaps.dwCaps=0x218;
        if(IDirectDraw_CreateSurface(FT_DDRAW,&description,
            (LPDIRECTDRAWSURFACE *)&FT_DDRAW_PRIMARY_RECORD->surface,NULL)!=0) return 0;
        MarkDirectDrawDisplayRecordInit(FT_DDRAW_PRIMARY_RECORD);
        if(g_FtGraphicsOptionByOffset4BA6E4 >= 5) {
            MessageBoxA(FT_DDRAW_WINDOW,"The maximum amount of backbuffers is exceeded",NULL,0);
            return 0;
        }
        if(0 < g_FtGraphicsOptionByOffset4BA6E4) {
            attached_surface=FT_DDRAW_PRIMARY;
            index=0;
            attached_caps.dwCaps=4;
            do {
                if(index!=0) attached_caps.dwCaps=16;
                if(IDirectDrawSurface_GetAttachedSurface(attached_surface,&attached_caps,&attached_surface)!=0) {
                    MessageBoxA(FT_DDRAW_WINDOW,"Backbuffer couldn't be obtained",NULL,0);
                    return 0;
                }
                /* Indexing keeps MSVC's cursor on the surface member. */
                FT_DDRAW_BACK_RECORDS[index].surface=(FtAddress32)(uintptr_t)attached_surface;
                MarkDirectDrawDisplayRecordInit(&FT_DDRAW_BACK_RECORDS[index]);
                ++index;
            } while(index<g_FtGraphicsOptionByOffset4BA6E4);
        }
    } else {
        description.dwFlags=1;
        description.ddsCaps.dwCaps=0x200;
        if(IDirectDraw_CreateSurface(FT_DDRAW,&description,
            (LPDIRECTDRAWSURFACE *)&FT_DDRAW_PRIMARY_RECORD->surface,NULL)!=0) return 0;
        description.dwFlags=7;
        MarkDirectDrawDisplayRecordInit(FT_DDRAW_PRIMARY_RECORD);
        description.ddsCaps.dwCaps=0x40;
        description.dwWidth=640;
        description.dwHeight=480;
        if(5 <= g_FtGraphicsOptionByOffset4BA6E4) {
            MessageBoxA(FT_DDRAW_WINDOW,"The maximum amount of backbuffers is exceeded",NULL,0);
            return 0;
        }
        /* The original tests the count before initializing the index. */
        if (g_FtGraphicsOptionByOffset4BA6E4 > 0) {
            index=0;
            do {
                if(IDirectDraw_CreateSurface(FT_DDRAW,&description,(LPDIRECTDRAWSURFACE *)&FT_DDRAW_BACK_RECORDS[index].surface,NULL)!=0) return 0;
                MarkDirectDrawDisplayRecordInit(&FT_DDRAW_BACK_RECORDS[index]);
                ++index;
            } while(index < g_FtGraphicsOptionByOffset4BA6E4);
        }
        if(IDirectDraw_CreateClipper(FT_DDRAW,0,(LPDIRECTDRAWCLIPPER *)&g_direct_draw_clipper_interface,NULL)!=0) return 0;
        if(IDirectDrawClipper_SetHWnd(FT_DDRAW_CLIPPER,0,FT_DDRAW_WINDOW)!=0) return 0;
        /* Original 0045BE39: failure returns success before Restore/ShowWindow. */
        if(IDirectDrawSurface_SetClipper(FT_DDRAW_PRIMARY,FT_DDRAW_CLIPPER)!=0) return 1;
    }
    // W12 PHASE: surfaces END

    description.dwFlags=7;
    description.ddsCaps.dwCaps=0x40;
    // W12 PHASE: initial_palette BEGIN
    if(g_app_fullscreen_graphics_mode_enabled) {
        if(g_direct_draw_palette_interface) {
            IDirectDrawPalette_Release(FT_DDRAW_PALETTE);
            g_direct_draw_palette_interface=0;
        }
        g_direct_draw_initial_palette.entries[0].peRed=0;
        g_direct_draw_initial_palette.entries[0].peGreen=0;
        g_direct_draw_initial_palette.entries[0].peBlue=0;
        for(entry=g_direct_draw_initial_palette.entries + 1;
            entry<g_direct_draw_initial_palette.entries+256;++entry) {
            entry->peRed=255;
            entry->peGreen=255;
            entry->peBlue=255;
        }
        if(IDirectDraw_CreatePalette(FT_DDRAW,0x44,g_direct_draw_initial_palette.entries,
            (LPDIRECTDRAWPALETTE *)&g_direct_draw_palette_interface,NULL)!=0) return 0;
        if(IDirectDrawSurface_SetPalette(FT_DDRAW_PRIMARY,FT_DDRAW_PALETTE)!=0) return 0;
    }
    // W12 PHASE: initial_palette END
    ft_platform_restore_lost_direct_draw_surfaces();
    ShowWindow(FT_DDRAW_WINDOW,5);
    return 1;
}

#undef FT_DDRAW_WINDOW
#undef FT_DDRAW_PRIMARY
#undef FT_DDRAW_PALETTE
#undef FT_DDRAW_CLIPPER
#define FT_DDRAW_WINDOW ((HWND)(uintptr_t)g_game_main_window)
#define FT_DDRAW_PRIMARY ((LPDIRECTDRAWSURFACE)(uintptr_t)FT_DDRAW_PRIMARY_RECORD->surface)
#define FT_DDRAW_PALETTE ((LPDIRECTDRAWPALETTE)(uintptr_t)g_direct_draw_palette_interface)
#define FT_DDRAW_CLIPPER ((LPDIRECTDRAWCLIPPER)(uintptr_t)g_direct_draw_clipper_interface)


/* Source: src/platform/directdraw_display_reinitialize.c */


#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#else
#define FT_STDCALL
#endif


#define FT_DDRAW ((LPDIRECTDRAW)(uintptr_t)g_direct_draw_interface)
#define FT_DDRAW_WINDOW ((HWND)(uintptr_t)g_game_main_window)
#define FT_DDRAW_PRIMARY_RECORD ((FtDirectDrawDisplayRecordReinit *)(void *)(g_FtGraphicsSurfaceStateByOffset50E688 + 240))
#define FT_DDRAW_BACK_RECORDS ((FtDirectDrawDisplayRecordReinit *)(void *)g_FtGraphicsSurfaceStateByOffset50E688)
#define FT_DDRAW_SECOND_RECORDS ((FtDirectDrawDisplayRecordReinit *)(void *)(g_FtGraphicsSurfaceStateByOffset50E688 + 288))
#define FT_DDRAW_PRIMARY ((LPDIRECTDRAWSURFACE)(uintptr_t)FT_DDRAW_PRIMARY_RECORD->surface)
#define FT_DDRAW_PALETTE ((LPDIRECTDRAWPALETTE)(uintptr_t)g_direct_draw_palette_interface)
#define FT_PRIMARY_SURFACE_FIELD (FT_DDRAW_PRIMARY_RECORD->surface)
#define FT_SECOND_SURFACE_FIELDS ((FtAddress32 *)(void *)((g_FtGraphicsSurfaceStateByOffset50E688 + 288) + 0x2C))
#define FT_SECOND_SURFACE_FIELDS_END ((FtAddress32 *)(void *)((g_FtGraphicsSurfaceStateByOffset50E688 + 288) + 0x3EC))

static __inline void ReleaseComInterfaceReinit(FtAddress32 interface_ptr)
{
    (*(FtIUnknownReleaseFnReinit *)(uintptr_t)(
        *(FtAddress32 *)(uintptr_t)interface_ptr + 0x08u))(interface_ptr);
}

static __inline void MarkDirectDrawDisplayRecordReinit(FtDirectDrawDisplayRecordReinit *record)
{
    record->active = 1;
    record->restore_pending = 1;
    record->width = g_graphics_width;
    record->height = g_graphics_height;
    record->color_depth = g_graphics_color_depth;
}


/* Origine : 0x0045BEA0 ReinitializeDirectDrawDisplayResources. */
int32_t ft_platform_reinitialize_direct_draw_display_resources(void)
{
    LPDIRECTDRAWSURFACE attached_surface;
    DDSCAPS attached_caps;
    DDSURFACEDESC description;
    PALETTEENTRY *entry;
    FtAddress32 *surface_field;
    int32_t index;
    int32_t cooperative_flags;
    FtDirectDrawDisplayRecordReinit *record;

    surface_field = &FT_PRIMARY_SURFACE_FIELD;
    do {
        if (g_app_fullscreen_graphics_mode_enabled != 0 && *surface_field != 0u) {
            (*(FtIUnknownReleaseFnReinit *)(uintptr_t)(*(FtAddress32 *)(uintptr_t)(*surface_field) + 0x08u))(*surface_field);
            *surface_field = 0;
            *(int32_t *)((uint8_t *)surface_field - 0x2C) = 0;
        }
        surface_field = (FtAddress32 *)((uint8_t *)surface_field + 0x30);
    } while (surface_field < FT_SECOND_SURFACE_FIELDS);

    surface_field = FT_SECOND_SURFACE_FIELDS;
    do {
        if (*surface_field != 0u) {
            (*(FtIUnknownReleaseFnReinit *)(uintptr_t)(*(FtAddress32 *)(uintptr_t)(*surface_field) + 0x08u))(*surface_field);
            *surface_field = 0;
            *(int32_t *)((uint8_t *)surface_field - 0x2C) = 0;
        }
        surface_field = (FtAddress32 *)((uint8_t *)surface_field + 0x30);
    } while (surface_field < FT_SECOND_SURFACE_FIELDS_END);

    if (g_app_fullscreen_graphics_mode_enabled != 0 &&
        g_direct_draw_palette_interface != 0u) {
        ReleaseComInterfaceReinit(g_direct_draw_palette_interface);
        g_direct_draw_palette_interface = 0;
    }

    ft_render_initialize_direct_draw_surface_record_pools();

    if (g_app_fullscreen_graphics_mode_enabled != 0) {
        if ((*(FtSetDisplayModeFn *)(uintptr_t)(
                *(FtAddress32 *)(uintptr_t)g_direct_draw_interface + 0x54u))(
                g_direct_draw_interface,
                g_graphics_width,
                g_graphics_height,
                g_graphics_color_depth) != 0) {
            return 0;
        }
    }

    memset(&description, 0, sizeof(description));
    description.dwSize = sizeof(description);

    if (g_app_fullscreen_graphics_mode_enabled != 0) {
        description.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
        description.dwBackBufferCount = g_FtGraphicsOptionByOffset4BA6E4;
        description.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE |
            DDSCAPS_FLIP | DDSCAPS_COMPLEX;

        if ((*(FtCreateSurfaceFn *)(uintptr_t)(
                *(FtAddress32 *)(uintptr_t)g_direct_draw_interface + 0x18u))(
                g_direct_draw_interface,
                &description,
                (LPDIRECTDRAWSURFACE *)&FT_DDRAW_PRIMARY_RECORD->surface,
                NULL) != 0) {
            return 0;
        }

        MarkDirectDrawDisplayRecordReinit(FT_DDRAW_PRIMARY_RECORD);

        if (g_FtGraphicsOptionByOffset4BA6E4 >= 5) {
            MessageBoxA(
                FT_DDRAW_WINDOW,
                "The maximum amount of backbuffers is exceeded",
                NULL,
                0);
            return 0;
        }

        if (g_FtGraphicsOptionByOffset4BA6E4 > 0) {
            attached_surface = FT_DDRAW_PRIMARY;
            index = 0;
            attached_caps.dwCaps = DDSCAPS_BACKBUFFER;

            do {
                if (index != 0) {
                    attached_caps.dwCaps = 16;
                }

                if (IDirectDrawSurface_GetAttachedSurface(
                        attached_surface,
                        &attached_caps,
                        &attached_surface) != 0) {
                    MessageBoxA(
                        FT_DDRAW_WINDOW,
                        "Backbuffer couldn't be obtained",
                        NULL,
                        0);
                    return 0;
                }

                FT_DDRAW_BACK_RECORDS[index].surface =
                    (FtAddress32)(uintptr_t)attached_surface;
                FT_DDRAW_BACK_RECORDS[index].active = 1;
                FT_DDRAW_BACK_RECORDS[index].restore_pending = 1;
                FT_DDRAW_BACK_RECORDS[index].width = g_graphics_width;
                FT_DDRAW_BACK_RECORDS[index].height = g_graphics_height;
                FT_DDRAW_BACK_RECORDS[index].color_depth = g_graphics_color_depth;
                ++index;
            } while (g_FtGraphicsOptionByOffset4BA6E4 > index);
        }
    }

    description.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    description.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;

    if (g_app_fullscreen_graphics_mode_enabled != 0) {
        if (g_direct_draw_palette_interface != 0u) {
            ReleaseComInterfaceReinit(g_direct_draw_palette_interface);
            g_direct_draw_palette_interface = 0;
        }

        g_direct_draw_default_palette_entries[0] = 0;
        g_direct_draw_default_palette_entries[1] = 0;
        g_direct_draw_default_palette_entries[2] = 0;

        entry = (PALETTEENTRY *)(void *)(g_direct_draw_default_palette_entries + 4);
        do {
            entry->peRed = 255;
            entry->peGreen = 255;
            entry->peBlue = 255;
            ++entry;
        } while ((uint8_t *)entry <
            g_direct_draw_default_palette_entries + 1024);

        if ((*(FtCreatePaletteFn *)(uintptr_t)(
                *(FtAddress32 *)(uintptr_t)g_direct_draw_interface + 0x14u))(
                g_direct_draw_interface,
                DDPCAPS_8BIT | DDPCAPS_ALLOW256,
                (PALETTEENTRY *)g_direct_draw_default_palette_entries,
                (LPDIRECTDRAWPALETTE *)&g_direct_draw_palette_interface,
                NULL) != 0) {
            return 0;
        }

        if ((*(FtSetPaletteFn *)(uintptr_t)(
                *(FtAddress32 *)(uintptr_t)FT_DDRAW_PRIMARY + 0x7Cu))(
                (FtAddress32)(uintptr_t)FT_DDRAW_PRIMARY,
                g_direct_draw_palette_interface) != 0) {
            return 0;
        }
    }

    ft_platform_restore_lost_direct_draw_surfaces();
    ShowWindow(FT_DDRAW_WINDOW, 5);
    return 1;
}


/* Source: src/platform/directdraw_shutdown.c */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


#define FT_FULLSCREEN_GRAPHICS_MODE g_app_fullscreen_graphics_mode_enabled
#define FT_DIRECTDRAW_CLIPPER g_direct_draw_clipper_interface
#define FT_DIRECTDRAW_INTERFACE g_direct_draw_interface
#define FT_FIRST_SURFACE_FIELDS \
    ((FtAddress32 *)(void *)(g_FtGraphicsSurfaceStateByOffset50E688 + 0x2C))
#define FT_PRIMARY_SURFACE_FIELD \
    (*(FtAddress32 *)(void *)((g_FtGraphicsSurfaceStateByOffset50E688 + 240) + 0x2C))
#define FT_SECOND_SURFACE_FIELDS \
    ((FtAddress32 *)(void *)( \
        (g_FtGraphicsSurfaceStateByOffset50E688 + 288) + 0x2C))
#define FT_SECOND_SURFACE_FIELDS_END \
    ((FtAddress32 *)(void *)( \
        (g_FtGraphicsSurfaceStateByOffset50E688 + 288) + 0x3EC))
#define FT_DIRECTDRAW_PALETTE g_direct_draw_palette_interface

static __inline void ReleaseComInterfaceShutdown(FtAddress32 interface_ptr)
{
    (*(FtIUnknownReleaseFnShutdown *)(uintptr_t)(
        *(FtAddress32 *)(uintptr_t)interface_ptr + 0x08u))(interface_ptr);
}

/* Origine : 0x0045C190 ShutdownDirectDrawInterfaces. */
int32_t ft_platform_shutdown_direct_draw_interfaces(void)
{
    FtAddress32 *surface_field;
    FtAddress32 interface_ptr;

    if (FT_FULLSCREEN_GRAPHICS_MODE == 0 && FT_DIRECTDRAW_CLIPPER != 0u) {
        ReleaseComInterfaceShutdown(FT_DIRECTDRAW_CLIPPER);
    }

    surface_field = &FT_PRIMARY_SURFACE_FIELD;
    do {
        if (FT_FULLSCREEN_GRAPHICS_MODE == 0 && *surface_field != 0u) {
            ReleaseComInterfaceShutdown(*surface_field);
            *surface_field = 0;
            *(int32_t *)((uint8_t *)surface_field - 0x2C) = 0;
        }
        surface_field = (FtAddress32 *)((uint8_t *)surface_field + 0x30);
    } while (surface_field < FT_SECOND_SURFACE_FIELDS);

    surface_field = FT_FIRST_SURFACE_FIELDS;
    do {
        if (FT_FULLSCREEN_GRAPHICS_MODE == 0 && *surface_field != 0u) {
            ReleaseComInterfaceShutdown(*surface_field);
            *surface_field = 0;
            *(int32_t *)((uint8_t *)surface_field - 0x2C) = 0;
        }
        surface_field = (FtAddress32 *)((uint8_t *)surface_field + 0x30);
    } while (surface_field < &FT_PRIMARY_SURFACE_FIELD);

    surface_field = FT_SECOND_SURFACE_FIELDS;
    do {
        if (*surface_field != 0u) {
            ReleaseComInterfaceShutdown(*surface_field);
            *surface_field = 0;
            *(int32_t *)((uint8_t *)surface_field - 0x2C) = 0;
        }
        surface_field = (FtAddress32 *)((uint8_t *)surface_field + 0x30);
    } while (surface_field < FT_SECOND_SURFACE_FIELDS_END);

    if (FT_FULLSCREEN_GRAPHICS_MODE != 0 && FT_DIRECTDRAW_PALETTE != 0u) {
        interface_ptr = FT_DIRECTDRAW_PALETTE;
        ReleaseComInterfaceShutdown(interface_ptr);
        FT_DIRECTDRAW_PALETTE = 0;
    }

    if (FT_DIRECTDRAW_INTERFACE != 0u) {
        interface_ptr = FT_DIRECTDRAW_INTERFACE;
        ReleaseComInterfaceShutdown(interface_ptr);
        FT_DIRECTDRAW_INTERFACE = 0;
    }

    return 1;
}


/* Source: src/platform/directdraw_blt_fast.c */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


/* Origine : 0x0045C280 DirectDrawBackendCallback10. */
int32_t ft_platform_direct_draw_backend_callback10(void)
{
    return 2;
}

/* Origine : 0x0045C290 BlitDirectDrawSurfaceRecordFast. */
int32_t ft_platform_blit_direct_draw_surface_record_fast(
    FtDirectDrawSurfaceRecordBlt *source,
    int32_t source_left,
    int32_t source_top,
    int32_t source_width,
    int32_t source_height,
    FtDirectDrawSurfaceRecordBlt *destination,
    int32_t destination_x,
    int32_t destination_y)
{
    FtRect32Blt source_rect;
    FtAddress32 destination_surface;

    if (source->active == 0 || destination->active == 0) {
        return 0;
    }

    source_rect.left = source_left;
    source_rect.top = source_top;
    source_rect.right = source_left + source_width;
    source_rect.bottom = source_top + source_height;

    destination_surface = destination->surface;
    return (*(FtDirectDrawBltFastMethodBlt *)(uintptr_t)(
        *(FtAddress32 *)(uintptr_t)destination_surface + 0x1Cu))(
            destination_surface,
            destination_x,
            destination_y,
            source->surface,
            &source_rect,
            0x10u) == 0;
}

/* Origine : 0x0045C300 CopyDirectDrawSurfacePixels. */
/* Copy a block of 8-bit pixels from memory into a DirectDraw surface record,
 * locking it for writing and restoring its lock mode on return.
 * Parameters: source buffer and its pitch, source x/y, width/height, the
 * surface record, destination x/y. Returns 1, or 0 when a lock fails.
 * The copies are __asm blocks (REP MOVS): MSVC 4.2 gives the original body
 * and, like the original, no FPO record. Rows whose width is a multiple of
 * 160 dwords-aligned bytes are copied 160 bytes at a time after touching
 * the source lines. */
int32_t ft_platform_copy_direct_draw_surface_pixels(
    unsigned char *source,
    int32_t source_pitch,
    int32_t source_x,
    int32_t source_y,
    int32_t width,
    int32_t height,
    FtDirectDrawSurfaceRecordLock *surface,
    int32_t destination_x,
    int32_t destination_y)
{
    unsigned char *source_row;
    int32_t saved_lock_mode;
    unsigned char *copy_destination;
    unsigned char *copy_source;
    int32_t destination_pitch;
    int32_t tail_bytes;
    int32_t head_bytes;
    int32_t middle_dwords;
    int32_t rows;
    int32_t destination_skip;
    int32_t source_skip;
    int32_t blocks;
    unsigned char *destination_row;
    int32_t row_count;

    /* Harnais (étape 2) : chaque image copiée vers l'écran entre dans la trace. */
    if (ft_harness_is_active())
        ft_harness_capture_frame(source + source_y * source_pitch + source_x, source_pitch,
                                 width, height);

    if (surface->active == 0) {
        return 0;
    }
    saved_lock_mode = surface->lock_mode;
    if (saved_lock_mode == 0) {
        if (!ft_platform_lock_direct_draw_surface_record(surface, 3)) {
            return 0;
        }
    } else if (saved_lock_mode == 1) {
        if (!ft_platform_unlock_direct_draw_surface_record((FtDirectDrawSurfaceRecordUnlock *)surface)) {
            return 0;
        }
        if (!ft_platform_lock_direct_draw_surface_record(surface, 3)) {
            return 0;
        }
    }

    source_row = source + source_y * source_pitch + source_x;
    destination_pitch = surface->row_stride_dwords;
    destination_row = (unsigned char *)(uintptr_t)(
        destination_pitch * destination_y + surface->pixels) + destination_x;
    if (((uintptr_t)source_row & 3) == 0 && (source_pitch & 3) == 0
            && width % 160 == 0) {
        copy_source = source_row;
        copy_destination = destination_row;
        rows = height;
        destination_skip = destination_pitch - width;
        source_skip = source_pitch - width;
        blocks = width / 160;
        __asm {
            push eax
            push ebx
            push ecx
            push edx
            push esi
            push edi
            mov esi, copy_source
            mov edi, copy_destination
        next_row:
            mov edx, blocks
        next_block:
            mov eax, dword ptr [esi]
            mov ebx, dword ptr [esi + 20h]
            mov ecx, dword ptr [esi + 40h]
            mov eax, dword ptr [esi + 60h]
            mov ebx, dword ptr [esi + 80h]
            mov ecx, 28h
            rep movs dword ptr [edi], dword ptr [esi]
            dec edx
            jne next_block
            add esi, source_skip
            add edi, destination_skip
            dec rows
            jne next_row
            pop edi
            pop esi
            pop edx
            pop ecx
            pop ebx
            pop eax
        }
    } else {
        head_bytes = -(int32_t)(uintptr_t)destination_row & 3;
        tail_bytes = (int32_t)(uintptr_t)(destination_row + width) & 3;
        middle_dwords = (width - tail_bytes - head_bytes) / 4;
        for (row_count = height; row_count > 0; row_count--) {
            copy_destination = destination_row;
            copy_source = source_row;
            __asm {
                cld
                mov esi, copy_source
                mov edi, copy_destination
                mov ecx, head_bytes
                rep movs byte ptr [edi], byte ptr [esi]
                mov ecx, middle_dwords
                rep movs dword ptr [edi], dword ptr [esi]
                mov ecx, tail_bytes
                rep movs byte ptr [edi], byte ptr [esi]
            }
            destination_row += destination_pitch;
            source_row += source_pitch;
        }
    }

    if (surface->lock_mode != saved_lock_mode) {
        if (saved_lock_mode == 0) {
            if (!ft_platform_unlock_direct_draw_surface_record((FtDirectDrawSurfaceRecordUnlock *)surface)) {
                return 0;
            }
        } else {
            if (!ft_platform_unlock_direct_draw_surface_record((FtDirectDrawSurfaceRecordUnlock *)surface)) {
                return 0;
            }
            if (!ft_platform_lock_direct_draw_surface_record(surface, saved_lock_mode)) {
                return 0;
            }
        }
    }
    return 1;
}


/* Source: src/platform/directdraw_surface_clear.c */


/* Origine : 0x0045C500 ClearDirectDrawSurfaceRecord. */
int32_t ft_platform_clear_direct_draw_surface_record(
    FtDirectDrawSurfaceRecordClear *record)
{
    int32_t original_lock_mode;
    int32_t column;
    int32_t row;
    int32_t *pixels;

    if (record->active == 0) {
        return 0;
    }

    original_lock_mode = record->lock_mode;
    if (original_lock_mode == 0) {
        if (ft_platform_lock_direct_draw_surface_record(
                    (FtDirectDrawSurfaceRecordLock *)record, 3) == 0) {
            return 0;
        }
    } else if (original_lock_mode == 1) {
        if (ft_platform_unlock_direct_draw_surface_record(
                    (FtDirectDrawSurfaceRecordUnlock *)record) == 0) {
            return 0;
        }
        if (ft_platform_lock_direct_draw_surface_record(
                    (FtDirectDrawSurfaceRecordLock *)record, 3) == 0) {
            return 0;
        }
    }

    pixels = (int32_t *)(uintptr_t)record->pixels;
    row = 0;
    while (row < record->height) {
        column = 0;
        while (column < record->width_dwords) {
            pixels[row * record->row_stride_dwords + column] = 0;
            ++column;
        }
        ++row;
    }

    if (record->lock_mode != original_lock_mode) {
        if (original_lock_mode == 0) {
            if (ft_platform_unlock_direct_draw_surface_record(
                    (FtDirectDrawSurfaceRecordUnlock *)record) == 0) {
                return 0;
            }
        } else {
            if (ft_platform_unlock_direct_draw_surface_record(
                    (FtDirectDrawSurfaceRecordUnlock *)record) == 0) {
                return 0;
            }
            if (ft_platform_lock_direct_draw_surface_record(
                    (FtDirectDrawSurfaceRecordLock *)record, original_lock_mode) == 0) {
                return 0;
            }
        }
    }
    return 1;
}


/* Source: src/platform/directdraw_surface_flip.c */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


/* Origine : 0x0045C5E0 FlipPrimaryDirectDrawSurfaceToBackBuffer. */
int32_t ft_platform_flip_primary_direct_draw_surface_to_back_buffer(
    FtDirectDrawSurfaceRecordFlip *record)
{
    uint32_t caps;
    FtAddress32 surface;
    int32_t result;

    if (record->surface_group != 1) {
        return 0;
    }
    if (record->active == 0) {
        return 0;
    }

    surface = record->surface;
    (*(FtDirectDrawGetCapsMethodFlip *)(uintptr_t)(
        *(FtAddress32 *)(uintptr_t)surface + 0x38u))(surface, &caps);
    if ((caps & 0x10u) == 0) {
        return 0;
    }

    do {
        surface = record->surface;
        result = (*(FtDirectDrawFlipMethodFlip *)(uintptr_t)(
            *(FtAddress32 *)(uintptr_t)
                *(FtAddress32 *)(
                    (g_FtGraphicsSurfaceStateByOffset50E688 + 240) + 0x2C) +
                0x2Cu))(
                *(FtAddress32 *)(
                    (g_FtGraphicsSurfaceStateByOffset50E688 + 240) + 0x2C),
                surface,
                0);
    } while (result == (int32_t)0x8876021Cu);

    return result == 0;
}


/* Source: src/platform/directdraw_surface_lock.c */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


/* Origine : 0x0045C650 DirectDrawBackendCallback24. */
int32_t ft_platform_direct_draw_backend_callback24(void)
{
    return 2;
}


/* Origine : 0x0045C660 LockDirectDrawSurfaceRecord. */
int32_t ft_platform_lock_direct_draw_surface_record(
    FtDirectDrawSurfaceRecordLock *record,
    int32_t lock_mode)
{
    FtDirectDrawSurfaceDescriptionLock description;
    FtAddress32 *surface_address;
    FtAddress32 surface;
    int32_t result;

    if (record->active == 0) {
        return 0;
    }

    if (record->locked == 1) {
        if (record->lock_mode == lock_mode) {
            return 1;
        }
        surface_address = &record->surface;
        if ((*(FtDirectDrawSurfaceUnlockMethodLock *)(uintptr_t)(
                *(FtAddress32 *)(uintptr_t)*surface_address + 0x80u))(
                *surface_address, surface_address) != 0) {
            return 0;
        }
        record->lock_mode = 0;
    }

    surface = record->surface;
    result = (*(FtDirectDrawSurfaceMethodLock *)(uintptr_t)(
        *(FtAddress32 *)(uintptr_t)surface + 0x60u))(surface);
    if (result == (int32_t)0x887601C2u) {
        surface = record->surface;
        (*(FtDirectDrawSurfaceMethodLock *)(uintptr_t)(
            *(FtAddress32 *)(uintptr_t)surface + 0x6Cu))(surface);
        record->restore_pending = 1;
    }

    description.size = sizeof(description);
    if (lock_mode == 1) {
        surface = record->surface;
        result = (*(FtDirectDrawSurfaceLockMethodLock *)(uintptr_t)(
            *(FtAddress32 *)(uintptr_t)surface + 0x64u))(
                surface, 0, &description, 0x11u, 0);
        record->lock_address = description.pixels;
        record->pixels = 0;
    } else if (lock_mode == 2) {
        surface = record->surface;
        result = (*(FtDirectDrawSurfaceLockMethodLock *)(uintptr_t)(
            *(FtAddress32 *)(uintptr_t)surface + 0x64u))(
                surface, 0, &description, 0x01u, 0);
        record->lock_address = description.pixels;
        record->pixels = description.pixels;
    } else if (lock_mode == 3) {
        surface = record->surface;
        result = (*(FtDirectDrawSurfaceLockMethodLock *)(uintptr_t)(
            *(FtAddress32 *)(uintptr_t)surface + 0x64u))(
                surface, 0, &description, 0x21u, 0);
        record->lock_address = 0;
        record->pixels = description.pixels;
    } else {
        return 0;
    }

    if (result != 0) {
        record->lock_address = 0;
        record->pixels = 0;
        record->locked = 0;
        return 0;
    }

    record->lock_mode = lock_mode;
    record->row_stride_dwords = description.pitch;
    record->locked = 1;
    return 1;
}


/* Source: src/platform/directdraw_surface_unlock.c */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


/* Origine : 0x0045C7B0 UnlockDirectDrawSurfaceRecord. */
int32_t ft_platform_unlock_direct_draw_surface_record(
    FtDirectDrawSurfaceRecordUnlock *record)
{
    if (record->active == 0) {
        return 0;
    }
    if (record->locked == 0) {
        return 1;
    }

    if ((*(FtDirectDrawSurfaceUnlockFnUnlock *)(uintptr_t)(
            *(FtAddress32 *)(uintptr_t)record->surface + 0x80u))(
            record->surface, &record->surface) != 0) {
        return 0;
    }

    record->locked = 0;
    record->lock_mode = 0;
    return 1;
}


/* Source: src/platform/directdraw_palette_upload.c */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


#define FT_DIRECTDRAW_PALETTE g_direct_draw_palette_interface
#define FT_DIRECTDRAW_PALETTE_ENTRIES g_direct_draw_palette_entries

/* Origine : 0x0045C800 UploadRgbPaletteToDirectDraw. */
int32_t ft_platform_upload_rgb_palette_to_direct_draw(const uint8_t *source_rgb)
{
    /* Measured CU order: keep ECX source and EAX destination. */
    uint8_t *destination;
    const uint8_t *source;

    /* Harnais (étape 2) : palette retenue pour la trace et les images. */
    if (ft_harness_is_active())
        ft_harness_record_palette(source_rgb);

    if (FT_DIRECTDRAW_PALETTE == 0u) {
        return 0;
    }

    source = source_rgb;
    destination = FT_DIRECTDRAW_PALETTE_ENTRIES;
    do {
        destination[0] = source[0];
        source += 3;
        destination += 4;
        destination[-3] = source[-2];
        destination[-2] = source[-1];
    } while (destination < FT_DIRECTDRAW_PALETTE_ENTRIES + 1024);

    return (*(FtDirectDrawPaletteSetEntriesFnUpload *)(uintptr_t)(
        *(FtAddress32 *)(uintptr_t)FT_DIRECTDRAW_PALETTE + 0x18u))(
            FT_DIRECTDRAW_PALETTE,
            0u,
            0u,
            256u,
            FT_DIRECTDRAW_PALETTE_ENTRIES) == 0;
}


/* Source: src/platform/directdraw_surface_restore.c */

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif


/* Origine : 0x0045C860 RestoreLostDirectDrawSurfaces. */
/* Restore lost surfaces in the primary record and the two surface banks.
 * Parameters: none.
 * Returns: 1 when none was lost, 0 when a restoration was attempted.
 */
int32_t ft_platform_restore_lost_direct_draw_surfaces(void)
{
    FtAddress32        *surface_field;
    LPDIRECTDRAWSURFACE  surface;
    int                 restored_count;

    restored_count = 0;
    if (((FtDirectDrawSurfaceRecordRestore *)
            (g_FtGraphicsSurfaceStateByOffset50E688 + 240))->active == 1)
            {
        surface = (LPDIRECTDRAWSURFACE)((FtDirectDrawSurfaceRecordRestore *)
            (g_FtGraphicsSurfaceStateByOffset50E688 + 240))->surface;
        if (surface->lpVtbl->IsLost(surface) ==
                DDERR_SURFACELOST)
                {
            surface = (LPDIRECTDRAWSURFACE)((FtDirectDrawSurfaceRecordRestore *)
                (g_FtGraphicsSurfaceStateByOffset50E688 + 240))->surface;
            restored_count = 1;
            surface->lpVtbl->Restore(surface);
            ((FtDirectDrawSurfaceRecordRestore *)
                (g_FtGraphicsSurfaceStateByOffset50E688 + 240))->restore_pending =
                    1;
        }
    }

    surface_field = (FtAddress32 *)(
        g_FtGraphicsSurfaceStateByOffset50E688 + 0x2C);
    do
    {
        if (*(int32_t *)((uint8_t *)surface_field - 0x2C) == 1)
        {
            surface = (LPDIRECTDRAWSURFACE)*surface_field;
            if (surface->lpVtbl->IsLost(surface) ==
                    DDERR_SURFACELOST)
                    {
                surface = (LPDIRECTDRAWSURFACE)*surface_field;
                ++restored_count;
                surface->lpVtbl->Restore(surface);
                *(int32_t *)((uint8_t *)surface_field - 0x28) = 1;
            }
        }
        surface_field = (FtAddress32 *)((uint8_t *)surface_field + 0x30);
    } while ((uint8_t *)surface_field <
             (g_FtGraphicsSurfaceStateByOffset50E688 + 240) + 0x2C);

    surface_field = (FtAddress32 *)(
        (g_FtGraphicsSurfaceStateByOffset50E688 + 288) + 0x2C);
    do
    {
        if (*(int32_t *)((uint8_t *)surface_field - 0x2C) == 1)
        {
            surface = (LPDIRECTDRAWSURFACE)*surface_field;
            if (surface->lpVtbl->IsLost(surface) ==
                    DDERR_SURFACELOST)
                    {
                surface = (LPDIRECTDRAWSURFACE)*surface_field;
                ++restored_count;
                surface->lpVtbl->Restore(surface);
                *(int32_t *)((uint8_t *)surface_field - 0x28) = 1;
            }
        }
        surface_field = (FtAddress32 *)((uint8_t *)surface_field + 0x30);
    } while ((uint8_t *)surface_field <
             (g_FtGraphicsSurfaceStateByOffset50E688 + 288) + 0x3EC);

    if (restored_count > 0)
    {
        return 0;
    }
    return 1;
}


/* Owned DirectDraw storage: initialized words, then uninitialized blocks
 * (COMMON symbols, gathered by LINK in .bss). */

/* Origine : 0x004BAC84 g_FtDirectDrawClipperInterface. */
FtAddress32 g_direct_draw_clipper_interface = 0;
/* Origine : 0x004BAC88 g_FtDesktopColorDepth. */
int32_t g_platform_desktop_color_depth=8;
/* The two MessageBoxA texts follow as pooled string literals of this object:
 * 0x004BAC8C and 0x004BACAC (string_literals in the unit manifest). */

/* Origine : 0x00512048 g_FtDirectDrawInitialPalette. */
struct FtDirectDrawInitialPalette g_direct_draw_initial_palette;

/* Origine : 0x00512448 g_FtDirectDrawPaletteInterface. */
FtAddress32 g_direct_draw_palette_interface;

/* Origine : 0x00512450 g_FtDirectDrawPaletteEntries. */
uint8_t g_direct_draw_palette_entries[1024];
/* Origine : 0x00512850 g_FtDirectDrawDefaultPaletteEntries. */
uint8_t g_direct_draw_default_palette_entries[1024];
/* Origine : 0x00512C50 g_FtDirectDrawInterface. */
FtAddress32 g_direct_draw_interface;


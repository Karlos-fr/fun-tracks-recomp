/*
 * Front-end menu resources and state initialization (0x00403E50-0x004042E2).
 *
 * Original file proven by its constant pool, 0x00479130 (0.0), a value the
 * preceding and the next files keep in their own copies.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include <string.h>

/* Compiled as C++ for operator new and delete (0x004695E0, 0x004695F0,
 * called by the original routines); every name keeps C linkage. */
extern "C" {

#include "renderer/initialize_menu_resources_and_state.h"
#include "renderer/update_frontend_sequence_frame.h"
#include "renderer/configure_current_display_mode.h"

/* Field accessors over the observed data blocks. */
#define FT_LONG_IN(block, offset) (*(long *)(void *)((block) + (offset)))
#define FT_ADDRESS_IN(block, offset) (*(FtAddress32 *)(void *)((block) + (offset)))
#define FT_DOUBLE_IN(block, offset) (*(double *)(void *)((block) + (offset)))

#define FT_FRONTEND_TIMER_C FT_DOUBLE_IN(g_FtObservedAbsoluteData_004BE5A8, 0)

/* Menu resource state. */
#define FT_MENU_FILE_WRITTEN (*(long *)(g_FtObservedAbsoluteData_004BE820 + 0x8))
#define FT_MENU_ALLOC_I FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE820, 0)
#define FT_MENU_FRAME_COUNT (*(long *)g_FtObservedAbsoluteData_004BE72C)
#define FT_MENU_SELECTED_TRACK (*(long *)g_FtObservedAbsoluteData_004BE634)
#define FT_MENU_FIELD_004BE608 FT_LONG_IN(g_FtObservedAbsoluteData_004BE5F4, 20)
#define FT_MENU_RESULT (*(long *)(g_FtObservedAbsoluteData_004BE594 + 0xc))
#define FT_MENU_COUNTER_A FT_LONG_IN(g_FtObservedAbsoluteData_004BE594, 0)
#define FT_MENU_COUNTER_B FT_LONG_IN(g_FtObservedAbsoluteData_004BE594, 4)
#define FT_MENU_COUNTER_C FT_LONG_IN(g_FtObservedAbsoluteData_004BE594, 8)
#define FT_MENU_ALLOC_B FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE578, 8)
#define FT_MENU_ALLOC_D FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE614, 0)
#define FT_MENU_PALETTE_DEST FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE720, 0)
#define FT_MENU_FLASH_COUNTER FT_LONG_IN(g_FtObservedAbsoluteData_004BE720, 4)
#define FT_MENU_SOUND_A FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8B0, 0)
#define FT_MENU_SOUND_B FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8B0, 4)
#define FT_MENU_SOUND_BUFFER FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8B0, 8)
#define FT_MENU_CD_STATE (*(long *)(g_FtObservedAbsoluteData_004BE8B0 + 0xc))
#define FT_MENU_ALLOC_E FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE844, 8)
#define FT_MENU_ALLOC_F FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BEB48, 0)
#define FT_MENU_ALLOC_G FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BF550, 16)
#define FT_MENU_FIELD_004BF554 (*(long *)(g_FtObservedAbsoluteData_004BF550 + 0x4))
#define FT_MENU_FIELD_004BF55C (*(long *)(g_FtObservedAbsoluteData_004BF550 + 0xc))
#define FT_MENU_FIELD_004BF564 (*(long *)(g_FtObservedAbsoluteData_004BF550 + 0x14))
#define FT_MENU_FIELD_004BE848 (*(long *)(g_FtObservedAbsoluteData_004BE844 + 0x4))
#define FT_MENU_RESOURCE_WIDTH FT_LONG_IN((g_menu_resource_descriptor + 4), 0)
#define FT_MENU_RESOURCE_HEIGHT FT_LONG_IN((g_menu_resource_descriptor + 4), 4)
#define FT_MENU_RESOURCE_SOURCE FT_LONG_IN((g_menu_resource_descriptor + 16), 0)
#define FT_MENU_RESOURCE_DEPTH FT_LONG_IN((g_menu_resource_descriptor + 16), 4)
#define FT_MENU_RESOURCE_X FT_LONG_IN((g_menu_resource_descriptor + 16), 8)
#define FT_MENU_RESOURCE_Y FT_LONG_IN((g_menu_resource_descriptor + 16), 12)
#define FT_MENU_FIELD_004BF550 FT_LONG_IN(g_FtObservedAbsoluteData_004BF550, 0)
#define FT_MENU_FIELD_004BF558 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BF550, 8)
#define FT_MENU_ALLOC_H FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8A8, 0)
#define FT_MENU_RENDER_HANDLE_004BE800 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE800, 0)
/* Five renderer handles at 004BE618, released by ft_gfx_shutdown_game_runtime_resources. */
#define FT_MENU_RENDER_HANDLES ((long *)(void *)(g_FtObservedAbsoluteData_004BE614 + 4))
#define FT_MENU_BLOCK_004BE6D8_FIELD_00 FT_LONG_IN(g_FtObservedAbsoluteData_004BE6D8, 0)
#define FT_MENU_BLOCK_004BE878_FIELD_04 FT_LONG_IN(g_FtObservedAbsoluteData_004BE878, 4)
#define FT_MENU_FIELD_004BE5FC FT_LONG_IN(g_FtObservedAbsoluteData_004BE5F4, 8)
#define FT_MENU_FIELD_004BE58C g_FtCheatStateDirtyFlagByOffset4BE58C
#define FT_MENU_FIELD_004BE5E0 FT_LONG_IN(g_FtObservedAbsoluteData_004BE5E0, 0)
#define FT_MENU_FIELD_004BE5E4 FT_LONG_IN(g_FtObservedAbsoluteData_004BE5E0, 4)
#define FT_MENU_FIELD_004BE5E8 FT_LONG_IN(g_FtObservedAbsoluteData_004BE5E0, 8)
#define FT_MENU_FIELD_004BE5EC FT_LONG_IN(g_FtObservedAbsoluteData_004BE5E0, 12)
#define FT_MENU_FIELD_004BE588 FT_LONG_IN(g_FtObservedAbsoluteData_004BE578, 16)
#define FT_MENU_FIELD_004BE830 FT_LONG_IN(g_FtObservedAbsoluteData_004BE830, 0)
#define FT_MENU_FIELD_004BE834 FT_LONG_IN(g_FtObservedAbsoluteData_004BE830, 4)
#define FT_MENU_FIELD_004BE838 FT_LONG_IN(g_FtObservedAbsoluteData_004BE830, 8)
#define FT_MENU_FIELD_004BE83C FT_LONG_IN(g_FtObservedAbsoluteData_004BE830, 12)

/* Origine : 0x00403E50 InitializeMenuResourcesAndState. */
/*
 * Allocates and loads front-end menu resources, seeds the global menu state
 * block and creates the renderer resources used by the opening menu screens.
 *
 * Parameters: none.
 * Returns: 1 after initialization completes.
 */
long ft_gfx_initialize_menu_resources_and_state(void)
{
    long index;
    long row_offset;
    long resource_height;
    long column_offset;
    FtAddress32 *sprite_cursor;
    FtAddress32 allocation;
    uint8_t *parameter_record;

    index = 0;
    FT_MENU_FILE_WRITTEN = index;
    FT_MENU_FRAME_COUNT = index;
    FT_FRONTEND_TIMER_C = 0.0;
    (*(FtLongPairPartial *)&g_FtInputRateAField4BE8C0).low = index;
    (*(FtLongPairPartial *)&g_FtInputRateAField4BE8C0).high = index;
    (*(FtLongPairPartial *)&g_FtInputRateBField4BE8A0).low = index;
    FT_MENU_SELECTED_TRACK = index;
    FT_MENU_RESULT = 1;
    (*(FtLongPairPartial *)&g_FtInputRateBField4BE8A0).high = index;

    g_game_active_palette_buffer_address =
        (FtAddress32)(unsigned long)operator new(768);
    FT_MENU_ALLOC_B =
        (FtAddress32)(unsigned long)operator new(768);
    FT_MENU_PALETTE_DEST =
        (FtAddress32)(unsigned long)operator new(768);
    g_software_render_shared_workspace =
        (FtAddress32)(unsigned long)operator new(64321);
    FT_MENU_SOUND_BUFFER =
        (FtAddress32)(unsigned long)operator new(64321);

    for (index = 0; index < 768; ++index) {
        ((unsigned char *)(unsigned long)g_game_active_palette_buffer_address)[index] = 0;
    }

    for (index = 0; index < 768; ++index) {
        ((unsigned char *)(unsigned long)FT_MENU_ALLOC_B)[index] = 255;
    }

    allocation = (FtAddress32)(unsigned long)operator new(768);
    FT_MENU_ALLOC_D = allocation;
    ft_file_read_exact_file_slice_at_offset(g_FtString0047E938, (void *)(unsigned long)allocation, 768, 8);

    allocation = (FtAddress32)(unsigned long)operator new(124806);
    FT_MENU_ALLOC_E = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(79695);
    FT_MENU_ALLOC_I = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(9861);
    FT_MENU_ALLOC_F = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(18870);
    FT_MENU_ALLOC_G = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(38796);
    FT_MENU_ALLOC_H = allocation;

    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\bilar.pic", (void *)(unsigned long)FT_MENU_ALLOC_E, 124806, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\trk_spr.pic", (void *)(unsigned long)FT_MENU_ALLOC_I, 79695, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\ign_logo.pic", (void *)(unsigned long)FT_MENU_ALLOC_F, 9861, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\car_sel.pic", (void *)(unsigned long)FT_MENU_ALLOC_G, 18870, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\flaggor.pic", (void *)(unsigned long)FT_MENU_ALLOC_H, 38796, 846);

    ft_render_restore_graphics_surfaces();
    ft_app_initialize_track_label_record_banks();

    index = 0;
    FT_LONG_IN(g_FtObservedAbsoluteData_004BE844, 12) = index;
    FT_LONG_IN(g_FtObservedAbsoluteData_004BE560, 0) = index;
    FT_LONG_IN(g_FtObservedAbsoluteData_004BE844, 16) = index;
    FT_LONG_IN(g_FtObservedAbsoluteData_004BE560, 4) = index;
    FT_MENU_COUNTER_B = index;
    FT_MENU_COUNTER_C = index;
    FT_LONG_IN(g_FtObservedAbsoluteData_004BE560, 12) = index;
    FT_MENU_FIELD_004BE608 = index;
    FT_LONG_IN(g_FtObservedAbsoluteData_004BE62C, 0) = -99;
    FT_MENU_CD_STATE = -99;
    FT_MENU_SOUND_A = index;
    FT_MENU_SOUND_B = index;
    FT_MENU_FIELD_004BF564 = index;
    FT_MENU_FIELD_004BE848 = index;
    FT_MENU_FIELD_004BF554 = index;
    FT_MENU_FIELD_004BF55C = index;
    g_FtCheatSelectionRefreshFlagByOffset4BE728 = index;
    FT_MENU_FLASH_COUNTER = index;

    parameter_record = g_menu_resource_descriptor;
    /* This assignment order preserves MSVC 4.2's descriptor scheduling. */
    resource_height = 58;
    FT_MENU_FIELD_004BF550 = 1;
    FT_MENU_RESOURCE_WIDTH = 215;
    FT_MENU_RESOURCE_DEPTH = 256;
    FT_MENU_RESOURCE_HEIGHT = resource_height;
    FT_MENU_RESOURCE_X = index;
    FT_MENU_RESOURCE_Y = index;
    FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + 34638;
    FT_MENU_FIELD_004BF558 = ft_render_manage_software_resource_handle((FtAddress32)(uintptr_t)parameter_record, 0);

    FT_MENU_RESOURCE_WIDTH = 253;
    FT_MENU_RESOURCE_HEIGHT = 58;
    FT_MENU_RESOURCE_DEPTH = 256;
    FT_MENU_RESOURCE_X = 32384;
    FT_MENU_RESOURCE_Y = 7424;
    FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + 64334;
    FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE820, 4) = ft_render_manage_software_resource_handle((FtAddress32)(uintptr_t)parameter_record, 0);

    FT_MENU_RESOURCE_WIDTH = 126;
    FT_MENU_RESOURCE_HEIGHT = 106;
    FT_MENU_RESOURCE_DEPTH = 256;
    FT_MENU_RESOURCE_X = 16128;
    FT_MENU_RESOURCE_Y = 13568;
    FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + 79182;
    FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE844, 0) = ft_render_manage_software_resource_handle((FtAddress32)(uintptr_t)parameter_record, 0);

    /* Twelve handles occupy consecutive DWORD slots, independent of image rows. */
    sprite_cursor = (FtAddress32 *)(void *)g_FtOpaqueZeroFillRegion_004BE7D0;
    row_offset = 0;
    do {
        column_offset = row_offset;
        resource_height = 4;
        do {
            FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + column_offset + 846;
            FT_MENU_RESOURCE_WIDTH = 51;
            FT_MENU_RESOURCE_HEIGHT = 44;
            FT_MENU_RESOURCE_DEPTH = 256;
            FT_MENU_RESOURCE_X = 6400;
            FT_MENU_RESOURCE_Y = 5632;
            *sprite_cursor++ = ft_render_manage_software_resource_handle((FtAddress32)(uintptr_t)parameter_record, 0);
            column_offset += 51;
        } while (--resource_height != 0);
        row_offset += 11264;
    } while (row_offset < 33792);

    FT_MENU_RESOURCE_WIDTH = 255;
    FT_MENU_RESOURCE_DEPTH = 255;
    FT_MENU_RESOURCE_X = 0;
    FT_MENU_RESOURCE_Y = 0;
    FT_MENU_RESOURCE_HEIGHT = 74;
    FT_MENU_RESOURCE_SOURCE = FT_MENU_ALLOC_G;
    FT_MENU_RENDER_HANDLE_004BE800 = ft_render_manage_software_resource_handle((FtAddress32)(uintptr_t)parameter_record, 0);

    /* MSVC 4.2 unrolls this five-handle loop into one absolute store and an
       EAX-based run that the scheduler interleaves with the stores below. */
    for (index = 0; index < 5; ++index) {
        FT_MENU_RENDER_HANDLES[index] = 0;
    }
    FT_MENU_BLOCK_004BE6D8_FIELD_00 = 0;
    FT_MENU_BLOCK_004BE878_FIELD_04 = 0;
    FT_MENU_FIELD_004BE5FC = 0;
    /* Volatile views keep 004BE58C and the 004BE5E0 pairs in source order;
       plain stores let /G5 sink the immediate store to the end of the block. */
    (*(long *)&FT_MENU_FIELD_004BE58C) = 1;
    (*(long *)&FT_MENU_FIELD_004BE5E0) = 0;
    (*(long *)&FT_MENU_FIELD_004BE5E4) = 0;
    (*(long *)&FT_MENU_FIELD_004BE5E8) = 0;
    (*(long *)&FT_MENU_FIELD_004BE5EC) = 0;
    FT_MENU_COUNTER_A = -1;
    FT_MENU_FIELD_004BE588 = -1;
    FT_MENU_FIELD_004BE830 = 0;
    FT_MENU_FIELD_004BE834 = 0;
    FT_MENU_FIELD_004BE838 = 0;
    FT_MENU_FIELD_004BE83C = 0;

    ft_gfx_update_and_read_clamped_application_time_delta();
    return 1;
}

} /* extern "C" */

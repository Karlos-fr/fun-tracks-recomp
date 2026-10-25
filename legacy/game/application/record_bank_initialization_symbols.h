#ifndef FUNTRACKS_RECORD_BANK_INITIALIZATION_SYMBOLS_H
#define FUNTRACKS_RECORD_BANK_INITIALIZATION_SYMBOLS_H

#include "record_bank_initialization.h"
#include "settings/game_settings.h"

/* Names of the record bank fields, read in the data that holds them. */

typedef struct FtDisplayDimensionPair { unsigned long width; unsigned long height; } FtDisplayDimensionPair;
/* Call addresses and stack arguments checked against the original ASM. */
extern void ft_app_initialize_input_defaults(void);
extern long ft_file_check_readable_file(const char *file_name);
extern long ft_file_read_exact_file_slice_at_offset(
    const char *file_name, void *destination, unsigned long byte_count, long offset);
extern long ft_app_initialize_renderer_interaction_state(void);


#define g_FtTrackLabelBank5InitializedGroups g_FtObservedDataBlock_00404A40_004BFB18[0]
#define g_FtTrackLabelBank0InitializedGroups g_FtObservedDataBlock_00404A40_004BFB18[4]
#define g_FtTrackLabelBank1InitializedGroups g_FtObservedDataBlock_00404A40_004BFB18[8]
#define g_FtTrackLabelBank2InitializedGroups g_FtObservedDataBlock_00404A40_004BFB18[12]
#define g_FtTrackLabelBank3InitializedGroups g_FtObservedDataBlock_00404A40_004BFB18[16]
#define g_FtTrackLabelBank4InitializedGroups g_FtObservedDataBlock_00404A40_004BFB18[20]
#define g_FtMoosejawFallAbbreviationLabel g_FtObservedDataBlock_00404A40_0047DFA0[0]
#define g_FtGoldRushLabel g_FtObservedDataBlock_00404A40_0047DFA0[1]
#define g_FtSnakeIslandLabel g_FtObservedDataBlock_00404A40_0047DFA0[2]
#define g_FtLostRuinsLabel g_FtObservedDataBlock_00404A40_0047DFA0[3]
#define g_FtYodelPeaksLabel g_FtObservedDataBlock_00404A40_0047DFA0[4]
#define g_FtCapeThorLabel g_FtObservedDataBlock_00404A40_0047DFA0[5]
#define g_FtTokyoBulletLabel g_FtObservedDataBlock_00404A40_0047DFA0[6]
#define g_FtMoosejawFallsLabel g_FtObservedDataBlock_00404A40_0047DFA0[7]
#define g_display_dimensions ((FtDisplayDimensionPair *)g_display_dimensions)
#define g_FtInitialMenuObjectTable ((unsigned long *)g_FtObservedDataBlock_00404A40_004BE768)
#define g_FtDefaultConfigurationWords ((unsigned long *)g_app_default_configuration_word_storage)
#define g_FtConfigurationWords ((unsigned long *)&g_settings_menu.track_records[0].race.names[0][0])
#define g_FtRendererSharedState (*(unsigned long *)&g_FtSoundQueueEnabledByOffset4BE874)
#define g_FtRendererDefaultObject g_FtRendererDefaultEntryByOffset4C50D8
#define g_FtRendererTransitionCallbacks (*(unsigned long *)&g_FtObservedDataBlock_00404A40_004C50DC)
#define g_FtRendererAuxiliaryTable (*(unsigned long *)g_FtObservedDataBlock_00404A40_004C50E4)
#define g_FtRendererObjectTable (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004C50E4 + 4))
#define g_FtRendererTransitionTable (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004C50E4 + 8))
#define g_FtRendererTransitionCount (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004C50E4 + 12))
#define g_FtRendererSharedStatePointer (*(unsigned long *)&g_FtSoundQueueEnabledByOffset4C50F4)
#define g_FtRendererFontTable (*(unsigned long *)g_FtObservedDataBlock_00404A40_004C50F8)
#define g_FtRendererViewScale (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004C50F8 + 4))
#define g_FtRendererScaleCoordinates (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004C50F8 + 8))
#define g_FtRendererPreserveEntrySelection (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004C50F8 + 12))
#define g_FtRendererDisplayWidth (*(unsigned long *)g_FtObservedDataBlock_00404A40_004C50D0)
#define g_FtRendererDisplayHeight (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004C50D0 + 4))
#define g_FtDisplayModeIndex (*(unsigned long *)&g_FtDisplayModeIndexByOffset4BE730)
#define g_FtMenuObjectBank0 (*(unsigned long *)g_FtObservedDataBlock_00404A40_004BEB20)
#define g_FtMenuObjectBank1 (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BEB20 + 4))
#define g_FtMenuObjectBank2 (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BEB20 + 8))
#define g_FtMenuObjectBank3 (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BEB20 + 12))
#define g_FtMenuObjectBank4 (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BEB20 + 16))
#define g_FtMenuObjectBank5 (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BEB20 + 20))
#define g_FtComplementaryInputMode (*(uint32_t *)&g_settings_menu.screen_size)
#define g_FtInputMode (*(uint32_t *)&g_settings_menu.view_size_index)
#define g_FtInputSelectionUpperBound (*(uint32_t *)&g_settings_menu.difficulty)
#define g_FtPersistentInputSelection (*(uint32_t *)&g_settings_menu.unlocked_bonus_car_count)
/* Original address bindings; these introduce no storage or new owner.
 * Storage with a reconstructed owner is named so the linker relocates it:
 * FT_ADDRESS_OF for values stored or pushed as integers, a byte pointer for
 * the tables walked by the loops below (an integer cast of the table there
 * makes MSVC 4.2 hoist the address into a register and reallocate the whole
 * routine). The renderer default tables (0x0047DF68, 0x0047DE68, 0x004909E0)
 * have no owner in src/ yet and keep their original numbers. */
struct FtMenuObjectRecord;
extern FtAddress32 g_FtObservedDataBlock_00404A40_00490788[150];
extern unsigned char g_direct_input_state_bytes[256];
extern unsigned char g_FtObservedDataBlock_00404A40_004BE8C8[600];
extern struct FtMenuObjectRecord g_app_initial_menu_object0;
extern struct FtMenuObjectRecord g_app_initial_menu_object1;
extern struct FtMenuObjectRecord g_app_initial_menu_object2;
extern struct FtMenuObjectRecord g_app_initial_menu_object3;
extern struct FtMenuObjectRecord g_app_initial_menu_object4;
extern struct FtMenuObjectRecord g_app_initial_menu_object5;
extern struct FtMenuObjectRecord g_app_initial_menu_object6;
extern struct FtMenuObjectRecord g_app_initial_menu_object7;
extern struct FtMenuObjectRecord g_app_initial_menu_object8;
extern struct FtMenuObjectRecord g_app_initial_menu_object9;
extern struct FtMenuObjectRecord g_app_initial_menu_object10;
extern struct FtMenuObjectRecord g_app_initial_menu_object11;
extern struct FtMenuObjectRecord g_app_initial_menu_object12;
extern struct FtMenuObjectRecord g_app_initial_menu_object13;
extern struct FtMenuObjectRecord g_app_initial_menu_object14;
extern struct FtMenuObjectRecord g_app_initial_menu_object15;
extern struct FtMenuObjectRecord g_app_initial_menu_object16;
extern struct FtMenuObjectRecord g_app_initial_menu_object17;
extern struct FtMenuObjectRecord g_app_initial_menu_object18;
extern struct FtMenuObjectRecord g_app_initial_menu_object19;
extern struct FtMenuObjectRecord g_app_initial_menu_object20;
extern struct FtMenuObjectRecord g_app_default_menu_object;
extern struct FtMenuObjectRecord g_app_initial_menu_object22;
extern struct FtMenuObjectRecord g_app_initial_menu_object23;
extern struct FtMenuObjectRecord g_app_initial_menu_object24;
extern struct FtMenuObjectRecord *g_menu_object_bank_storage0[128];
extern struct FtMenuObjectRecord *g_menu_object_bank_storage1[128];
extern struct FtMenuObjectRecord *g_menu_object_bank_storage2[128];
extern struct FtMenuObjectRecord *g_menu_object_bank_storage3[128];
extern struct FtMenuObjectRecord *g_menu_object_bank_storage4[128];
extern struct FtMenuObjectRecord *g_menu_object_bank_storage5[128];
#define FT_ADDRESS_OF(storage) ((unsigned long)(uintptr_t)(storage))
#define FT_INITIAL_MENU_OBJECT0_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object0)
#define FT_INITIAL_MENU_OBJECT1_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object1)
#define FT_INITIAL_MENU_OBJECT2_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object2)
#define FT_INITIAL_MENU_OBJECT3_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object3)
#define FT_INITIAL_MENU_OBJECT4_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object4)
#define FT_INITIAL_MENU_OBJECT5_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object5)
#define FT_INITIAL_MENU_OBJECT6_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object6)
#define FT_INITIAL_MENU_OBJECT7_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object7)
#define FT_INITIAL_MENU_OBJECT8_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object8)
#define FT_INITIAL_MENU_OBJECT9_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object9)
#define FT_INITIAL_MENU_OBJECT10_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object10)
#define FT_INITIAL_MENU_OBJECT11_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object11)
#define FT_INITIAL_MENU_OBJECT12_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object12)
#define FT_INITIAL_MENU_OBJECT13_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object13)
#define FT_INITIAL_MENU_OBJECT14_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object14)
#define FT_INITIAL_MENU_OBJECT15_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object15)
#define FT_INITIAL_MENU_OBJECT16_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object16)
#define FT_INITIAL_MENU_OBJECT17_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object17)
#define FT_INITIAL_MENU_OBJECT18_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object18)
#define FT_INITIAL_MENU_OBJECT19_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object19)
#define FT_INITIAL_MENU_OBJECT20_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object20)
#define FT_DEFAULT_MENU_OBJECT_ADDRESS FT_ADDRESS_OF(&g_app_default_menu_object)
#define FT_INITIAL_MENU_OBJECT22_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object22)
#define FT_INITIAL_MENU_OBJECT23_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object23)
#define FT_INITIAL_MENU_OBJECT24_ADDRESS FT_ADDRESS_OF(&g_app_initial_menu_object24)
/* 0x004BE768: 25 menu object pointers, walked by byte offset. */
#define FT_INITIAL_MENU_OBJECT_TABLE_BYTES (g_FtObservedDataBlock_00404A40_004BE768)
/* 0x004BFA87: the 25 selection indices live at byte 1287 of the 1431-byte
 * serialized input configuration. */
#define FT_MENU_SELECTION_INDICES ((unsigned long *)&g_settings_menu.menu_option_values[0])
#define FT_SERIALIZED_INPUT_CONFIGURATION_ADDRESS FT_ADDRESS_OF(&g_settings_menu)
/* 0x00490788: six original 100-byte menu object pointer tables. */
#define FT_ORIGINAL_MENU_OBJECT_TABLE_BYTES ((unsigned char *)g_FtObservedDataBlock_00404A40_00490788)
/* 0x004BE8C8: the six runtime copies of those tables. */
#define FT_MENU_OBJECT_POINTER_BANK_BYTES (g_FtObservedDataBlock_00404A40_004BE8C8)
#define FT_MENU_OBJECT_BANK_STORAGE1_ADDRESS FT_ADDRESS_OF(g_menu_object_bank_storage1)
#define FT_MENU_OBJECT_BANK_STORAGE2_ADDRESS FT_ADDRESS_OF(g_menu_object_bank_storage2)
#define FT_MENU_OBJECT_BANK_STORAGE0_ADDRESS FT_ADDRESS_OF(g_menu_object_bank_storage0)
#define FT_MENU_OBJECT_BANK_STORAGE3_ADDRESS FT_ADDRESS_OF(g_menu_object_bank_storage3)
#define FT_MENU_OBJECT_BANK_STORAGE4_ADDRESS FT_ADDRESS_OF(g_menu_object_bank_storage4)
#define FT_MENU_OBJECT_BANK_STORAGE5_ADDRESS FT_ADDRESS_OF(g_menu_object_bank_storage5)
#define FT_RENDERER_DEFAULT_TRANSITION_CALLBACKS_ADDRESS FT_ADDRESS_OF(g_render_default_transition_callbacks)
#define FT_INPUT_STATE_BYTES_ADDRESS FT_ADDRESS_OF(g_direct_input_state_bytes)
#define FT_RENDERER_DEFAULT_AUXILIARY_TABLE_ADDRESS FT_ADDRESS_OF(g_render_default_auxiliary_table)
#define FT_RENDERER_DEFAULT_TRANSITIONS_ADDRESS FT_ADDRESS_OF(g_render_default_transitions)
#define FT_SYSTEM_FONT_HANDLES_ADDRESS FT_ADDRESS_OF(g_app_system_font_handles)

#endif /* FUNTRACKS_RECORD_BANK_INITIALIZATION_SYMBOLS_H */

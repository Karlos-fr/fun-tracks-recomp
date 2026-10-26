/* Timed messages (0x00441290-0x00441473). Separate original file: race_session
 * (0x004411E0) lies before it and race_render_runtime (0x00441480) after it;
 * no constant.
 */
#include "game/application/timed_messages.h"
#include "game/application/race_participant.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/timed_message_slots.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* timed message slots. */
/*
 * Timed message slot allocation and lifetime updates.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */


#define FT_MESSAGE_TIMED_MESSAGE_SLOTS \
    ((FtTimedMessageSlot *)g_app_timed_message_slots_address)
#define FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS FT_MESSAGE_TIMED_MESSAGE_SLOTS
#define FT_MESSAGE_PERCENT_STRING_FORMAT "%s"

/* timed message render. */
#define FT_MESSAGE_RENDER_DISPLAY_MODE g_race_display_mode_code
#define FT_MESSAGE_RENDER_MESSAGE_SLOTS \
    ((FtTimedMessageRenderSlot *)(uintptr_t)g_app_timed_message_slots_address)
#define FT_MESSAGE_RENDER_FONT_HANDLES ((int32_t *)(void *)&g_app_system_font_handles)
#define FT_MESSAGE_RENDER_PARTICIPANTS \
    ((FtRaceParticipant *)(uintptr_t)g_race_participant_base)
#define FT_MESSAGE_RENDER_FRAME_WIDTH g_frame_width
#define FT_MESSAGE_RENDER_FONT_ALIGNMENT_BASE \
    ((uint8_t *)(void *)&(*(uint32_t *)((unsigned char *)g_render_lft_font_slots + 0x4)))

/* Origine : 0x00441290 AddTimedMessage. */
/*
 * Fill the first free entry among the five timed message slots.
 * Parameters: text, lifetime, blink half-period, and target region index.
 * Returns: slot index, or -1 when all five slots are occupied.
 */
int32_t ft_app_add_timed_message(
    const char *text,
    int32_t lifetime,
    int32_t display_parameter,
    int32_t target_index)
{
    FtTimedMessageSlot *slot;
    int32_t index;

    slot = FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS;
    index = 0;
    while (index < 5) {
        if (slot->active == 0) {
            break;
        }
        ++slot;
        ++index;
    }
    if (index == 5) {
        return -1;
    }

    FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS[index].active = 1;
    sprintf(FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS[index].text, FT_MESSAGE_PERCENT_STRING_FORMAT, text);
    FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS[index].lifetime = lifetime;
    FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS[index].display_parameter = display_parameter;
    FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS[index].age = 0;
    FT_MESSAGE_RELOADED_TIMED_MESSAGE_SLOTS[index].target_index = target_index;
    return index;
}

/* Origine : 0x00441330 UpdateTimedMessageSlotLifetimes. */
void ft_app_update_timed_message_slot_lifetimes(void)
{
    int32_t byte_offset;
    FtTimedMessageSlot *slot;

    byte_offset = 0;
    do {
        slot = (FtTimedMessageSlot *)
            ((uint8_t *)FT_MESSAGE_TIMED_MESSAGE_SLOTS + byte_offset);
        if (slot->active == 1) {
            slot->age++;
            slot = (FtTimedMessageSlot *)
                ((uint8_t *)FT_MESSAGE_TIMED_MESSAGE_SLOTS + byte_offset);
            if (slot->lifetime < slot->age) {
                slot->active = 0;
            }
        }
        byte_offset += sizeof(FtTimedMessageSlot);
    } while (byte_offset < 5 * (int32_t)sizeof(FtTimedMessageSlot));
}

/* Origine : 0x00441370 RenderTimedMessages. */
void ft_app_render_timed_messages(void)
{
    int32_t byte_offset;
    int32_t message_index;
    FtTimedMessageRenderSlot *slot;
    FtRaceParticipant *participant;
    int32_t font_handle;
    int32_t x;
    int32_t y;

    byte_offset = 0;
    message_index = 0;
    do {
        slot = (FtTimedMessageRenderSlot *)
            ((uint8_t *)FT_MESSAGE_RENDER_MESSAGE_SLOTS + byte_offset);
        if (slot->active_00 == 1 &&
            (double)slot->blink_half_period_6c >=
                fmod((double)slot->age_70,
                     (double)(slot->blink_half_period_6c * 2))) {
            if (slot->target_participant_74 == -1) {
                x = (int32_t)FT_MESSAGE_RENDER_FRAME_WIDTH / 2;
            } else {
                participant = &FT_MESSAGE_RENDER_PARTICIPANTS[slot->target_participant_74];
                x = participant->view_left +
                    (participant->view_right - participant->view_left) / 2;
            }

            font_handle = FT_MESSAGE_RENDER_FONT_HANDLES[FT_MESSAGE_RENDER_DISPLAY_MODE];
            *(int32_t *)(FT_MESSAGE_RENDER_FONT_ALIGNMENT_BASE +
                         font_handle * FT_MESSAGE_RENDER_LFT_FONT_SLOT_SIZE) = 1;
            y = FT_MESSAGE_RENDER_PARTICIPANTS[0].view_bottom +
                (5 - FT_MESSAGE_RENDER_DISPLAY_MODE) * (message_index + 1) * 8;
            ft_render_lft_text(slot->text_04, font_handle, x, y);

            font_handle = FT_MESSAGE_RENDER_FONT_HANDLES[FT_MESSAGE_RENDER_DISPLAY_MODE];
            *(int32_t *)(FT_MESSAGE_RENDER_FONT_ALIGNMENT_BASE +
                         font_handle * FT_MESSAGE_RENDER_LFT_FONT_SLOT_SIZE) = 0;
        }
        byte_offset += FT_MESSAGE_RENDER_TIMED_MESSAGE_SLOT_SIZE;
        ++message_index;
    } while (byte_offset < FT_MESSAGE_RENDER_TIMED_MESSAGE_COUNT *
                             FT_MESSAGE_RENDER_TIMED_MESSAGE_SLOT_SIZE);
}

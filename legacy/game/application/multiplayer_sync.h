#ifndef FUNTRACKS_MULTIPLAYER_SYNC_H
#define FUNTRACKS_MULTIPLAYER_SYNC_H

#include "base_types.h"
#include "application/directplay.h"

typedef struct FtSessionRosterPacket {
    long message_type;
    long session_field_f3;
    long session_field_0c;
    long session_field_14;
    long session_field_08;
    long session_field_153;
    long active_player_count;
    long player_fields_15f[8];
    long player_fields_1c[8];
    long player_fields_133[8];
    char player_names[8][15];
} FtSessionRosterPacket;

typedef struct FtSessionSelectionPacket {
    long message_type;
    long session_field_1c;
    long value_two;
    char player_name[16];
} FtSessionSelectionPacket;

typedef struct FtRosterProgress {
    long *record_end_field;
    long changed;
} FtRosterProgress;


/* Shared storage remains in its existing owners; complete boundaries are unproven. */
extern long g_net_session_poll_tick_count[1];
extern long g_net_session_assigned_player_number[1];
extern long g_net_session_host_player_index;
extern unsigned char g_FtSessionRuntimeStatePartial5C30E0[204];
extern unsigned char g_FtObservedAbsoluteData_004BFB50[4096];
extern uint8_t g_FtObservedAbsoluteData_004C0B50[4096];
extern long g_app_pending_multiplayer_event_code;
extern long g_app_pending_multiplayer_participant_index;

long ft_app_exchange_direct_play_session(long *session_state, unsigned char *session_record);
void ft_app_process_multiplayer_sync_stage2(void *state, void *session_state);
void ft_app_broadcast_multiplayer_session_state(
    long *session_state, unsigned char *session_table, unsigned char *entry_table);

extern long ft_app_swap_zero_and_selected_session_entry_index(long player_index);

void ft_app_reset_session_selection_state(void *unused);
void ft_app_process_multiplayer_sync_stage3(void *state);
void ft_app_process_multiplayer_sync_stage4(void *state);
void ft_app_update_multiplayer_sync_state_machine(void *state, void *session_records, void *view_records, long field_a, long field_b);
extern long ft_net_receive_direct_play_message(
    long *player_index,
    void *message_buffer,
    unsigned long *message_size,
    long receive_mode);
extern long ft_net_send_direct_play_message(
    long destination_player_index,
    const void *message_buffer,
    unsigned long message_size);

extern long g_net_active_direct_play_player_count;
extern long g_net_active_direct_play_player_flags[23];
extern long g_net_session_player_ready_flags[237];
extern uint8_t g_FtObservedAbsoluteData_004C1B50[4096];
extern uint8_t g_FtObservedAbsoluteData_004C2B50[4096];
extern unsigned char g_FtObservedAbsoluteData_004C3B50[];
extern unsigned char *g_FtObservedAbsoluteData_005C3230;
extern long g_net_session_ready_resend_tick_count[1];

#endif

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
extern long g_FtSessionCounter5C3228[1];
extern long g_FtSessionValue5C322C[1];
extern long g_FtSessionSelectedEntry5C31AC;
extern unsigned char g_FtSessionRuntimeStatePartial5C30E0[204];
extern unsigned char g_FtObservedAbsoluteData_004BFB50[4096];
extern uint8_t g_FtObservedAbsoluteData_004C0B50[4096];
extern long g_FtPendingMultiplayerEventCode;
extern long g_FtPendingMultiplayerParticipantIndex;

long ExchangeDirectPlaySession(long *session_state, unsigned char *session_record);
void ProcessMultiplayerSyncStage2(void *state, void *session_state);
void BroadcastMultiplayerSessionState(
    long *session_state, unsigned char *session_table, unsigned char *entry_table);

extern long SwapZeroAndSelectedSessionEntryIndex(long player_index);

void ResetSessionSelectionState(void *unused);
void ProcessMultiplayerSyncStage3(void *state);
void ProcessMultiplayerSyncStage4(void *state);
void UpdateMultiplayerSyncStateMachine(void *state, void *session_records, void *view_records, long field_a, long field_b);
extern long ReceiveDirectPlayMessage(
    long *player_index,
    void *message_buffer,
    unsigned long *message_size,
    long receive_mode);
extern long SendDirectPlayMessage(
    long destination_player_index,
    const void *message_buffer,
    unsigned long message_size);

extern long g_FtActiveDirectPlayPlayerCount;
extern long g_FtActiveDirectPlayPlayerFlags[23];
extern long g_FtSessionEntryFlags5C3240[237];
extern uint8_t g_FtObservedAbsoluteData_004C1B50[4096];
extern uint8_t g_FtObservedAbsoluteData_004C2B50[4096];
extern unsigned char g_FtObservedAbsoluteData_004C3B50[];
extern unsigned char *g_FtObservedAbsoluteData_005C3230;
extern long g_FtSessionCounter5C3234[1];

#endif

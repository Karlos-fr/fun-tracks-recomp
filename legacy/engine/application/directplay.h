#ifndef FUNTRACKS_DIRECTPLAY_H
#define FUNTRACKS_DIRECTPLAY_H

#include "base_types.h"

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#define FT_DLLIMPORT __declspec(dllimport)
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#define FT_DLLIMPORT
#else
#define FT_STDCALL
#define FT_DLLIMPORT
#endif

typedef struct FtGuid {
    unsigned long data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
} FtGuid;

typedef struct FtDirectPlaySessionDescription {
    unsigned long size;
    unsigned long flags;
    FtGuid instance_guid;
    FtGuid application_guid;
    unsigned long max_players;
    unsigned long current_players;
    char *session_name_a;
    char *session_name_b;
    unsigned char reserved_38[24];
} FtDirectPlaySessionDescription;

typedef struct FtDirectPlayName {
    unsigned long size;
    unsigned long flags;
    char *short_name;
    char *long_name;
} FtDirectPlayName;

typedef struct FtDirectPlayReceiveInterface FtDirectPlayReceiveInterface;

typedef long (FT_STDCALL *FtDirectPlayReceiveProc)(
    FtDirectPlayReceiveInterface *direct_play,
    unsigned long *source_player_id,
    unsigned long *destination_player_id,
    unsigned long flags,
    void *message_buffer,
    unsigned long *message_size);

typedef long (FT_STDCALL *FtDirectPlaySendProc)(
    FtDirectPlayReceiveInterface *direct_play,
    unsigned long source_player_id,
    unsigned long destination_player_id,
    unsigned long flags,
    const void *message_buffer,
    unsigned long message_size);

typedef struct FtDirectPlayReceiveVtable {
    FtCodePtr32 methods_00_through_60[25];
    FtDirectPlayReceiveProc receive_64;
    FtDirectPlaySendProc send_68;
} FtDirectPlayReceiveVtable;

struct FtDirectPlayReceiveInterface {
    FtDirectPlayReceiveVtable *vtable;
};

typedef long (FT_STDCALL *FtDirectPlayEnumCallback)(
    const FtGuid *provider_guid,
    const char *provider_name,
    unsigned long major_version,
    unsigned long minor_version,
    void *context);

typedef struct FtDirectPlayProviderItemData {
    FtGuid provider_guid;
    unsigned char reserved[16];
} FtDirectPlayProviderItemData;

typedef struct FtDirectPlayPartial FtDirectPlayPartial;

typedef long (FT_STDCALL *FtDirectPlayNoArgProc)(
    FtDirectPlayPartial *direct_play);

typedef long (FT_STDCALL *FtDirectPlayDestroyPlayerProc)(
    FtDirectPlayPartial *direct_play,
    unsigned long player_id);

typedef struct FtDirectPlayVtablePartial {
    FtCodePtr32 query_interface_00;
    FtCodePtr32 add_ref_04;
    FtDirectPlayNoArgProc release_08;
    FtCodePtr32 add_player_to_group_0c;
    FtDirectPlayNoArgProc close_10;
    FtCodePtr32 create_group_14;
    FtCodePtr32 create_player_18;
    FtCodePtr32 delete_player_from_group_1c;
    FtCodePtr32 destroy_group_20;
    FtDirectPlayDestroyPlayerProc destroy_player_24;
} FtDirectPlayVtablePartial;

struct FtDirectPlayPartial {
    FtDirectPlayVtablePartial *vtable;
};

typedef long (FT_STDCALL *FtDialogProcedure)(
    FtAddress32 dialog,
    unsigned long message,
    FtAddress32 wparam,
    FtAddress32 lparam);

typedef struct FtDirectPlayInterface FtDirectPlayInterface;

typedef struct FtDirectPlayVtable {
    void *slot00;
    void *slot04;
    void *slot08;
    void *slot0c;
    void *slot10;
    void *slot14;
    void *slot18;
    void *slot1c;
    void *slot20;
    void *slot24;
    void *slot28;
    void *slot2c;
    long (FT_STDCALL *enum_players)(
        FtDirectPlayInterface *self,
        void *context,
        void *callback,
        void *session_guid,
        unsigned long flags);
    void *slot34;
    long (FT_STDCALL *get_caps)(
        FtDirectPlayInterface *self,
        void *caps,
        unsigned long flags);
    void *slot3c;
    void *slot40;
    void *slot44;
    void *slot48;
    long (FT_STDCALL *get_player_caps)(
        FtDirectPlayInterface *self,
        unsigned long player_id,
        void *caps,
        unsigned long flags);
} FtDirectPlayVtable;

struct FtDirectPlayInterface {
    FtDirectPlayVtable *vtable;
};

typedef struct FtDirectPlayPlayerRecordCopy {
    unsigned long dwords[25];
} FtDirectPlayPlayerRecordCopy;

typedef struct FtUnknownVtable {
    long (FT_STDCALL *query_interface)(
        FtAddress32 self,
        const FtGuid *interface_id,
        FtAddress32 *result);
    unsigned long (FT_STDCALL *add_ref)(FtAddress32 self);
    unsigned long (FT_STDCALL *release)(FtAddress32 self);
} FtUnknownVtable;

typedef struct FtDirectPlayJoinVtable {
    FtCodePtr32 methods_00_through_14[6];
    long (FT_STDCALL *create_player_18)(
        FtAddress32 self,
        unsigned long *player_id,
        FtDirectPlayName *player_name,
        FtAddress32 event,
        void *data,
        unsigned long data_size,
        unsigned long flags);
    FtCodePtr32 methods_1c_through_5c[17];
    long (FT_STDCALL *open_60)(
        FtAddress32 self,
        FtDirectPlaySessionDescription *description,
        unsigned long flags);
} FtDirectPlayJoinVtable;

typedef struct FtDirectPlayJoinInterface {
    FtDirectPlayJoinVtable *vtable;
} FtDirectPlayJoinInterface;

typedef long (FT_STDCALL *FtSendDlgItemMessageAProc)(
    FtAddress32 dialog,
    int control_id,
    unsigned int message,
    FtAddress32 wparam,
    FtAddress32 lparam);

typedef int (FT_STDCALL *FtGetDlgItemTextAProc)(
    FtAddress32 dialog,
    int control_id,
    char *text,
    int text_capacity);

typedef struct FtDirectPlayCreateSessionVtable {
    FtCodePtr32 methods_00_through_14[6];
    long (FT_STDCALL *create_player_18)(
        FtAddress32 self,
        unsigned long *player_id,
        FtDirectPlayName *player_name,
        FtAddress32 event,
        void *data,
        unsigned long data_size,
        unsigned long flags);
    FtCodePtr32 methods_1c_through_5c[17];
    long (FT_STDCALL *open_60)(
        FtAddress32 self,
        FtDirectPlaySessionDescription *description,
        unsigned long flags);
} FtDirectPlayCreateSessionVtable;

typedef struct FtDirectPlayCreateSessionInterface {
    FtDirectPlayCreateSessionVtable *vtable;
} FtDirectPlayCreateSessionInterface;

typedef long (FT_STDCALL *FtDirectPlayEnumSessionsCallback)(
    const FtDirectPlaySessionDescription *session,
    FtAddress32 timeout,
    unsigned long flags,
    FtAddress32 context);

typedef struct FtDirectPlaySessionVtable {
    FtCodePtr32 methods_00_through_30[13];
    long (FT_STDCALL *enum_sessions_34)(
        FtAddress32 self,
        const FtDirectPlaySessionDescription *description,
        unsigned long timeout,
        FtDirectPlayEnumSessionsCallback callback,
        FtAddress32 context,
        unsigned long flags);
} FtDirectPlaySessionVtable;

typedef struct FtDirectPlaySessionInterface {
    FtDirectPlaySessionVtable *vtable;
} FtDirectPlaySessionInterface;


enum {
    FT_PROVIDER_COMBO_ID = 1003,
    FT_NETWORK_MODE_CONTROL_ID = 1002,
    FT_PROVIDER_OPTION_CONTROL_ID = 1007,
    FT_SESSION_OPTION_CONTROL_ID = 1009,
    FT_CB_SETCURSEL = 334,
    FT_SESSION_COMBO_ID = 1004,
    FT_CB_ADDSTRING = 323,
    FT_CB_SETITEMDATA = 337,
    FT_GLOBAL_ALLOC_FLAGS = 66,
    FT_PLAYER_NAME_EDIT_ID = 1005,
    FT_CB_GETCURSEL = 327,
    FT_CB_GETITEMDATA = 336,
    FT_JOIN_PLAYER_NAME_CAPACITY = 200,
    FT_SESSION_NAME_EDIT_ID = 1006,
    FT_DIRECTPLAY_TEXT_CAPACITY = 200,
    FT_DIRECTPLAY_SESSION_OPEN_CREATE = 2,
    FT_DIRECTPLAY_MAX_PLAYERS = 23,
    FT_CB_RESETCONTENT = 331
};

extern long g_FtActiveDirectPlayPlayerFlags[23];

extern unsigned long g_FtDirectPlayLocalPlayerId;

extern unsigned long g_FtActiveDirectPlayPlayerIds[23];

extern long g_FtLastDiagnosticLine;

extern FtDirectPlayPartial *g_FtDirectPlayInterface;

extern FT_DLLIMPORT FtAddress32 FT_STDCALL GlobalFree(FtAddress32 memory);

extern FT_DLLIMPORT long FT_STDCALL GlobalUnlock(FtAddress32 memory);

extern FT_DLLIMPORT FtAddress32 FT_STDCALL GlobalHandle(FtAddress32 memory);

extern FT_DLLIMPORT long FT_STDCALL SendDlgItemMessageA(
    FtAddress32 dialog,
    long control_id,
    unsigned long message,
    FtAddress32 wparam,
    FtAddress32 lparam);

extern FT_DLLIMPORT long FT_STDCALL EnableWindow(
    FtAddress32 window,
    long enabled);

extern FT_DLLIMPORT FtAddress32 FT_STDCALL GetDlgItem(
    FtAddress32 dialog,
    long control_id);

extern FT_DLLIMPORT FtAddress32 FT_STDCALL GlobalLock(FtAddress32 memory);

extern FT_DLLIMPORT FtAddress32 FT_STDCALL GlobalAlloc(
    unsigned long flags,
    unsigned long size);

extern long g_FtNetworkModeByOffset50F9E4;

extern long g_FtDirectPlayStateByOffset4BAAF8;

extern FtAddress32 g_FtObservedAbsoluteData_0050F9E8;

extern long g_FtObservedAbsoluteData_004BAB00;

extern long g_FtEnumeratedDirectPlayPlayerCount;

extern unsigned char g_FtEnumeratedDirectPlayPlayerNames[23 * 100];

extern long g_FtEnumeratedDirectPlayPlayerActive[23];

extern unsigned long g_FtEnumeratedDirectPlayPlayerIds[23];

extern FT_DLLIMPORT long FT_STDCALL EndDialog(
    FtAddress32 dialog,
    long result);

extern FT_DLLIMPORT long FT_STDCALL DialogBoxParamA(
    FtAddress32 instance,
    const char *template_name,
    FtAddress32 parent,
    FtDialogProcedure dialog_procedure,
    FtAddress32 init_parameter);

extern unsigned char g_FtActiveDirectPlayPlayerRecords[2300];

extern unsigned char g_FtObservedAbsoluteData_0050F860[20];

extern long g_FtObservedAbsoluteData_0050F80C;

extern long g_FtActiveDirectPlayPlayerCount;

/* Défini dans directplay.c (absent du dxguid.lib du SDK Windows actuel). */
extern const FtGuid IID_IDirectPlay2A;

extern unsigned char g_FtObservedAbsoluteData_0050F938[80];

extern FT_DLLIMPORT int FT_STDCALL GetDlgItemTextA(
    FtAddress32 dialog,
    int control_id,
    char *text,
    int text_capacity);

extern const FtGuid *g_FtDirectPlayApplicationGuidPointer;

extern const FtGuid g_FtDirectPlayApplicationGuid;

extern FtAddress32 g_FtApplicationInstanceHandle;

extern long g_FtDirectPlayStateByOffset4BAAF4;

extern long g_FtDirectPlayStateByOffset4BAAF0;

/* Destination of the name copy; the complete storage boundary is unproven. */
extern char g_FtDirectPlayPlayerNameBuffer[];

long SendDirectPlayMessage(
    long destination_player_index,
    const void *message_buffer,
    unsigned long message_size);

long ReceiveDirectPlayMessage(
    long *player_index,
    void *message_buffer,
    unsigned long *message_size,
    long receive_mode);

long EnumerateDirectPlayProviders(FtAddress32 dialog);

void ReleaseDirectPlayDialogComboItemMemory(FtAddress32 dialog);

long SetDialogControlEnabled(
    FtAddress32 dialog,
    long control_id,
    long enabled);

long FT_STDCALL EnumerateDirectPlayProviderCallback(
    const FtGuid *provider_guid,
    const char *provider_name,
    unsigned long major_version,
    unsigned long minor_version,
    void *context);

long FT_STDCALL EnumerateDirectPlaySessionCallback(
    const FtDirectPlaySessionDescription *session,
    FtAddress32 timeout,
    unsigned long flags,
    FtAddress32 dialog);

long ShutdownDirectPlaySession(void);

long ShutdownDirectPlayInterfaceForActiveNetworkMode(void);

long InitializeDirectPlayStateAndOpenConfigurationDialog(void);

long FT_STDCALL DirectPlayConfigurationDialogProcedure(
    FtAddress32 dialog,
    unsigned long message,
    FtAddress32 wparam,
    FtAddress32 lparam);

long RefreshDirectPlayPlayerList(void);

long ReturnTwoByOffset45A260(void);

long ClassifyDirectPlayReceiveResult(
    const unsigned long *message_type,
    unsigned long unused_message_size,
    long receive_result);

long ClassifyDirectPlayReceivePlayerResult(
    long *player_index_out,
    const void *message_buffer,
    unsigned long message_size,
    long receive_result,
    unsigned long player_id);

long CreateDirectPlay2AInterface(
    const FtGuid *provider_guid,
    FtAddress32 *direct_play_2a);

long JoinSelectedDirectPlaySession(FtAddress32 dialog);

long CreateDirectPlaySessionAndLocalPlayer(FtAddress32 dialog);

long EnumerateAvailableDirectPlaySessions(
    FtAddress32 dialog);

long FT_STDCALL EnumerateDirectPlayPlayerCallback(
    unsigned long player_id,
    unsigned long player_type,
    const FtDirectPlayName *player_name,
    unsigned long flags,
    void *context);

#endif

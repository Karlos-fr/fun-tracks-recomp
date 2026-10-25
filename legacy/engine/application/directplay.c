/* Audit 2026-10-17: reconstructed bodies 0x00459E70-0x0045AE7C inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * DirectPlay configuration, session lifecycle and player message transport.
 *
 * Probable original compilation unit: 0x00459E70-0x0045AE7D
 * Compiler profile: MSVC 4.2 /O2
 * The original object boundary and external data layout remain unproven.
 */
#include "application/directplay.h"
/* IID_IDirectPlay2A {9D460880-A822-11CF-960C-0080C7534E82} : le SDK Windows actuel ne le fournit plus
 * (dxguid.lib sans DirectPlay) ; l'original le prenait dans le dxguid.lib du SDK DirectX. */
const FtGuid IID_IDirectPlay2A = {0x9D460880u, 0xA822u, 0x11CFu, {0x96u, 0x0Cu, 0x00u, 0x80u, 0xC7u, 0x53u, 0x4Eu, 0x82u}};

/* DirectPlay est chargé à la demande : dplayx.dll est un composant facultatif de Windows et le
 * SDK actuel n'a plus sa bibliothèque d'import. Sans lui, seul le multijoueur est indisponible. */
typedef long (FT_STDCALL *FtDirectPlayEnumerateFn)(FtDirectPlayEnumCallback callback, void *context);
typedef long (FT_STDCALL *FtDirectPlayCreateFn)(
    const FtGuid *provider_guid, FtAddress32 *direct_play, FtAddress32 outer_unknown);
extern FT_DLLIMPORT FtAddress32 FT_STDCALL LoadLibraryA(const char *file_name);
extern FT_DLLIMPORT void *FT_STDCALL GetProcAddress(FtAddress32 module, const char *name);

#define FT_DIRECTPLAY_ERROR_UNAVAILABLE (-1L)

static void *load_direct_play_function(const char *name)
{
    static FtAddress32 s_dplayx_module;

    if (s_dplayx_module == 0)
        s_dplayx_module = LoadLibraryA("dplayx.dll");
    return s_dplayx_module != 0 ? GetProcAddress(s_dplayx_module, name) : 0;
}

static long call_direct_play_enumerate(FtDirectPlayEnumCallback callback, void *context)
{
    FtDirectPlayEnumerateFn function =
        (FtDirectPlayEnumerateFn)load_direct_play_function("DirectPlayEnumerateA");

    return function != 0 ? function(callback, context) : FT_DIRECTPLAY_ERROR_UNAVAILABLE;
}

static long call_direct_play_create(
    const FtGuid *provider_guid, FtAddress32 *direct_play, FtAddress32 outer_unknown)
{
    FtDirectPlayCreateFn function =
        (FtDirectPlayCreateFn)load_direct_play_function("DirectPlayCreate");

    return function != 0 ? function(provider_guid, direct_play, outer_unknown)
                         : FT_DIRECTPLAY_ERROR_UNAVAILABLE;
}
#include <string.h>

// GLOBAL: FUNWIN 0x004BAAF0
long g_FtDirectPlayStateByOffset4BAAF0 = 0;
// GLOBAL: FUNWIN 0x004BAAF4
long g_FtDirectPlayStateByOffset4BAAF4 = 0;
// GLOBAL: FUNWIN 0x004BAAF8
long g_FtDirectPlayStateByOffset4BAAF8 = 0;
/* Origine : 0x004BAAFC g_FtDirectPlayInterface. */
FtDirectPlayPartial *g_direct_play_interface = 0;
// GLOBAL: FUNWIN 0x004BAB00
long g_FtObservedAbsoluteData_004BAB00 = 0;
/* Defined by memory_resource_management.c (0x004BAB10). */
extern char g_FtString004BAB10[8];

// GLOBAL: FUNWIN 0x0050F80C
long g_FtObservedAbsoluteData_0050F80C;

/* Origine : 0x0050F810 g_FtDirectPlayPlayerNameBuffer. */
char g_direct_play_player_name_buffer[80];

// GLOBAL: FUNWIN 0x0050F860
uint8_t g_FtObservedAbsoluteData_0050F860[20];

// GLOBAL: FUNWIN 0x0050F938
uint8_t g_FtObservedAbsoluteData_0050F938[80];



// GLOBAL: FUNWIN 0x0050F9E8
FtAddress32 g_FtObservedAbsoluteData_0050F9E8;


/* Origine : 0x00459E70 InitializeDirectPlayStateAndOpenConfigurationDialog. */
/*
 * Initialise les listes de joueurs et ouvre le dialogue de configuration.
 *
 * Parameters: none.
 * Returns: 1.
 */
long ft_net_initialize_direct_play_state_and_open_configuration_dialog(void)
{
    long offset;

    g_FtNetworkModeByOffset50F9E4 = 0;
    g_FtDirectPlayStateByOffset4BAAF0 = 0;
    g_FtDirectPlayStateByOffset4BAAF4 = 0;
    g_net_active_direct_play_player_count = 0;
    g_app_enumerated_direct_play_player_count = 0;
    g_FtDirectPlayStateByOffset4BAAF8 = 1;

    memset(g_net_active_direct_play_player_flags, 0, 23 * sizeof(long));
    memset(g_net_active_direct_play_player_ids, 0, 23 * sizeof(unsigned long));
    memset(g_app_enumerated_direct_play_player_active, 0, 23 * sizeof(long));
    memset(g_app_enumerated_direct_play_player_ids, 0, 23 * sizeof(unsigned long));

    offset = 0;
    do {
        g_app_enumerated_direct_play_player_names[offset] = 0;
        g_net_active_direct_play_player_records[offset] = 0;
        *(long *)(void *)(g_app_enumerated_direct_play_player_names + offset + 80) = 0;
        *(long *)(void *)(g_net_active_direct_play_player_records + offset + 80) = 0;
        *(long *)(void *)(g_app_enumerated_direct_play_player_names + offset + 84) = 0;
        *(long *)(void *)(g_net_active_direct_play_player_records + offset + 84) = 0;
        *(long *)(void *)(g_app_enumerated_direct_play_player_names + offset + 88) = 0;
        *(long *)(void *)(g_net_active_direct_play_player_records + offset + 88) = 0;
        *(long *)(void *)(g_app_enumerated_direct_play_player_names + offset + 92) = 0;
        *(long *)(void *)(g_net_active_direct_play_player_records + offset + 92) = 0;
        *(long *)(void *)(g_app_enumerated_direct_play_player_names + offset + 96) = 0;
        *(long *)(void *)(g_net_active_direct_play_player_records + offset + 96) = 0;
        offset += 100;
    } while (offset < 23 * 100);

    (void)DialogBoxParamA(
        g_application_instance_handle,
        (const char *)102,
        0,
        ft_net_direct_play_configuration_dialog_procedure,
        g_application_instance_handle);
    return 1;
}

/* Origine : 0x00459F40 ShutdownDirectPlaySession. */
/* Close modes 3/4 and clear session state. Parameters: none. Returns: 1. */
long ft_net_shutdown_direct_play_session(void)
{
    if (g_direct_play_interface != 0) {
        if (g_FtNetworkModeByOffset50F9E4 == 3 || g_FtNetworkModeByOffset50F9E4 == 4) {
            g_direct_play_interface->vtable->destroy_player_24(
                g_direct_play_interface,
                g_direct_play_local_player_id);
            g_direct_play_interface->vtable->close_10(g_direct_play_interface);
            g_direct_play_interface->vtable->release_08(g_direct_play_interface);
            g_direct_play_interface = 0;
        }
    }

    g_FtNetworkModeByOffset50F9E4 = 0;
    g_FtDirectPlayStateByOffset4BAAF8 = 0;
    return 1;
}


/* Origine : 0x00459FB0 RefreshDirectPlayPlayerList. */
/*
 * Re-enumerates DirectPlay players, merges new enumerated players into the
 * active list, then refreshes capability fields for each active player.
 *
 * Parameters: none.
 * Returns: one on success, or a DirectPlay-style error code from the observed
 *          failure branches.
 */
long ft_net_refresh_direct_play_player_list(void)
{
    unsigned char *enumerated_name;
    unsigned long caps[10];
    long active_index;
    unsigned char *active_record;
    unsigned long enum_context;
    unsigned long player_id;
    long result;
    long enumerated_index;
    long active_count;

    enumerated_name = g_app_enumerated_direct_play_player_names;
    g_app_enumerated_direct_play_player_count = 0;
    for (enumerated_index = 0; enumerated_index < 23; ++enumerated_index) {
        g_app_enumerated_direct_play_player_active[enumerated_index] = 0;
    }
    for (enumerated_index = 0; enumerated_index < 23; ++enumerated_index) {
        g_app_enumerated_direct_play_player_ids[enumerated_index] = 0;
    }

    do {
        enumerated_name[0] = 0;
        *(long *)(void *)(enumerated_name + 80) = 0;
        *(long *)(void *)(enumerated_name + 84) = 0;
        *(long *)(void *)(enumerated_name + 88) = 0;
        *(long *)(void *)(enumerated_name + 92) = 0;
        *(long *)(void *)(enumerated_name + 96) = 0;
        enumerated_name += 100;
    } while (enumerated_name < g_app_enumerated_direct_play_player_names + 2300);

    (g_FtObservedAbsoluteData_0050F80C) = 0;
    result = ((FtDirectPlayInterface *)g_direct_play_interface)->vtable->enum_players(
        ((FtDirectPlayInterface *)g_direct_play_interface),
        0,
        (void *)ft_net_enumerate_direct_play_player_callback,
        (void *)&enum_context,
        16);
    if (result != 0) {
        return 3000;
    }

    for (enumerated_index = 0; enumerated_index < 10; ++enumerated_index) {
        caps[enumerated_index] = 0;
    }
    caps[0] = 40;
    result = ((FtDirectPlayInterface *)g_direct_play_interface)->vtable->get_caps(
        ((FtDirectPlayInterface *)g_direct_play_interface), caps, 0);
    if (result != 0) {
        return 3010;
    }

    if ((caps[1] & 2) != 0) {
        ((long *)(void *)g_FtObservedAbsoluteData_0050F860)[0] = 1;
    } else {
        ((long *)(void *)g_FtObservedAbsoluteData_0050F860)[0] = 0;
    }
    ((long *)(void *)g_FtObservedAbsoluteData_0050F860)[1] = caps[2];
    ((long *)(void *)g_FtObservedAbsoluteData_0050F860)[2] = caps[5];
    ((long *)(void *)g_FtObservedAbsoluteData_0050F860)[3] = caps[6];
    ((long *)(void *)g_FtObservedAbsoluteData_0050F860)[4] = caps[9];

    /* Drop the active players that are no longer enumerated. */
    for (active_index = 0; active_index < g_net_active_direct_play_player_count; ++active_index) {
        if (g_net_active_direct_play_player_flags[active_index] == 1) {
            player_id = g_net_active_direct_play_player_ids[active_index];
            for (enumerated_index = 0; enumerated_index < g_app_enumerated_direct_play_player_count;
                 ++enumerated_index) {
                if (g_app_enumerated_direct_play_player_ids[enumerated_index] == player_id) {
                    break;
                }
            }
            if (enumerated_index == g_app_enumerated_direct_play_player_count) {
                g_net_active_direct_play_player_flags[active_index] = 0;
            }
        }
    }

    if (g_net_active_direct_play_player_count == 23) {
        (g_FtObservedAbsoluteData_0050F80C) = 1;
        return 3250;
    }

    /* Append the newly enumerated players to the active list. */
    for (enumerated_index = 0; enumerated_index < g_app_enumerated_direct_play_player_count;
         ++enumerated_index) {
        if (g_app_enumerated_direct_play_player_active[enumerated_index] == 1) {
            active_count = g_net_active_direct_play_player_count;
            player_id = g_app_enumerated_direct_play_player_ids[enumerated_index];
            for (active_index = 0; active_index < active_count; ++active_index) {
                if (g_net_active_direct_play_player_ids[active_index] == player_id) {
                    break;
                }
            }
            if (active_index == active_count) {
                g_net_active_direct_play_player_ids[active_count] = player_id;
                g_net_active_direct_play_player_flags[active_count] = 1;
                *(FtDirectPlayPlayerRecordCopy *)(g_net_active_direct_play_player_records + active_count * 100) =
                    *(FtDirectPlayPlayerRecordCopy *)(g_app_enumerated_direct_play_player_names + enumerated_index * 100);
                ++g_net_active_direct_play_player_count;
            }
        }
    }

    active_index = 0;
    if (g_net_active_direct_play_player_count > active_index) {
        active_record = g_net_active_direct_play_player_records + 80;
        do {
            for (enumerated_index = 0; enumerated_index < 10;
                 ++enumerated_index) {
                caps[enumerated_index] = 0;
            }
            caps[0] = 40;
            result = ((FtDirectPlayInterface *)g_direct_play_interface)->vtable->get_player_caps(
                ((FtDirectPlayInterface *)g_direct_play_interface),
                g_net_active_direct_play_player_ids[active_index],
                caps,
                0);
            if (result != 0) {
                return 3020;
            }

            if ((caps[1] & 2) != 0) {
                ((long *)(void *)active_record)[0] = 1;
            } else {
                ((long *)(void *)active_record)[0] = 0;
            }
            ((long *)(void *)active_record)[1] = caps[2];
            ++active_index;
            ((long *)(void *)active_record)[2] = caps[5];
            ((long *)(void *)active_record)[3] = caps[6];
            ((long *)(void *)active_record)[4] = caps[9];
            active_record += 100;
        } while (active_index < g_net_active_direct_play_player_count);
    }

    return 1;
}

// FUNCTION: FUNWIN 0x0045a260
/*
 * Renvoie la constante observee dans le groupe DirectPlay.
 *
 * Parameters: none.
 * Returns: 2; le contrat appelant reste inconnu.
 */
long ReturnTwoByOffset45A260(void)
{
    return 2;
}


/* Origine : 0x0045A270 SendDirectPlayMessage. */
/*
 * Envoie un message au joueur selectionne ou a tous les joueurs.
 *
 * Parameters: destination_player_index: index actif, ou masque 0x01000000 pour diffusion.
 *   message_buffer: message transmis sans copie.
 *   message_size: taille du message en octets.
 * Returns: 1 en cas de succes, ou code resultat traduit.
 */
long ft_net_send_direct_play_message(
    long destination_player_index,
    const void *message_buffer,
    unsigned long message_size)
{
    unsigned long destination_player_id;
    long send_result;

    if ((unsigned long)destination_player_index == 0x01000000u) {
        destination_player_id = 0;
    } else {
        if (destination_player_index < 0 ||
            destination_player_index >= 23 ||
            g_net_active_direct_play_player_flags[destination_player_index] != 1) {
            return 3030;
        }
        destination_player_id =
            g_net_active_direct_play_player_ids[destination_player_index];
    }

    send_result =
        ((FtDirectPlayReceiveInterface *)g_direct_play_interface)->vtable->send_68(
                (FtDirectPlayReceiveInterface *)g_direct_play_interface,
                g_direct_play_local_player_id,
                destination_player_id,
                8,
                message_buffer,
                message_size);

    if ((unsigned long)send_result == 0x8877010Eu) {
        return 3040;
    }
    if ((unsigned long)send_result == 0x887700E6u) {
        return 3050;
    }
    if ((unsigned long)send_result == 0x88770082u) {
        return 3051;
    }
    if ((unsigned long)send_result == 0x80070057u) {
        return 3052;
    }
    if ((unsigned long)send_result == 0x88770096u) {
        return 3053;
    }
    return send_result == 0 ? 1 : 3060;
}


/* Origine : 0x0045A320 ReceiveDirectPlayMessage. */
/* Receive a DirectPlay message, retrying classified system messages.
 * Parameters: player_index selects a sender in filtered mode and receives
 * its index; message_buffer/message_size are forwarded to DirectPlay;
 * receive_mode == 1 accepts any sender.
 * Returns: the classifier result, or 3031 for an invalid selected player.
 */
long ft_net_receive_direct_play_message(
    long *player_index,
    void *message_buffer,
    unsigned long *message_size,
    long receive_mode)
{
    unsigned long source_player_id;
    unsigned long receive_flags;
    long receive_result;
    long classification;
    long selected_player_index;

    if (receive_mode == 1) {
        receive_flags = 1;
    } else {
        receive_flags = 2;
        selected_player_index = *player_index;
        if (selected_player_index < 0 ||
            selected_player_index >= 23 ||
            g_net_active_direct_play_player_flags[selected_player_index] != 1) {
            return 3031;
        }
        source_player_id = g_net_active_direct_play_player_ids[selected_player_index];
    }

    for (;;) {
        receive_result =
            ((FtDirectPlayReceiveInterface *)g_direct_play_interface)->vtable->receive_64(
            (FtDirectPlayReceiveInterface *)g_direct_play_interface,
            &source_player_id,
            &g_direct_play_local_player_id,
            receive_flags,
            message_buffer,
            message_size);
        if (source_player_id == 0) {
            classification = ft_net_classify_direct_play_receive_result(
                (const unsigned long *)message_buffer,
                (unsigned long)message_size,
                receive_result);
            g_diag_last_diagnostic_line = classification;
            if (classification == 1) {
                continue;
            }
            return classification;
        }

        classification = ft_net_classify_direct_play_receive_player_result(
            player_index,
            message_buffer,
            (unsigned long)message_size,
            receive_result,
            source_player_id);
        g_diag_last_diagnostic_line = classification;
        return classification;
    }
}


/* Origine : 0x0045A3E0 ClassifyDirectPlayReceiveResult. */
/*
 * Classe le resultat de reception des messages systeme DirectPlay.
 *
 * Parameters: message_type: premier mot du message systeme.
 *   unused_message_size: valeur transmise mais non lue.
 *   receive_result: resultat de la methode Receive.
 * Returns: 1 pour reprendre la reception, ou code resultat traduit.
 */
long ft_net_classify_direct_play_receive_result(
    const unsigned long *message_type,
    unsigned long unused_message_size,
    long receive_result)
{
    (void)unused_message_size;

    if ((unsigned long)receive_result == 0x8877001eu) {
        return 3140;
    }
    if ((unsigned long)receive_result == 0x80070057u) {
        return 3150;
    }
    if (receive_result != 0) {
        return 3160;
    }
    switch (*message_type) {
    case 49:
        g_FtDirectPlayStateByOffset4BAAF8 = 0;
        return 3210;
    case 257:
        g_FtDirectPlayStateByOffset4BAAF8 = 0;
        return 3200;
    default:
        return 1;
    }
}


/* Origine : 0x0045A440 ClassifyDirectPlayReceivePlayerResult. */
/*
 * Classe une reception joueur et retrouve son index dans la liste active.
 *
 * Parameters: player_index_out: index recevant le joueur trouve.
 *   message_buffer, message_size: valeurs transmises mais non lues.
 *   receive_result: resultat de Receive.
 *   player_id: identifiant DirectPlay de l emetteur.
 * Returns: 1 en cas de succes, ou code resultat traduit.
 */
long ft_net_classify_direct_play_receive_player_result(
    long *player_index_out,
    const void *message_buffer,
    unsigned long message_size,
    long receive_result,
    unsigned long player_id)
{
    long player_index;

    (void)message_buffer;
    (void)message_size;

    if (receive_result == (long)0x8877001Eu) {
        return 3080;
    }
    if (receive_result == (long)0x80070057u) {
        return 3090;
    }
    if (receive_result == (long)0x88770096u) {
        return 3100;
    }
    if (receive_result == (long)0x887700BEu) {
        return 3110;
    }
    if (receive_result != 0) {
        return 3120;
    }

    player_index = 0;
    while (player_index < g_net_active_direct_play_player_count) {
        if (g_net_active_direct_play_player_ids[player_index] == player_id &&
            g_net_active_direct_play_player_flags[player_index] == 1) {
            break;
        }
        ++player_index;
    }

    if (g_net_active_direct_play_player_flags[player_index] == 0) {
        return 3100;
    }
    if (player_index < g_net_active_direct_play_player_count) {
        *player_index_out = player_index;
        return 1;
    }
    return 3121;
}

/* Origine : 0x0045A4F0 DirectPlayConfigurationDialogProcedure. */
/*
 * Procedure du dialogue de configuration DirectPlay. Elle initialise les listes,
 * gere les commandes radio/session et ferme le dialogue apres creation ou jonction.
 *
 * Parameters:
 *   dialog: handle du dialogue reseau.
 *   message: message Win32 recu par la procedure.
 *   wparam: identifiant de commande et notification pour WM_COMMAND.
 *   lparam: parametre d'initialisation pour WM_INITDIALOG.
 * Returns: zero, comme dans le callback original.
 */
long FT_STDCALL ft_net_direct_play_configuration_dialog_procedure(
    FtAddress32 dialog,
    unsigned long message,
    FtAddress32 wparam,
    FtAddress32 lparam)
{
    long command_id;
    long selected_count;

    switch (message) {
    case 2:
        if (g_FtObservedAbsoluteData_004BAB00 != 0) {
            goto done;
        }
        ft_net_release_direct_play_dialog_combo_item_memory(dialog);
        (void)EndDialog(dialog, 0);
        return 0;

    case 272:
        (g_FtObservedAbsoluteData_0050F9E8) = lparam;
        ft_net_enumerate_direct_play_providers(dialog);
        return 0;

    case 273:
        if (g_FtObservedAbsoluteData_004BAB00 != 0) {
            goto done;
        }
        command_id = (long)(wparam & 0xffffu);
        switch (command_id) {
        case 1002:
            if (g_FtNetworkModeByOffset50F9E4 != 0) {
                ft_net_shutdown_direct_play_interface_for_active_network_mode();
            }
            g_FtNetworkModeByOffset50F9E4 = 2;
            (void)EndDialog(dialog, 1);
            return 0;

        case 1007:
            if (g_FtNetworkModeByOffset50F9E4 != 1) {
                goto done;
            }
            g_FtNetworkModeByOffset50F9E4 = 4;
            ft_net_join_selected_direct_play_session(dialog);
            (void)EndDialog(dialog, 1);
            return 0;

        case 1008:
            ft_net_shutdown_direct_play_interface_for_active_network_mode();
            g_FtNetworkModeByOffset50F9E4 = 1;
            ft_net_set_dialog_control_enabled(dialog, 1002, 0);
            ft_net_set_dialog_control_enabled(dialog, 1008, 0);
            ft_net_set_dialog_control_enabled(dialog, 1009, 0);
            ft_net_set_dialog_control_enabled(dialog, 1007, 0);
            g_FtObservedAbsoluteData_004BAB00 = 1;
            ft_net_enumerate_available_direct_play_sessions(dialog);
            g_FtObservedAbsoluteData_004BAB00 = 0;
            selected_count = SendDlgItemMessageA(dialog, 1004, 326, 0, 0);
            ft_net_set_dialog_control_enabled(dialog, 1002, 1);
            ft_net_set_dialog_control_enabled(dialog, 1008, 1);
            ft_net_set_dialog_control_enabled(dialog, 1009, 1);
            if (selected_count == -1 || selected_count == 0) {
                ft_net_set_dialog_control_enabled(dialog, 1007, 0);
            } else {
                ft_net_set_dialog_control_enabled(dialog, 1007, 1);
            }
            (void)SendDlgItemMessageA(dialog, 1004, 334, 0, 0);
            return 0;

        case 1009:
            if (g_FtNetworkModeByOffset50F9E4 != 0) {
                ft_net_shutdown_direct_play_interface_for_active_network_mode();
            }
            g_FtNetworkModeByOffset50F9E4 = 3;
            ft_net_create_direct_play_session_and_local_player(dialog);
            (void)EndDialog(dialog, 1);
            goto done;

        default:
            goto done;
        }

    default:
        goto done;
    }
done:
    return 0;
}


/* Origine : 0x0045A740 ShutdownDirectPlayInterfaceForActiveNetworkMode. */
/*
 * Destroy the local player, close and release the interface in modes 3/4/1.
 * Always clear the network mode. Parameters: none. Returns: 1.
 */
long ft_net_shutdown_direct_play_interface_for_active_network_mode(void)
{
    if (g_direct_play_interface != 0) {
        if (g_FtNetworkModeByOffset50F9E4 == 3 ||
            g_FtNetworkModeByOffset50F9E4 == 4 ||
            g_FtNetworkModeByOffset50F9E4 == 1) {
            g_direct_play_interface->vtable->destroy_player_24(
                g_direct_play_interface,
                g_direct_play_local_player_id);
            g_direct_play_interface->vtable->close_10(g_direct_play_interface);
            g_direct_play_interface->vtable->release_08(g_direct_play_interface);
            g_direct_play_interface = 0;
        }
    }

    g_FtNetworkModeByOffset50F9E4 = 0;
    return 1;
}

/* Origine : 0x0045A7B0 EnumerateDirectPlayProviders. */
/*
 * Enumere les fournisseurs et initialise les controles du dialogue.
 *
 * Parameters: dialog: handle du dialogue reseau.
 * Returns: 0.
 */
long ft_net_enumerate_direct_play_providers(FtAddress32 dialog)
{
    FtAddress32 callback_context[2];

    callback_context[0] = dialog;
    (void)call_direct_play_enumerate(
        ft_net_enumerate_direct_play_provider_callback,
        callback_context);
    (void)SendDlgItemMessageA(
        dialog,
        FT_PROVIDER_COMBO_ID,
        FT_CB_SETCURSEL,
        0,
        0);
    (void)ft_net_set_dialog_control_enabled(dialog, FT_PROVIDER_OPTION_CONTROL_ID, 0);
    (void)ft_net_set_dialog_control_enabled(dialog, FT_SESSION_OPTION_CONTROL_ID, 1);
    (void)ft_net_set_dialog_control_enabled(dialog, FT_NETWORK_MODE_CONTROL_ID, 1);
    return 0;
}


/* Origine : 0x0045A820 SetDialogControlEnabled. */
/*
 * Active ou desactive le controle enfant demande.
 *
 * Parameters: dialog: handle du dialogue.
 *   control_id: identifiant du controle enfant.
 *   enabled: etat transmis a EnableWindow.
 * Returns: resultat de EnableWindow.
 */
long ft_net_set_dialog_control_enabled(
    FtAddress32 dialog,
    long control_id,
    long enabled)
{
    return EnableWindow(GetDlgItem(dialog, control_id), enabled);
}


/* Origine : 0x0045A840 ReleaseDirectPlayDialogComboItemMemory. */
/* Releases the item-data memory of controls 1002 and 1003.
 * Parameters: dialog: handle du dialogue reseau. Returns: nothing.
 */
void ft_net_release_direct_play_dialog_combo_item_memory(FtAddress32 dialog)
{
    long network_mode_index;
    long network_mode_result;
    FtAddress32 network_mode_memory;
    long provider_index;
    long provider_memory;
    FtAddress32 memory_handle;

    network_mode_index = 0;
    for (;;) {
        network_mode_result = SendDlgItemMessageA(
            dialog,
            FT_NETWORK_MODE_CONTROL_ID,
            336,
            (FtAddress32)network_mode_index,
            0);
        if (network_mode_result == -1 || network_mode_result == 0) {
            break;
        }

        network_mode_memory = (FtAddress32)network_mode_result;
        ++network_mode_index;
        memory_handle = GlobalHandle(network_mode_memory);
        (void)GlobalUnlock(memory_handle);
        memory_handle = GlobalHandle(network_mode_memory);
        (void)GlobalFree(memory_handle);
    }

    provider_index = 0;
    for (;;) {
        provider_memory = SendDlgItemMessageA(
            dialog,
            FT_PROVIDER_COMBO_ID,
            336,
            (FtAddress32)provider_index,
            0);
        if (provider_memory == -1 || provider_memory == 0) {
            break;
        }

        memory_handle = GlobalHandle(provider_memory);
        ++provider_index;
        (void)GlobalUnlock(memory_handle);
        memory_handle = GlobalHandle(provider_memory);
        (void)GlobalFree(memory_handle);
    }
}


/* Origine : 0x0045A8D0 EnumerateDirectPlayProviderCallback. */
/* Adds matching providers to control 1003 and stores their GUID in a zeroed record.
 * Parameters: provider GUID/name, unused versions, context containing the dialog.
 * Returns: one to continue provider enumeration.
 */
long FT_STDCALL ft_net_enumerate_direct_play_provider_callback(
    const FtGuid *provider_guid,
    const char *provider_name,
    unsigned long major_version,
    unsigned long minor_version,
    void *context)
{
    FtDirectPlayProviderItemData *item_data;
    unsigned long *item_words;
    FtAddress32 dialog;
    long item_index;
    long word_index;

    dialog = *(const FtAddress32 *)context;
    if (provider_guid->data1 == 0x685BC400u) {
        item_index = SendDlgItemMessageA(
            dialog,
            FT_PROVIDER_COMBO_ID,
            FT_CB_ADDSTRING,
            0,
            (FtAddress32)provider_name);
        if (item_index != -1) {
            item_data = (FtDirectPlayProviderItemData *)GlobalLock(
                GlobalAlloc(FT_GLOBAL_ALLOC_FLAGS, sizeof(FtDirectPlayProviderItemData)));
            if (item_data != 0) {
                item_words = (unsigned long *)(void *)item_data;
                for (word_index = 0; word_index < 8; ++word_index)
                    item_words[word_index] = 0;
                item_data->provider_guid = *provider_guid;
                (void)SendDlgItemMessageA(
                    dialog,
                    FT_PROVIDER_COMBO_ID,
                    FT_CB_SETITEMDATA,
                    (FtAddress32)item_index,
                    (FtAddress32)item_data);
            }
        }
    }
    return 1;
}


/* Origine : 0x0045A960 CreateDirectPlay2AInterface. */
/*
 * Cree une interface DirectPlay et demande son interface IDirectPlay2A.
 *
 * Parameters: provider_guid: GUID du fournisseur choisi.
 *   direct_play_2a: adresse de sortie de l interface demandee.
 * Returns: HRESULT de creation ou de QueryInterface.
 */
long ft_net_create_direct_play2a_interface(
    const FtGuid *provider_guid,
    FtAddress32 *direct_play_2a)
{
    FtAddress32 direct_play;
    FtAddress32 queried_interface;
    long result;

    direct_play = 0;
    queried_interface = 0;
    result = call_direct_play_create(provider_guid, &direct_play, 0);
    if (result >= 0) {
        result = (*(FtUnknownVtable **)direct_play)->query_interface(
            direct_play,
            &IID_IDirectPlay2A,
            &queried_interface);
        if (result >= 0) {
            *direct_play_2a = queried_interface;
        }
    }
    if (direct_play != 0) {
        (void)(*(FtUnknownVtable **)direct_play)->release(
            direct_play);
    }
    return result;
}


/* Origine : 0x0045A9D0 JoinSelectedDirectPlaySession. */
/*
 * Opens the selected session from the session combo box and creates the local
 * DirectPlay player from the name typed in the player-name edit control.
 *
 * Parameters:
 *   dialog: dialog window handle used for the session combo and name edit.
 * Returns: zero.
 */
long ft_net_join_selected_direct_play_session(FtAddress32 dialog)
{
    FtDirectPlayName player_name;
    unsigned long local_player_id;
    char local_name[FT_JOIN_PLAYER_NAME_CAPACITY];
    long selected_index;
    FtAddress32 session_guid_address;
    unsigned long *description_words;
    int word_index;

    selected_index = SendDlgItemMessageA(
        dialog,
        FT_SESSION_COMBO_ID,
        FT_CB_GETCURSEL,
        0,
        0);
    if (selected_index == -1) {
        goto done;
    }

    session_guid_address = (FtAddress32)SendDlgItemMessageA(
        dialog,
        FT_SESSION_COMBO_ID,
        FT_CB_GETITEMDATA,
        (FtAddress32)selected_index,
        0);

    description_words = (unsigned long *)(void *)&(*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938);
    for (word_index = 0; word_index < 20; ++word_index) {
        description_words[word_index] = 0;
    }
    (*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938).size = sizeof(FtDirectPlaySessionDescription);
    (*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938).instance_guid =
        *(const FtGuid *)session_guid_address;

    if (((FtDirectPlayJoinInterface *)(FtAddress32)g_direct_play_interface)->vtable->open_60(
            (FtAddress32)g_direct_play_interface,
            &(*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938),
            1) < 0) {
        goto done;
    }

    GetDlgItemTextA(
        dialog,
        FT_PLAYER_NAME_EDIT_ID,
        local_name,
        FT_JOIN_PLAYER_NAME_CAPACITY);
    strcpy(g_direct_play_player_name_buffer, local_name);

    memset(&player_name, 0, sizeof(player_name));
    player_name.size = sizeof(FtDirectPlayName);
    player_name.short_name = local_name;

    if (((FtDirectPlayJoinInterface *)(FtAddress32)g_direct_play_interface)->vtable->create_player_18(
            (FtAddress32)g_direct_play_interface,
            &local_player_id,
            &player_name,
            0,
            0,
            0,
            0) >= 0) {
        g_direct_play_local_player_id = local_player_id;
    }

done:
    return 0;
}


/* Origine : 0x0045AB00 CreateDirectPlaySessionAndLocalPlayer. */
/*
 * Cree une session DirectPlay avec le nom saisi, puis cree le joueur local
 * avec le nom joueur du dialogue.
 *
 * Parameters:
 *   dialog: handle du dialogue reseau contenant les champs provider, session et joueur.
 * Returns: zero.
 */
long ft_net_create_direct_play_session_and_local_player(FtAddress32 dialog)
{
    FtGuid provider_guid;
    char session_name[FT_DIRECTPLAY_TEXT_CAPACITY];
    char player_name_text[FT_DIRECTPLAY_TEXT_CAPACITY];
    unsigned long local_player_id;
    FtDirectPlayName player_name;
    long provider_index;
    FtAddress32 provider_guid_address;
    unsigned long *description_words;
    int word_index;

    provider_index = SendDlgItemMessageA(
        dialog,
        FT_PROVIDER_COMBO_ID,
        FT_CB_GETCURSEL,
        0,
        0);
    if (provider_index == -1) {
        goto done;
    }

    provider_guid_address = (FtAddress32)SendDlgItemMessageA(
        dialog,
        FT_PROVIDER_COMBO_ID,
        FT_CB_GETITEMDATA,
        (FtAddress32)provider_index,
        0);
    if (provider_guid_address == (FtAddress32)-1 || provider_guid_address == 0) {
        goto done;
    }

    provider_guid = *(const FtGuid *)provider_guid_address;
    (void)ft_net_create_direct_play2a_interface(&provider_guid, (FtAddress32 *)&g_direct_play_interface);

    GetDlgItemTextA(
        dialog,
        FT_SESSION_NAME_EDIT_ID,
        session_name,
        FT_DIRECTPLAY_TEXT_CAPACITY);

    description_words = (unsigned long *)(void *)&(*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938);
    for (word_index = 0; word_index < 20; ++word_index) {
        description_words[word_index] = 0;
    }
    (*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938).size = sizeof(FtDirectPlaySessionDescription);
    (*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938).flags = 68;
    (*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938).application_guid =
        *g_direct_play_application_guid_pointer;
    (*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938).max_players = FT_DIRECTPLAY_MAX_PLAYERS;
    (*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938).session_name_a = session_name;

    if (((FtDirectPlayCreateSessionInterface *)(FtAddress32)g_direct_play_interface)->vtable->open_60(
            (FtAddress32)g_direct_play_interface,
            &(*(FtDirectPlaySessionDescription *)(void *)g_FtObservedAbsoluteData_0050F938),
            FT_DIRECTPLAY_SESSION_OPEN_CREATE) < 0) {
        goto done;
    }

    GetDlgItemTextA(
        dialog,
        FT_PLAYER_NAME_EDIT_ID,
        player_name_text,
        FT_DIRECTPLAY_TEXT_CAPACITY);

    memset(&player_name, 0, sizeof(player_name));
    player_name.size = sizeof(FtDirectPlayName);
    player_name.short_name = player_name_text;

    if (((FtDirectPlayCreateSessionInterface *)(FtAddress32)g_direct_play_interface)->vtable->create_player_18(
            (FtAddress32)g_direct_play_interface,
            &local_player_id,
            &player_name,
            0,
            0,
            0,
            0) >= 0) {
        g_direct_play_local_player_id = local_player_id;
    }

done:
    return 0;
}


/* Origine : 0x0045AC80 EnumerateAvailableDirectPlaySessions. */
/*
 * Enumere les sessions disponibles pour le fournisseur selectionne.
 *
 * Parameters: dialog: handle du dialogue contenant les listes fournisseur et session.
 * Returns: 0.
 */
long ft_net_enumerate_available_direct_play_sessions(
    FtAddress32 dialog)
{
    FtDirectPlaySessionDescription description;
    FtGuid provider_guid;
    long provider_index;
    FtAddress32 provider_guid_address;
    FtDirectPlaySessionInterface *direct_play;

    provider_index = SendDlgItemMessageA(
        dialog,
        FT_PROVIDER_COMBO_ID,
        FT_CB_GETCURSEL,
        0,
        0);
    if (provider_index == -1) {
        goto done;
    }

    provider_guid_address = (FtAddress32)SendDlgItemMessageA(
        dialog,
        FT_PROVIDER_COMBO_ID,
        FT_CB_GETITEMDATA,
        (FtAddress32)provider_index,
        0);
    if (provider_guid_address == (FtAddress32)-1 ||
        provider_guid_address == 0) {
        goto done;
    }

    provider_guid = *(const FtGuid *)provider_guid_address;
    (void)ft_net_create_direct_play2a_interface(
        &provider_guid,
        (FtAddress32 *)&g_direct_play_interface);

    memset(&description, 0, sizeof(description));
    description.size = sizeof(description);
    description.application_guid =
        *g_direct_play_application_guid_pointer;

    (void)SendDlgItemMessageA(
        dialog,
        FT_SESSION_COMBO_ID,
        FT_CB_RESETCONTENT,
        0,
        0);

    direct_play = (FtDirectPlaySessionInterface *)
        (FtAddress32)g_direct_play_interface;
    (void)direct_play->vtable->enum_sessions_34(
        (FtAddress32)g_direct_play_interface,
        &description,
        0,
        ft_net_enumerate_direct_play_session_callback,
        dialog,
        1);

done:
    return 0;
}


/* Origine : 0x0045AD70 EnumerateDirectPlaySessionCallback. */
/* Adds a session name and its instance GUID to control 1004.
 * Parameters: session description, unused timeout, enumeration flags, dialog.
 * Returns: zero when flag bit 0 is set, otherwise one to continue enumeration.
 */
long FT_STDCALL ft_net_enumerate_direct_play_session_callback(
    const FtDirectPlaySessionDescription *session,
    FtAddress32 timeout,
    unsigned long flags,
    FtAddress32 dialog)
{
    long item_index;
    FtGuid *instance_guid;

    (void)timeout;
    if ((flags & 1) != 0)
        return 0;

    item_index = SendDlgItemMessageA(
        dialog,
        FT_SESSION_COMBO_ID,
        FT_CB_ADDSTRING,
        0,
        (FtAddress32)session->session_name_a);
    if (item_index != -1) {
        instance_guid = (FtGuid *)GlobalLock(
            GlobalAlloc(FT_GLOBAL_ALLOC_FLAGS, sizeof(FtGuid)));
        if (instance_guid != 0) {
            *instance_guid = session->instance_guid;
            (void)SendDlgItemMessageA(
                dialog,
                FT_SESSION_COMBO_ID,
                FT_CB_SETITEMDATA,
                (FtAddress32)item_index,
                (FtAddress32)instance_guid);
        }
    }
    return 1;
}


/* Origine : 0x0045AE00 EnumerateDirectPlayPlayerCallback. */
/*
 * Ajoute l identifiant et le nom du joueur a la liste enumeree.
 *
 * Parameters: player_id: identifiant DirectPlay du joueur.
 *   player_type, flags, context: arguments du callback non utilises.
 *   player_name: nom dont short_name est copie dans le record de 100 octets.
 * Returns: 1 pour poursuivre l enumeration, y compris si les 23 places sont prises.
 */
long FT_STDCALL ft_net_enumerate_direct_play_player_callback(
    unsigned long player_id,
    unsigned long player_type,
    const FtDirectPlayName *player_name,
    unsigned long flags,
    void *context)
{
    (void)player_type;
    (void)flags;
    (void)context;

    if (g_app_enumerated_direct_play_player_count == 23) {
        return 1;
    }

    g_app_enumerated_direct_play_player_ids[g_app_enumerated_direct_play_player_count] = player_id;
    strcpy(
        (char *)(g_app_enumerated_direct_play_player_names +
            g_app_enumerated_direct_play_player_count * 100),
        player_name->short_name);
    g_app_enumerated_direct_play_player_active[g_app_enumerated_direct_play_player_count++] = 1;
    return 1;
}



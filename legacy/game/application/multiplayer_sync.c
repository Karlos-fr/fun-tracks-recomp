/* Audit 2026-10-17: reconstructed bodies 0x0040CDD0-0x0040E5EA inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Multiplayer session setup and runtime synchronization.
 * Probable original group: 0x0040CE00-0x0040DFE0; object boundary unproven.
 * Session reset, four setup stages and runtime synchronization. MSVC 4.2 /O2 /G5.
 */
#include "application/multiplayer_sync.h"
#include <stdio.h>
#include <string.h>

/* Body order stage 2, broadcast, stage 1 preserves both exact routines under MSVC 4.2.
 * Comparison: reconstruction/historical/0040DFE0/summary.json. */

/* Packed session views: word/byte offsets follow the observed network layout. */
#define FT_LONG_AT(base, offset) (*(long *)((unsigned char *)(base) + (offset)))
#define FT_DWORD_AT(base, offset) FT_LONG_AT(base, offset)
#define FT_WORD_AT(base, offset) (*(short *)((unsigned char *)(base) + (offset)))
#define FT_BYTE_AT(base, offset) (*((unsigned char *)(base) + (offset)))
#define FT_PACKET g_FtSessionRuntimeStatePartial5C30E0
#define FT_SBYTE_AT(base, offset) (*(signed char *)((unsigned char *)(base) + (offset)))
#define FT_PARTICIPANT_BYTE_OFFSET(index) (((index) + (((((index) << 8) + (index)) * 9) * 2)) * 4)
#define FT_VIEW_BYTE_OFFSET(index) ((((((index) * 8) - (index)) * 4) + (index)) << 4)


/* Origine : 0x0040CDD0 ResetSessionSelectionState. */
/* Clears session entry flags and restores the selection counters.
 * Parameters: unused, ignored by the original routine.
 * Returns: nothing. */
void ft_app_reset_session_selection_state(void *unused)
{
    (void)unused;
    memset(g_net_session_player_ready_flags, 0, 23 * sizeof(long));
    g_net_session_poll_tick_count[0] = 0;
    g_net_session_ready_resend_tick_count[0] = 0;
    g_net_session_host_player_index = -1;
    g_net_session_assigned_player_number[0] = 0;
}






/* Origine : 0x0040CE00 ExchangeDirectPlaySession. */
/*
 * Advances the roster exchange for session state 3 or the selection exchange
 * for state 4. The session record has packed fields at the observed offsets.
 *
 * Parameters:
 *   session_state: state, selection flag and active player count slots.
 *   session_record: packed session and player information.
 * Returns: changed flag for state 3, zero for state 4, incoming state otherwise.
 */
long ft_app_exchange_direct_play_session(long *session_state, unsigned char *session_record)
{
    long active_player_index;
    long state_value;
    unsigned long message_size;
    long received_player_index;
    FtRosterProgress roster_progress;
    FtSessionSelectionPacket selection_packet;
    FtSessionRosterPacket roster_packet;
    long remaining_players;
    long next_player_index;
    long receive_result;
    long *player_flags;
    long next_refresh_count;
    long active_player_count;
    long active_flag_count;
    long *roster_destination;
    long *roster_source;
    char *name_source;
    char *name_destination;

    state_value = session_state[0];
    if (state_value == 3) {
        next_refresh_count = g_net_session_poll_tick_count[0];
        active_flag_count = 0;
        next_refresh_count++;
        roster_progress.changed = active_flag_count;
        g_net_session_poll_tick_count[0] = next_refresh_count;
        if (next_refresh_count <= 5) {
            goto roster_return;
        }

        message_size = 1024;
        g_net_session_poll_tick_count[0] = 0;
        ft_net_refresh_direct_play_player_list();
        remaining_players = g_net_active_direct_play_player_count;
        if (remaining_players > 0) {
            player_flags = g_net_active_direct_play_player_flags;
            do {
                if (*player_flags == 1) {
                    active_flag_count++;
                }
                player_flags++;
                remaining_players--;
            } while (remaining_players != 0);
        }

        if (session_state[3] != active_flag_count) {
            roster_progress.changed = 1;
        }
        session_state[3] = active_flag_count;
        active_player_index = 0;
        if (g_net_active_direct_play_player_count > 0) {
            do {
                next_player_index = active_player_index + 1;
                *(long *)g_FtObservedAbsoluteData_004BFB50 = 1;
                *(long *)(g_FtObservedAbsoluteData_004BFB50 + 4) = next_player_index;
                message_size = 8;
                ft_net_send_direct_play_message(active_player_index, g_FtObservedAbsoluteData_004BFB50, 8);
                active_player_index = next_player_index;
            } while (active_player_index < g_net_active_direct_play_player_count);
        }

        roster_packet.message_type = 6;
        roster_packet.session_field_153 = *(long *)(session_record + 339);
        *(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 200) = roster_packet.session_field_153;
        /* This header/cursor order keeps one record base and the four
         * original cursor registers with MSVC 4.2. */
        roster_packet.session_field_14 = *(long *)(session_record + 20);
        roster_packet.session_field_f3 = *(long *)(session_record + 243);
        roster_packet.session_field_0c = *(long *)(session_record + 12);
        roster_packet.active_player_count = session_state[3];

        name_source = (char *)session_record + 108;
        name_destination = roster_packet.player_names[0];
        roster_progress.record_end_field = (long *)(session_record + 351);
        /* The last header word is record+8, relative to the saved table base. */
        roster_packet.session_field_08 =
            *(long *)((char *)roster_progress.record_end_field - 343);
        roster_source = roster_progress.record_end_field;
        roster_destination = roster_packet.player_fields_15f;
        do {
            /* Read the three source words before writing the packet, as in
             * the original; the consumed scalar locals carry these snapshots. */
            active_player_count = roster_source[0];
            remaining_players = *(long *)((unsigned char *)roster_source - 323);
            receive_result = *(long *)((unsigned char *)roster_source - 44);
            /* Reverse stores to the disjoint tables retain the original input
             * load order; the remaining store scheduling is not exact. */
            roster_destination[16] = receive_result;
            roster_destination[8] = remaining_players;
            roster_destination[0] = active_player_count;
            sprintf(name_destination, "%s", name_source);
            name_source += 15;
            name_destination += 15;
            roster_source++;
            roster_destination++;
        } while (roster_destination < roster_packet.player_fields_1c);

        active_player_index = 0;
        if (g_net_active_direct_play_player_count > 0) {
            do {
                if (g_net_active_direct_play_player_flags[active_player_index] == 1) {
                    message_size = 244;
                    ft_net_send_direct_play_message(active_player_index, &roster_packet, 244);
                }
                active_player_index++;
            } while (active_player_index < g_net_active_direct_play_player_count);
        }

        message_size = 1024;
        receive_result = ft_net_receive_direct_play_message(&received_player_index,
                                                  g_FtObservedAbsoluteData_004BFB50,
                                                  &message_size, 1);
        *roster_progress.record_end_field = 2;
        if (receive_result == 1 &&
            *(long *)g_FtObservedAbsoluteData_004BFB50 == 7) {
            *(long *)(session_record + received_player_index * 4 + 32) =
                *(long *)(g_FtObservedAbsoluteData_004BFB50 + 4);
            *(long *)(session_record + received_player_index * 4 + 355) =
                *(long *)(g_FtObservedAbsoluteData_004BFB50 + 8);
            sprintf((char *)session_record + received_player_index * 15 + 123,
                    "%s",
                    g_FtObservedAbsoluteData_004BFB50 + 12);
        }
roster_return:
        return roster_progress.changed;
    }

    if (state_value == 4) {
        g_net_session_poll_tick_count[0]++;
        active_player_index = 0;
        ft_net_refresh_direct_play_player_list();
        g_net_session_assigned_player_number[0] = 0;
        if (g_net_session_poll_tick_count[0] > 5) {
            active_player_count = g_net_active_direct_play_player_count;
            g_net_session_poll_tick_count[0] = 0;
            if (active_player_count > 0) {
                name_source = (char *)session_record + 108;
                do {
                    /* Valeur par defaut de la reception: compteur EBX de l iteration. */
                    received_player_index = active_player_index;
                    message_size = 1024;
                    receive_result = ft_net_receive_direct_play_message(&received_player_index,
                                                              g_FtObservedAbsoluteData_004BFB50,
                                                              &message_size, 1);
                    if (receive_result == 1 &&
                        *(long *)g_FtObservedAbsoluteData_004BFB50 == 1 &&
                        g_net_session_host_player_index == -1) {
                        g_net_session_host_player_index = received_player_index;
                        g_net_session_assigned_player_number[0] =
                            *(long *)(g_FtObservedAbsoluteData_004BFB50 + 4);
                        session_state[2] = 1;
                    }

                    selection_packet.session_field_1c = *(long *)(session_record + 28);
                    selection_packet.message_type = 7;
                    selection_packet.value_two = 2;
                    sprintf(selection_packet.player_name, "%s", name_source);
                    message_size = 27;
                    ft_net_send_direct_play_message(g_net_session_host_player_index,
                                          &selection_packet, 27);
                    active_player_index++;
                } while (active_player_index < g_net_active_direct_play_player_count);
            }
        }
        return 0;
    }
    /* L ASM garde EAX quand l etat entrant ne vaut ni 3 ni 4. */
    return state_value;
}

/* Origine : 0x0040D140 ProcessMultiplayerSyncStage2. */
/*
 * Exchanges stage-two multiplayer setup packets and copies the received player
 * data into the supplied session state.
 *
 * Parameters:
 *   state: stage controller whose first DWORD selects the receive/send branch.
 *   session_state: destination block updated from the stage-two packet.
 * Returns: nothing.
 */
void ft_app_process_multiplayer_sync_stage2(void *state, void *session_state)
{
    unsigned long message_size;
    long player_index;
    long i;
    unsigned char *packet;
    unsigned char *destination;
    unsigned char *name_source;
    long remapped_index;
    long *value_source;

    packet = g_FtObservedAbsoluteData_004C0B50;

    if (*(long *)state == 3) {
        message_size = 1024;
        ft_net_receive_direct_play_message(&player_index, packet, &message_size, 1);
        *(long *)g_FtObservedAbsoluteData_004C0B50 = 8;
        message_size = 4;
        i = 0;
        if (g_net_active_direct_play_player_count > 0) {
            do {
                ft_net_send_direct_play_message(i, packet, message_size);
                ++i;
            } while (i < g_net_active_direct_play_player_count);
        }
        FT_LONG_AT(state, 8) = 2;
    }

    if (*(long *)state == 4) {
        ft_net_refresh_direct_play_player_list();
        player_index = g_net_session_host_player_index;
        message_size = 1024;
        if (ft_net_receive_direct_play_message(&player_index, packet, &message_size, 0) == 1) {
            if (*(long *)packet == 6) {
                (*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)) = FT_LONG_AT(packet, 20);
                FT_LONG_AT(state, 12) = FT_LONG_AT(packet, 24);
                i = 0;
                if ((*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)) > 0) {
                    /* The three word tables start at packet offsets 28, 60 and 92. */
                    value_source = (long *)(packet + 28);
                    name_source = packet + 124;
                    destination = (unsigned char *)session_state;
                    do {
                        if (ft_app_swap_zero_and_selected_session_entry_index(i) != 0) {
                            remapped_index = ft_app_swap_zero_and_selected_session_entry_index(i);
                            FT_LONG_AT(destination, remapped_index * 4 + 351) =
                                value_source[0];
                            remapped_index = ft_app_swap_zero_and_selected_session_entry_index(i);
                            FT_LONG_AT(destination, remapped_index * 4 + 28) =
                                value_source[8];
                            sprintf(
                                (char *)(destination +
                                    ft_app_swap_zero_and_selected_session_entry_index(i) * 15 + 108),
                                "%s",
                                name_source);
                        }
                        FT_LONG_AT(destination,
                            ft_app_swap_zero_and_selected_session_entry_index(i) * 4 + 307) =
                            value_source[16];
                        ++value_source;
                        name_source += 15;
                        ++i;

                    } while (i < (*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)));
                } else {
                    destination = (unsigned char *)session_state;
                }

                FT_LONG_AT(destination, 339) = (*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8));
                FT_LONG_AT(destination, 8) = FT_LONG_AT(packet, 16);
                FT_LONG_AT(destination, 243) = FT_LONG_AT(packet, 4);
                FT_LONG_AT(destination, 12) = FT_LONG_AT(packet, 8);
                FT_LONG_AT(destination, 20) = FT_LONG_AT(packet, 12);
            }

            if (*(long *)packet == 8) {
                FT_LONG_AT(state, 8) = 2;
            }
        }
    }
}




/* Origine : 0x0040D310 ProcessMultiplayerSyncStage3. */
/*
 * Completes the third multiplayer synchronization stage by collecting player
 * acknowledgements and advancing the supplied state block.
 *
 * Parameters:
 *   state: stage controller whose first DWORD selects the branch and +8 stores
 *     the next stage.
 * Returns: nothing.
 */
void ft_app_process_multiplayer_sync_stage3(void *state)
{
    long player;
    long player_index;
    unsigned long message_size;
    long ready_count;

    if (*(long *)state == 3) {
        player = 0;
        (*(long *)g_FtObservedAbsoluteData_004C1B50) = 0;
        if (g_net_active_direct_play_player_count > 0) {
            do {
                if (g_net_active_direct_play_player_flags[player] != 0) {
                    player_index = player;
                    message_size = 1024;
                    if (ft_net_receive_direct_play_message(
                            &player_index,
                            &(*(long *)g_FtObservedAbsoluteData_004C1B50),
                            &message_size,
                            0) == 1) {
                        do {
                            if ((*(long *)g_FtObservedAbsoluteData_004C1B50) == 9) {
                                g_net_session_player_ready_flags[player_index] = 1;
                            }

                            (*(long *)g_FtObservedAbsoluteData_004C1B50) = 0;
                            player_index = player;
                            message_size = 1024;
                        } while (ft_net_receive_direct_play_message(
                                     &player_index,
                                     &(*(long *)g_FtObservedAbsoluteData_004C1B50),
                                     &message_size,
                                     0) == 1);
                    }
                }
                ++player;
            } while (g_net_active_direct_play_player_count > player);
        }

        ready_count = 0;
        for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
            if (g_net_session_player_ready_flags[player] == 1) {
                ++ready_count;
            }
        }

        if (g_net_active_direct_play_player_count == ready_count) {
            (*(long *)g_FtObservedAbsoluteData_004C1B50) = 10;
            message_size = 4;
            /* The scan index now holds the number of players scanned. */
            player_index = player;
            for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
                ft_net_send_direct_play_message(player, &(*(long *)g_FtObservedAbsoluteData_004C1B50), message_size);
            }
            *(long *)((unsigned char *)state + 8) = 3;
            if (g_net_active_direct_play_player_count > 0) {
                long *flag = g_net_session_player_ready_flags;
                long count;
                /* Countdown form emits the original rep stosd. */
                for (count = g_net_active_direct_play_player_count; count > 0; --count) *flag++ = 0;
            }
            return;
        }
    } else if (*(long *)state == 4) {
        ++g_net_session_ready_resend_tick_count[0];
        if (g_net_session_ready_resend_tick_count[0] > 5) {
            g_net_session_ready_resend_tick_count[0] = 0;
            message_size = 4;
            (*(long *)g_FtObservedAbsoluteData_004C1B50) = 9;
            ft_net_send_direct_play_message(
                g_net_session_host_player_index,
                &(*(long *)g_FtObservedAbsoluteData_004C1B50),
                4);
        }

        player_index = g_net_session_host_player_index;
        message_size = 1024;
        if (ft_net_receive_direct_play_message(
                &player_index,
                &(*(long *)g_FtObservedAbsoluteData_004C1B50),
                &message_size,
                0) == 1) {
            if ((*(long *)g_FtObservedAbsoluteData_004C1B50) == 10 &&
                player_index == g_net_session_host_player_index) {
                *(long *)((unsigned char *)state + 8) = 3;
            }
        }
    }
}



/* Origine : 0x0040D500 ProcessMultiplayerSyncStage4. */
/*
 * Completes the fourth multiplayer synchronization stage by collecting player
 * acknowledgements and advancing the supplied state block.
 *
 * Parameters:
 *   state: stage controller whose first DWORD selects the branch and +8 stores
 *     the next stage.
 * Returns: nothing.
 */
void ft_app_process_multiplayer_sync_stage4(void *state)
{
    long player;
    long player_index;
    unsigned long message_size;
    long ready_count;
    long result;

    if (*(long *)state == 3) {
        player = 0;
        (*(long *)g_FtObservedAbsoluteData_004C2B50) = 0;
        if (g_net_active_direct_play_player_count > 0) {
            do {
                if (g_net_active_direct_play_player_flags[player] != 0) {
                    player_index = player;
                    message_size = 1024;
                    result = ft_net_receive_direct_play_message(
                            &player_index,
                            &(*(long *)g_FtObservedAbsoluteData_004C2B50),
                            &message_size,
                            0);
                    while (result == 1) {
                        if ((*(long *)g_FtObservedAbsoluteData_004C2B50) == 3) {
                            g_net_session_player_ready_flags[player_index] = 1;
                        }

                        (*(long *)g_FtObservedAbsoluteData_004C2B50) = 0;
                        player_index = player;
                        message_size = 1024;
                        result = ft_net_receive_direct_play_message(
                                     &player_index,
                                     &(*(long *)g_FtObservedAbsoluteData_004C2B50),
                                     &message_size,
                                     0);
                    }
                }
                ++player;
            } while (g_net_active_direct_play_player_count > player);
        }

        ready_count = 0;
        for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
            if (g_net_session_player_ready_flags[player] == 1) {
                ++ready_count;
            }
        }

        if (g_net_active_direct_play_player_count == ready_count) {
            (*(long *)g_FtObservedAbsoluteData_004C2B50) = 4;
            player_index = player;
            message_size = 4;
            for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
                ft_net_send_direct_play_message(player, &(*(long *)g_FtObservedAbsoluteData_004C2B50), message_size);
            }
            *(long *)((unsigned char *)state + 8) = 4;
            return;
        }
    } else if (*(long *)state == 4) {
        ++g_net_session_ready_resend_tick_count[0];
        if (g_net_session_ready_resend_tick_count[0] > 10) {
            g_net_session_ready_resend_tick_count[0] = 0;
            message_size = 4;
            (*(long *)g_FtObservedAbsoluteData_004C2B50) = 3;
            ft_net_send_direct_play_message(
                g_net_session_host_player_index,
                &(*(long *)g_FtObservedAbsoluteData_004C2B50),
                4);
        }

        player_index = g_net_session_host_player_index;
        message_size = 1024;
        result = ft_net_receive_direct_play_message(
                &player_index,
                &(*(long *)g_FtObservedAbsoluteData_004C2B50),
                &message_size,
                0);
        if (result == 1) {
            if ((*(long *)g_FtObservedAbsoluteData_004C2B50) == 4 &&
                player_index == g_net_session_host_player_index) {
                *(long *)((unsigned char *)state + 8) = 4;
            }
        }
    }
}





/* Origine : 0x0040D6E0 UpdateMultiplayerSyncStateMachine. */
/*
 * Receives multiplayer synchronization packets, updates per-session records,
 * remaps session entry indices when required, and mirrors packet pose/state data
 * into the caller-provided view table.
 *
 * Parameters:
 *   state: state-machine block; its first DWORD selects branch 3 or 4.
 *   session_records: large per-participant state table updated from packets.
 *   view_records: compact per-participant view table updated from packet poses.
 *   field_a: low word of the caller's frame time, stored at record offset 1572.
 *   field_b: high word of that time, stored at record offset 1576 (004171F0).
 * Returns: nothing.
 */
void ft_app_update_multiplayer_sync_state_machine(
    void *state,
    void *session_records,
    void *view_records,
    long field_a,
    long field_b)
{

    unsigned long message_size;
    long player;
    int player_index;
    long entry_index;
    unsigned char *session_base;
    unsigned char *packet;
    short packet_field;
    unsigned char *view;
    unsigned char *record;

    if (*(long *)state == 3) {
        session_base = (unsigned char *)session_records;
        FT_DWORD_AT(g_FtObservedAbsoluteData_004C3B50, 0) = 0;
        /* Preserve the original immediate zero store before the player loop. */
        player = 0;
        if (g_net_active_direct_play_player_count <= 0) {
            return;
        }

        do {
            if (g_net_active_direct_play_player_flags[player] != 0) {
                message_size = 1024;
                player_index = player;
                if (ft_net_receive_direct_play_message(
                        &player_index,
                        g_FtObservedAbsoluteData_004C3B50,
                        &message_size,
                        0) == 1) {
                    do {
                        g_FtObservedAbsoluteData_005C3230 = g_FtObservedAbsoluteData_004C3B50;
                        if (FT_DWORD_AT(g_FtObservedAbsoluteData_004C3B50, 0) == 5) {
                            entry_index = FT_WORD_AT(g_FtObservedAbsoluteData_004C3B50, 4);
                            if (entry_index >= 0 && (*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)) > entry_index) {
                                record = session_base + FT_PARTICIPANT_BYTE_OFFSET(entry_index);
                                *(double *)(record + 8) = *(double *)(g_FtObservedAbsoluteData_004C3B50 + 12);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(record + 264) = *(double *)(packet + 20);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(record + 272) = *(double *)(packet + 28);
                                packet_field = FT_WORD_AT(g_FtObservedAbsoluteData_005C3230, 6);
                                /* Keep both signed paths: the original emits JL then JLE. */
                                if (packet_field < 0 || packet_field > 0) {
                                    FT_DWORD_AT(record, 18500) = packet_field;
                                }
                                packet_field = FT_WORD_AT(g_FtObservedAbsoluteData_005C3230, 8);
                                if (packet_field != 0) {
                                    g_app_pending_multiplayer_event_code = packet_field;
                                    g_app_pending_multiplayer_participant_index =
                                        (short)ft_app_swap_zero_and_selected_session_entry_index(FT_WORD_AT(g_FtObservedAbsoluteData_005C3230, 10));
                                }
                                view = (unsigned char *)view_records + FT_VIEW_BYTE_OFFSET(entry_index);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 40) = *(double *)(packet + 36);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 48) = *(double *)(packet + 44);
                                *(double *)(view + 64) = *(double *)(view + 56);
                                *(double *)(view + 88) = *(double *)(view + 80);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 56) = *(double *)(packet + 52);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 80) = *(double *)(packet + 60);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                /* Native double transfers still emit high-word-first integer MOVs.
                                 * Reload the shared packet pointer between destination fields. */
                                *(double *)(view + 104) = *(double *)(packet + 52);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                /* This split keeps the measured MSVC copy allocation. */
                                FT_DWORD_AT(view, 116) = FT_DWORD_AT(packet, 64);
                                FT_DWORD_AT(view, 112) = FT_DWORD_AT(packet, 60);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 120) = *(double *)(packet + 68);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 128) = *(double *)(packet + 76);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 152) = *(double *)(packet + 84);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 160) = *(double *)(packet + 92);
                                FT_DWORD_AT(view, 168) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 197);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 172) = *(double *)(packet + 100);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 196) = *(double *)(packet + 108);
                                FT_DWORD_AT(view, 212) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 192);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 216) = *(double *)(packet + 116);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 440) = *(double *)(packet + 124);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 448) = *(double *)(packet + 132);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(view + 456) = *(double *)(packet + 140);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(record + 160) = *(double *)(packet + 156);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(record + 144) = *(double *)(packet + 148);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(record + 932) = *(double *)(packet + 164);
                                FT_DWORD_AT(record, 928) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 194);
                                FT_DWORD_AT(record, 1320) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 195);
                                FT_DWORD_AT(record, 1448) = FT_DWORD_AT(g_FtObservedAbsoluteData_005C3230, 172);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(record + 184) = *(double *)(packet + 176);
                                packet = g_FtObservedAbsoluteData_005C3230;
                                *(double *)(record + 192) = *(double *)(packet + 184);
                                FT_DWORD_AT(record, 1376) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 196);
                                *(double *)(record + 1564) = *(double *)(record + 1556);
                                *(double *)(record + 1580) = *(double *)(record + 1572);
                                FT_DWORD_AT(record, 1576) = field_b;
                                FT_DWORD_AT(record, 1572) = field_a;
                                if (FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 193) != FT_DWORD_AT(record, 1340)) {
                                    if (FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 193) != 0) {
                                        FT_DWORD_AT(record, 1360) = 1;
                                    }
                                    FT_DWORD_AT(record, 1340) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 193);
                                } else {
                                    FT_DWORD_AT(record, 1360) = 0;
                                }
                                FT_DWORD_AT(record, 18504) = 1;
                            }
                        }

                        player_index = player;
                        message_size = 1024;
                    } while (ft_net_receive_direct_play_message(
                                 &player_index,
                                 g_FtObservedAbsoluteData_004C3B50,
                                 &message_size,
                                 0) == 1);
                }
            }
            ++player;
        } while (player < g_net_active_direct_play_player_count);
        return;
    }

    if (*(long *)state == 4) {
        session_base = (unsigned char *)session_records;
        player_index = g_net_session_host_player_index;
        FT_DWORD_AT(g_FtObservedAbsoluteData_004C3B50, 0) = 0;
        message_size = 1024;
        if (ft_net_receive_direct_play_message(
                &player_index,
                g_FtObservedAbsoluteData_004C3B50,
                &message_size,
                0) != 1) {
            return;
        }

        do {
            if (g_net_session_host_player_index != player_index) {
                return;
            }

            g_FtObservedAbsoluteData_005C3230 = g_FtObservedAbsoluteData_004C3B50;
            if (FT_DWORD_AT(g_FtObservedAbsoluteData_004C3B50, 0) == 5) {
                entry_index = ft_app_swap_zero_and_selected_session_entry_index(
                    FT_WORD_AT(g_FtObservedAbsoluteData_004C3B50, 4));
                if (entry_index > 0 && entry_index < (*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8))) {
                    record = session_base + FT_PARTICIPANT_BYTE_OFFSET(entry_index);
                    *(double *)(record + 8) = *(double *)(g_FtObservedAbsoluteData_005C3230 + 12);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(record + 264) = *(double *)(packet + 20);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(record + 272) = *(double *)(packet + 28);
                    packet_field = FT_WORD_AT(g_FtObservedAbsoluteData_005C3230, 6);
                    /* Same signed paths as state 3; zero leaves this field untouched. */
                    if (packet_field < 0 || packet_field > 0) {
                        FT_DWORD_AT(record, 18500) = packet_field;
                    }
                    packet_field = FT_WORD_AT(g_FtObservedAbsoluteData_005C3230, 8);
                    if (packet_field != 0) {
                        g_app_pending_multiplayer_event_code = packet_field;
                        g_app_pending_multiplayer_participant_index =
                            (short)ft_app_swap_zero_and_selected_session_entry_index(FT_WORD_AT(g_FtObservedAbsoluteData_005C3230, 10));
                    }
                    view = (unsigned char *)view_records + FT_VIEW_BYTE_OFFSET(entry_index);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 40) = *(double *)(packet + 36);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 48) = *(double *)(packet + 44);
                    *(double *)(view + 64) = *(double *)(view + 56);
                    *(double *)(view + 88) = *(double *)(view + 80);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 56) = *(double *)(packet + 52);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 80) = *(double *)(packet + 60);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    /* The motion fields and their packet representations are doubles. */
                    *(double *)(view + 104) = *(double *)(packet + 52);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 112) = *(double *)(packet + 60);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 120) = *(double *)(packet + 68);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 128) = *(double *)(packet + 76);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 152) = *(double *)(packet + 84);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 160) = *(double *)(packet + 92);
                    FT_DWORD_AT(view, 168) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 197);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 172) = *(double *)(packet + 100);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 196) = *(double *)(packet + 108);
                    FT_DWORD_AT(view, 212) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 192);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 216) = *(double *)(packet + 116);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 440) = *(double *)(packet + 124);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 448) = *(double *)(packet + 132);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(view + 456) = *(double *)(packet + 140);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(record + 160) = *(double *)(packet + 156);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(record + 144) = *(double *)(packet + 148);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(record + 932) = *(double *)(packet + 164);
                    FT_DWORD_AT(record, 928) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 194);
                    FT_DWORD_AT(record, 1320) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 195);
                    FT_DWORD_AT(record, 1448) = FT_DWORD_AT(g_FtObservedAbsoluteData_005C3230, 172);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(record + 184) = *(double *)(packet + 176);
                    packet = g_FtObservedAbsoluteData_005C3230;
                    *(double *)(record + 192) = *(double *)(packet + 184);
                    FT_DWORD_AT(record, 1376) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 196);
                    /* State 4 leaves the state-3 history and field_a/b untouched. */
                    if (FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 193) != FT_DWORD_AT(record, 1340)) {
                        if (FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 193) != 0) {
                            FT_DWORD_AT(record, 1360) = 1;
                        }
                        FT_DWORD_AT(record, 1340) = FT_SBYTE_AT(g_FtObservedAbsoluteData_005C3230, 193);
                    } else {
                        FT_DWORD_AT(record, 1360) = 0;
                    }
                    FT_DWORD_AT(record, 18504) = 1;
                }
            }

            player_index = g_net_session_host_player_index;
            message_size = 1024;
        } while (ft_net_receive_direct_play_message(
                     &player_index,
                     g_FtObservedAbsoluteData_004C3B50,
                     &message_size,
                     0) == 1);
    }
}









/* Origine : 0x0040DFE0 BroadcastMultiplayerSessionState. */
/*
 * Sends the packed runtime session packet for state 3 and state 4 sessions,
 * then clears the per-entry send marker at offset 0x4844 in the session table.
 *
 * Parameters:
 *   session_state: state word at offset 0 selects the broadcast variant.
 *   session_table: packed source table that owns per-entry flags and state 4
 *     fields.
 *   entry_table: packed per-entry gameplay state copied into the packet.
 * Returns: nothing.
 */
void ft_app_broadcast_multiplayer_session_state(
    long *session_state,
    unsigned char *session_table,
    unsigned char *entry_table)
{
    unsigned char *entry_source;
    unsigned char *header_source;
    long entry_index;
    long player_index;

    if (session_state[0] == 3) {
        player_index = 0;
        if (g_net_active_direct_play_player_count > 0) {
            do {
                if (g_net_active_direct_play_player_flags[player_index] != 0) {
                    entry_index = 0;
                    if ((*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)) > 0) {
                        header_source = session_table + 8;
                        entry_source = entry_table + 40;
                        do {
                            FT_DWORD_AT(FT_PACKET, 0) = 5;
                            FT_WORD_AT(FT_PACKET, 4) = (short)entry_index;
                            FT_DWORD_AT(FT_PACKET, 16) = FT_DWORD_AT(header_source, 4);
                            FT_DWORD_AT(FT_PACKET, 12) = FT_DWORD_AT(header_source, 0);
                            FT_DWORD_AT(FT_PACKET, 24) = FT_DWORD_AT(header_source, 260);
                            FT_DWORD_AT(FT_PACKET, 20) = FT_DWORD_AT(header_source, 256);
                            FT_DWORD_AT(FT_PACKET, 32) = FT_DWORD_AT(header_source, 268);
                            FT_DWORD_AT(FT_PACKET, 28) = FT_DWORD_AT(header_source, 264);
                            FT_WORD_AT(FT_PACKET, 6) = (short)FT_DWORD_AT(header_source, 18492);
                            if (g_app_pending_multiplayer_event_code != 0) {
                                FT_WORD_AT(FT_PACKET, 8) = (short)g_app_pending_multiplayer_event_code;
                                FT_WORD_AT(FT_PACKET, 10) = (short)ft_app_swap_zero_and_selected_session_entry_index(
                                    g_app_pending_multiplayer_participant_index);
                            } else {
                                FT_WORD_AT(FT_PACKET, 8) = 0;
                            }
                            FT_DWORD_AT(FT_PACKET, 40) = FT_DWORD_AT(entry_source, 4);
                            FT_DWORD_AT(FT_PACKET, 36) = FT_DWORD_AT(entry_source, 0);
                            FT_DWORD_AT(FT_PACKET, 48) = FT_DWORD_AT(entry_source, 12);
                            FT_DWORD_AT(FT_PACKET, 44) = FT_DWORD_AT(entry_source, 8);
                            FT_DWORD_AT(FT_PACKET, 56) = FT_DWORD_AT(entry_source, 68);
                            FT_DWORD_AT(FT_PACKET, 52) = FT_DWORD_AT(entry_source, 64);
                            FT_DWORD_AT(FT_PACKET, 64) = FT_DWORD_AT(entry_source, 76);
                            FT_DWORD_AT(FT_PACKET, 60) = FT_DWORD_AT(entry_source, 72);
                            FT_DWORD_AT(FT_PACKET, 72) = FT_DWORD_AT(entry_source, 84);
                            FT_DWORD_AT(FT_PACKET, 68) = FT_DWORD_AT(entry_source, 80);
                            FT_DWORD_AT(FT_PACKET, 80) = FT_DWORD_AT(entry_source, 92);
                            FT_DWORD_AT(FT_PACKET, 76) = FT_DWORD_AT(entry_source, 88);
                            FT_DWORD_AT(FT_PACKET, 88) = FT_DWORD_AT(entry_source, 116);
                            FT_DWORD_AT(FT_PACKET, 84) = FT_DWORD_AT(entry_source, 112);
                            FT_DWORD_AT(FT_PACKET, 96) = FT_DWORD_AT(entry_source, 124);
                            FT_DWORD_AT(FT_PACKET, 92) = FT_DWORD_AT(entry_source, 120);
                            FT_BYTE_AT(FT_PACKET, 197) = FT_BYTE_AT(entry_source, 128);
                            FT_DWORD_AT(FT_PACKET, 104) = FT_DWORD_AT(entry_source, 136);
                            FT_DWORD_AT(FT_PACKET, 100) = FT_DWORD_AT(entry_source, 132);
                            FT_DWORD_AT(FT_PACKET, 112) = FT_DWORD_AT(entry_source, 160);
                            FT_DWORD_AT(FT_PACKET, 108) = FT_DWORD_AT(entry_source, 156);
                            FT_BYTE_AT(FT_PACKET, 192) = FT_BYTE_AT(entry_source, 172);
                            FT_DWORD_AT(FT_PACKET, 120) = FT_DWORD_AT(entry_source, 180);
                            FT_DWORD_AT(FT_PACKET, 116) = FT_DWORD_AT(entry_source, 176);
                            FT_DWORD_AT(FT_PACKET, 128) = FT_DWORD_AT(entry_source, 404);
                            FT_DWORD_AT(FT_PACKET, 124) = FT_DWORD_AT(entry_source, 400);
                            FT_DWORD_AT(FT_PACKET, 136) = FT_DWORD_AT(entry_source, 412);
                            FT_DWORD_AT(FT_PACKET, 132) = FT_DWORD_AT(entry_source, 408);
                            FT_DWORD_AT(FT_PACKET, 144) = FT_DWORD_AT(entry_source, 420);
                            FT_DWORD_AT(FT_PACKET, 140) = FT_DWORD_AT(entry_source, 416);
                            FT_DWORD_AT(FT_PACKET, 160) = FT_DWORD_AT(header_source, 156);
                            FT_DWORD_AT(FT_PACKET, 156) = FT_DWORD_AT(header_source, 152);
                            FT_DWORD_AT(FT_PACKET, 152) = FT_DWORD_AT(header_source, 140);
                            FT_DWORD_AT(FT_PACKET, 148) = FT_DWORD_AT(header_source, 136);
                            FT_DWORD_AT(FT_PACKET, 168) = FT_DWORD_AT(header_source, 928);
                            FT_DWORD_AT(FT_PACKET, 164) = FT_DWORD_AT(header_source, 924);
                            FT_BYTE_AT(FT_PACKET, 194) = FT_BYTE_AT(header_source, 920);
                            FT_BYTE_AT(FT_PACKET, 195) = FT_BYTE_AT(header_source, 1312);
                            FT_DWORD_AT(FT_PACKET, 172) = FT_DWORD_AT(header_source, 1440);
                            FT_DWORD_AT(FT_PACKET, 180) = FT_DWORD_AT(header_source, 180);
                            FT_DWORD_AT(FT_PACKET, 176) = FT_DWORD_AT(header_source, 176);
                            FT_DWORD_AT(FT_PACKET, 188) = FT_DWORD_AT(header_source, 188);
                            FT_DWORD_AT(FT_PACKET, 184) = FT_DWORD_AT(header_source, 184);
                            FT_BYTE_AT(FT_PACKET, 196) = FT_BYTE_AT(header_source, 1368);
                            FT_BYTE_AT(FT_PACKET, 193) = FT_BYTE_AT(header_source, 1332);
                            /* MSVC hoists these local increments into the call setup. */
                            ft_net_send_direct_play_message(player_index, FT_PACKET, 198);
                            header_source += 18508;
                            entry_source += 464;
                            ++entry_index;
                        } while (entry_index < (*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)));
                    }
                }
                player_index++;
            } while (player_index < g_net_active_direct_play_player_count);
        }
        g_app_pending_multiplayer_event_code = 0;
    } else if (session_state[0] == 4) {
        FT_DWORD_AT(FT_PACKET, 0) = 5;
        FT_WORD_AT(FT_PACKET, 4) = (short)g_net_session_assigned_player_number[0];
        FT_DWORD_AT(FT_PACKET, 16) = FT_DWORD_AT(session_table, 12);
        FT_DWORD_AT(FT_PACKET, 12) = FT_DWORD_AT(session_table, 8);
        FT_DWORD_AT(FT_PACKET, 24) = FT_DWORD_AT(session_table, 268);
        FT_DWORD_AT(FT_PACKET, 20) = FT_DWORD_AT(session_table, 264);
        FT_DWORD_AT(FT_PACKET, 32) = FT_DWORD_AT(session_table, 276);
        FT_DWORD_AT(FT_PACKET, 28) = FT_DWORD_AT(session_table, 272);
        FT_WORD_AT(FT_PACKET, 6) = (short)FT_DWORD_AT(session_table, 18500);
        if (g_app_pending_multiplayer_event_code != 0) {
            FT_WORD_AT(FT_PACKET, 8) = (short)g_app_pending_multiplayer_event_code;
            FT_WORD_AT(FT_PACKET, 10) = (short)ft_app_swap_zero_and_selected_session_entry_index(
                g_app_pending_multiplayer_participant_index);
        } else {
            FT_WORD_AT(FT_PACKET, 8) = 0;
        }
        FT_DWORD_AT(FT_PACKET, 40) = FT_DWORD_AT(entry_table, 44);
        FT_DWORD_AT(FT_PACKET, 36) = FT_DWORD_AT(entry_table, 40);
        FT_DWORD_AT(FT_PACKET, 48) = FT_DWORD_AT(entry_table, 52);
        FT_DWORD_AT(FT_PACKET, 44) = FT_DWORD_AT(entry_table, 48);
        FT_DWORD_AT(FT_PACKET, 56) = FT_DWORD_AT(entry_table, 108);
        FT_DWORD_AT(FT_PACKET, 52) = FT_DWORD_AT(entry_table, 104);
        FT_DWORD_AT(FT_PACKET, 64) = FT_DWORD_AT(entry_table, 116);
        FT_DWORD_AT(FT_PACKET, 60) = FT_DWORD_AT(entry_table, 112);
        FT_DWORD_AT(FT_PACKET, 72) = FT_DWORD_AT(entry_table, 124);
        FT_DWORD_AT(FT_PACKET, 68) = FT_DWORD_AT(entry_table, 120);
        FT_DWORD_AT(FT_PACKET, 80) = FT_DWORD_AT(entry_table, 132);
        FT_DWORD_AT(FT_PACKET, 76) = FT_DWORD_AT(entry_table, 128);
        FT_DWORD_AT(FT_PACKET, 88) = FT_DWORD_AT(entry_table, 156);
        FT_DWORD_AT(FT_PACKET, 84) = FT_DWORD_AT(entry_table, 152);
        FT_DWORD_AT(FT_PACKET, 96) = FT_DWORD_AT(entry_table, 164);
        FT_DWORD_AT(FT_PACKET, 92) = FT_DWORD_AT(entry_table, 160);
        FT_BYTE_AT(FT_PACKET, 197) = FT_BYTE_AT(entry_table, 168);
        FT_DWORD_AT(FT_PACKET, 104) = FT_DWORD_AT(entry_table, 176);
        FT_DWORD_AT(FT_PACKET, 100) = FT_DWORD_AT(entry_table, 172);
        FT_DWORD_AT(FT_PACKET, 112) = FT_DWORD_AT(entry_table, 200);
        FT_DWORD_AT(FT_PACKET, 108) = FT_DWORD_AT(entry_table, 196);
        FT_BYTE_AT(FT_PACKET, 192) = FT_BYTE_AT(entry_table, 212);
        FT_DWORD_AT(FT_PACKET, 120) = FT_DWORD_AT(entry_table, 220);
        FT_DWORD_AT(FT_PACKET, 116) = FT_DWORD_AT(entry_table, 216);
        FT_DWORD_AT(FT_PACKET, 128) = FT_DWORD_AT(entry_table, 444);
        FT_DWORD_AT(FT_PACKET, 124) = FT_DWORD_AT(entry_table, 440);
        FT_DWORD_AT(FT_PACKET, 136) = FT_DWORD_AT(entry_table, 452);
        FT_DWORD_AT(FT_PACKET, 132) = FT_DWORD_AT(entry_table, 448);
        FT_DWORD_AT(FT_PACKET, 144) = FT_DWORD_AT(entry_table, 460);
        FT_DWORD_AT(FT_PACKET, 140) = FT_DWORD_AT(entry_table, 456);
        FT_DWORD_AT(FT_PACKET, 160) = FT_DWORD_AT(session_table, 164);
        FT_DWORD_AT(FT_PACKET, 156) = FT_DWORD_AT(session_table, 160);
        FT_DWORD_AT(FT_PACKET, 152) = FT_DWORD_AT(session_table, 148);
        FT_DWORD_AT(FT_PACKET, 148) = FT_DWORD_AT(session_table, 144);
        FT_DWORD_AT(FT_PACKET, 168) = FT_DWORD_AT(session_table, 936);
        FT_DWORD_AT(FT_PACKET, 164) = FT_DWORD_AT(session_table, 932);
        FT_BYTE_AT(FT_PACKET, 194) = FT_BYTE_AT(session_table, 928);
        FT_BYTE_AT(FT_PACKET, 195) = FT_BYTE_AT(session_table, 1320);
        FT_DWORD_AT(FT_PACKET, 172) = FT_DWORD_AT(session_table, 1448);
        FT_DWORD_AT(FT_PACKET, 180) = FT_DWORD_AT(session_table, 188);
        FT_DWORD_AT(FT_PACKET, 176) = FT_DWORD_AT(session_table, 184);
        FT_DWORD_AT(FT_PACKET, 188) = FT_DWORD_AT(session_table, 196);
        FT_DWORD_AT(FT_PACKET, 184) = FT_DWORD_AT(session_table, 192);
        FT_BYTE_AT(FT_PACKET, 196) = FT_BYTE_AT(session_table, 1376);
        FT_BYTE_AT(FT_PACKET, 193) = FT_BYTE_AT(session_table, 1340);
        ft_net_send_direct_play_message(g_net_session_host_player_index, FT_PACKET, 198);
        g_app_pending_multiplayer_event_code = 0;
    }

    entry_index = 0;
    if ((*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)) > 0) {
        header_source = session_table + 18500;
        do {
            FT_DWORD_AT(header_source, 0) = 0;
            header_source += 18508;
            entry_index++;
        } while (entry_index < (*(long *)(g_FtSessionRuntimeStatePartial5C30E0 + 0xc8)));
    }
}

/* Origine : 0x0040E5D0 SwapZeroAndSelectedSessionEntryIndex. */
/* Exchanges index zero with the selected session entry.
 * Parameters: entry_index, session entry to remap.
 * Returns: remapped entry index. */
long ft_app_swap_zero_and_selected_session_entry_index(long entry_index)
{
    if (entry_index == 0) {
        entry_index = g_net_session_assigned_player_number[0];
    } else if (g_net_session_assigned_player_number[0] == entry_index) {
        entry_index = 0;
    }
    return entry_index;
}

// GLOBAL: FUNWIN 0x004BFB50
uint8_t g_FtObservedAbsoluteData_004BFB50[4096];

// GLOBAL: FUNWIN 0x004C0B50
uint8_t g_FtObservedAbsoluteData_004C0B50[4096];

// GLOBAL: FUNWIN 0x004C1B50
uint8_t g_FtObservedAbsoluteData_004C1B50[4096];

// GLOBAL: FUNWIN 0x004C2B50
uint8_t g_FtObservedAbsoluteData_004C2B50[4096];

// GLOBAL: FUNWIN 0x004C3B50
uint8_t g_FtObservedAbsoluteData_004C3B50[4096];


// GLOBAL: FUNWIN 0x005C30E0
uint8_t g_FtSessionRuntimeStatePartial5C30E0[204];

// GLOBAL: FUNWIN 0x005C3230
unsigned char *g_FtObservedAbsoluteData_005C3230;

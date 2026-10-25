/**
 * @file ft_net.c
 * @brief Bouchon du réseau : aucune session, aucun joueur, envoi sans effet.
 *
 * Origine : FUN_WIN.EXE 0x00459E70-0x0045AE7C (directplay.c du decomp). DirectPlay est retiré ;
 * chaque fonction note ce que faisait la couche de 1997, pour un vrai réseau plus tard. Les
 * routines du jeu qui gardent les listes de joueurs et traduisent les résultats en codes du jeu
 * (3000 à 3250) restent dans legacy/engine/application/directplay.c et appellent celles-ci.
 *
 * Données de DirectPlay retirées avec lui : l'interface IDirectPlay2A (0x004BAAFC), l'énumération
 * des sessions en cours (0x004BAB00, le dialogue ignorait alors ses commandes), la description de
 * session passée à Open (0x0050F938, 80 octets) et le paramètre d'ouverture du dialogue
 * (0x0050F9E8).
 */
#include "platform/ft_net.h"

#include <string.h>

/* Met des capacités à zéro : une liaison sans débit ni délai connus. */
static void clear_caps(FtNetCaps *caps)
{
    if (caps != NULL) {
        memset(caps, 0, sizeof(*caps));
    }
}

/*
 * En 1997, InitializeDirectPlayStateAndOpenConfigurationDialog (0x00459E70) ouvrait le dialogue
 * 102 des ressources par DialogBoxParamA ; ces routines, retirées, le faisaient vivre :
 * Origine : 0x0045A4F0 DirectPlayConfigurationDialogProcedure (procédure du dialogue).
 * Origine : 0x0045A7B0 EnumerateDirectPlayProviders : à l'ouverture, DirectPlayEnumerateA.
 * Origine : 0x0045A8D0 EnumerateDirectPlayProviderCallback : seuls les fournisseurs dont le GUID
 *   commence par 0x685BC400 entraient dans la liste 1003, avec leur GUID dans un bloc GlobalAlloc.
 * Origine : 0x0045A840 ReleaseDirectPlayDialogComboItemMemory : blocs libérés à la fermeture.
 * Origine : 0x0045A820 SetDialogControlEnabled : EnableWindow d'un bouton du dialogue.
 * Origine : 0x0045A960 CreateDirectPlay2AInterface : DirectPlayCreate du fournisseur choisi, puis
 *   QueryInterface vers IDirectPlay2A.
 * Origine : 0x0045AC80 EnumerateAvailableDirectPlaySessions : « Chercher » (1008), EnumSessions
 *   des sessions de l'application dans la liste 1004.
 * Origine : 0x0045AD70 EnumerateDirectPlaySessionCallback : nom et GUID d'instance de chaque
 *   session ajoutés à la liste 1004.
 * Origine : 0x0045A9D0 JoinSelectedDirectPlaySession : « Rejoindre » (1007), Open de la session
 *   choisie, puis CreatePlayer du joueur local au nom saisi en 1005.
 * Origine : 0x0045AB00 CreateDirectPlaySessionAndLocalPlayer : « Créer » (1009), Open d'une
 *   session de 23 joueurs au nom saisi en 1006 (drapeaux 0x44), puis CreatePlayer.
 * « Sans réseau » (1002) fermait le dialogue sans session.
 * Le bouchon ne trouve aucune session : rien n'est choisi, comme un dialogue fermé.
 */
FtNetSessionChoice ft_net_choose_session(const FtNetApplicationId *application_id,
                                         FtNetPlayerId *local_player_id)
{
    (void)application_id;
    (void)local_player_id;
    return FT_NET_CHOICE_NONE;
}

/*
 * Origine : 0x0045A740 ShutdownDirectPlayInterfaceForActiveNetworkMode (retirée ; même travail
 * dans ShutdownDirectPlaySession, 0x00459F40) : DestroyPlayer du joueur local, puis Close et
 * Release de l'interface IDirectPlay2A.
 */
void ft_net_close_session(FtNetPlayerId local_player_id)
{
    (void)local_player_id;
}

/*
 * En 1997 (0x00459FB0 RefreshDirectPlayPlayerList) : EnumPlayers de la session courante
 * (drapeaux 0x10), rappel 0x0045AE00 par joueur avec son DPNAME.
 */
FtNetResult ft_net_enumerate_players(FtNetPlayerFn callback, void *context)
{
    (void)callback;
    (void)context;
    return FT_NET_OK;
}

/* En 1997 (0x00459FB0) : GetCaps sur une DPCAPS de 40 octets. */
FtNetResult ft_net_get_session_caps(FtNetCaps *caps)
{
    clear_caps(caps);
    return FT_NET_OK;
}

/* En 1997 (0x00459FB0) : GetPlayerCaps du joueur sur une DPCAPS de 40 octets. */
FtNetResult ft_net_get_player_caps(FtNetPlayerId player_id, FtNetCaps *caps)
{
    (void)player_id;
    clear_caps(caps);
    return FT_NET_OK;
}

/* En 1997 (0x0045A270 SendDirectPlayMessage) : Send du joueur local, drapeaux 8. */
FtNetResult ft_net_send(FtNetPlayerId source_player_id, FtNetPlayerId destination_player_id,
                        const void *message, size_t message_size)
{
    (void)source_player_id;
    (void)destination_player_id;
    (void)message;
    (void)message_size;
    return FT_NET_OK;
}

/*
 * En 1997 (0x0045A320 ReceiveDirectPlayMessage) : Receive avec DPRECEIVE_ALL (1) ou
 * DPRECEIVE_TOPLAYER (2) ; un message de l'émetteur 0 est un message système DPSYS_*.
 */
FtNetResult ft_net_receive(FtNetPlayerId *source_player_id, FtNetPlayerId *destination_player_id,
                           bool is_any_message, void *message, size_t *message_size)
{
    (void)source_player_id;
    (void)destination_player_id;
    (void)is_any_message;
    (void)message;
    (void)message_size;
    return FT_NET_ERROR_NO_MESSAGES;
}

/*
 * Menu texts and menu tables: the initialized data of one original object,
 * 0x0047C680-0x0047E91F, with no code of its own.
 *
 * Proof of the object (2026-10-22). MSVC 4.2 (/O2 implies /Gf) emits each
 * string literal as a COMDAT section; the literals that appear in data
 * initializers precede the object's variables, in the reverse order of their
 * first appearance, and LINK keeps the first copy in link order. In the
 * original, the 300 strings of 0x0047C680-0x0047DC27 are all reached by the
 * 349 pointer slots of 0x0047DC28-0x0047E91F, and their first-appearance
 * order is exactly the reverse of their addresses (no exception): they are
 * the initializer literals of one object whose variables begin at
 * 0x0047DC28. An object's .data is contiguous, so every datum between its
 * first literal and its last table (0x0047E587) is its own: the cheat-code
 * table, the menu byte lookups and callbacks, the display dimensions.
 * The object follows level_mesh_processing's data (0x0047C044-0x0047C67F)
 * and precedes the code literals of update_frontend_sequence_frame
 * (0x0047E920 "baltazar\data\menu.tab"); cursor_segment_traversal and
 * palette, linked between them, have no initialized data. The words of
 * 0x0047E588-0x0047E91F lie between this object's last table and those
 * literals: this object or update_frontend_sequence_frame, the same layout
 * either way. Nothing distinguishes a separate data-only object from the
 * head of update_frontend_sequence_frame's data; kept as its own file.
 *
 * Other objects use some of these texts as literals too ("LOADING", "",
 * the menu element texts): LINK keeps this object's copy, the first.
 */

#include "game/renderer/display_modes.h"
#include "game/base_types.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"
#include "game/application/menu_text_tables.h"
#include "game/application/menu_object_records.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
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
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* Origine : 0x0047DC28 g_FtDisplayDimensions. */
FtDisplayDimensions g_display_dimensions[3] = { { 320, 200 }, { 640, 480 }, { 800, 600 } };

/* Origine : 0x0047DC40 g_FtObservedAbsoluteData_0047DC40. */
int32_t g_menu_is_ambient_sound_pending = 1;

/* Origine : 0x0047DC44 g_FtSoundCardWarningAcknowledged. */
int32_t g_sound_card_warning_acknowledged = 0;

/* Origine : 0x0047DC48 g_FtObservedPointer_0047DC48. */
const char *g_menu_intro_video_files[6] = {
    "baltazar\\data\\ign1.cdp",
    "baltazar\\data\\ign2.cdp",
    "baltazar\\data\\fun3_0.cdp",
    "baltazar\\data\\fun3_1.cdp",
    "baltazar\\data\\fun3_2.cdp",
    "baltazar\\data\\fun3_3.cdp"
};

/* Origine : 0x0047DC60 g_FtObservedAbsoluteData_0047DC60. */
int32_t g_menu_is_first_frontend_entry = 1;

/* Origine : 0x0047DC68 g_FtObservedByteLookup_0047DC68. */
uint8_t g_menu_default_key_commands[256] = {
    0, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 250, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 253, 0, 3, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
/* Origine : 0x0047DD68 g_FtObservedByteLookup_0047DD68. */
uint8_t g_menu_key_commands[256] = {
    0, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 250, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 253, 0, 3, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
/* Origine : 0x0047DE68 g_FtRendererDefaultAuxiliaryTable. */
uint8_t g_menu_default_assignable_keys[256] = {
    1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};

/* Callbacks of src/platform/input_mode_switch.c; the last two take an
 * unsigned first parameter. */
/* Origine : 0x0047DF68 g_FtRendererDefaultTransitionCallbacks. */
FtMenuTransitionCallback g_menu_default_transition_callbacks[5] = {
    ft_sys_set_input_counter_and_rate_a_on_code6,
    ft_sys_set_input_counter_and_rate_b_on_code6,
    ft_sys_reinitialize_runtime_subsystems_for_mode_change,
    ft_sys_reset_input_defaults_preserving_selected_fields_on_code6,
    ft_sys_delete_bundled_ghost_files_on_code6
};

/* Cheat codes, read by ft_app_process_keyboard_cheat_codes (0x00409ED0). */
/* Origine : 0x0047DF80 g_FtKeyboardCheatCodeTable. */
const char *g_keyboard_cheat_code_table[7] = {
    "BANARNE",
    "SURMULE",
    "SLASKTRATT",
    "FILMJOLK",
    "SKUNK",
    "SVINPOLE",
    "STRINGS"
};

/* Track display names. */
/* Origine : 0x0047DFA0 g_FtObservedDataBlock_00404A40_0047DFA0. */
char *g_menu_track_display_names[8] = {
    "MOOSEJAW F.",
    "GOLD RUSH",
    "SNAKE ISLAND",
    "LOST RUINS",
    "YODEL PEAKS",
    "CAPE THOR",
    "TOKYO BULLET",
    "MOOSEJAW FALLS"
};

/* Origine : 0x0047DFC0 g_FtMenuRendererOffsets. */
int32_t g_menu_renderer_offsets[8] = {
    11385, 22770, 34155, 68310, 45540, 0, 56925, 0
};

/* Origine : 0x0047DFE0 g_FtMenuTextsByLanguage. */
FtMenuTextsByLanguage g_menu_texts_by_language = {
    {
        { /* anglais */
            "KEY ALREADY ASSIGNED",
            "PRESS ANY KEY",
            "",
            "",
            "",
            "PLAYER 1, SELECT YOUR CAR",
            "PLAYER 2, SELECT YOUR CAR",
            "NETWORK GAME",
            "TRACK",
            "PLAYERS",
            "PRESS RETURN TO START",
            "CONNECTING TO HOST...",
            "WAITING FOR PLAYERS",
            "GAME DESIGN",
            "INTRO ANIMATION",
            "PRODUCER",
            "INTERNAL PRODUCER",
            "TEAM LEADER",
            "GRAPHICS",
            "ADDITIONAL PROGRAMMING",
            "MUSIC AND SOUND FX",
            "LISA TEAM",
            "PRODUCTION ASSISTANT",
            "ADDITIONAL GRAPHICS",
            "ASSISTANT PRODUCER",
            "PUSH THE JOYSTICK",
            "TO ALL ITS MAXIMUM",
            "POSITIONS, THEN CENTER",
            "AND PRESS A BUTTON.",
            "",
            "PLEASE CALIBRATE",
            "THE JOYSTICK IN",
            "THE WINDOWS 95",
            "CONTROL PANEL.",
            "",
            "TURN THE WHEEL TO ITS",
            "MAXIMUM LEFT AND RIGHT",
            "AND PUSH BOTH PEDALS",
            "TO THE FLOOR, THEN CENTER",
            "AND PRESS A BUTTON.",
            "PLEASE CALIBRATE",
            "THE STEERING-WHEEL",
            "AND PEDALS IN",
            "THE WINDOWS 95",
            "CONTROL PANEL.",
            "PLEASE WAIT",
            "LOADING",
            "QUIT?",
            "RESTORE SETTINGS?",
            "RESET GHOST CAR?"
        },
        { /* allemand */
            "BELEGTE TASTE",
            "TASTE DRhCKEN",
            "",
            "",
            "",
            "SPIELER 1, WAGEN WbHLEN",
            "SPIELER 2, WAGEN WbHLEN",
            "NETZWERKSPIEL",
            "STRECKE",
            "SPIELER",
            "ENTER ZUM STARTEN",
            "VERBINDE MIT HOST...",
            "WARTE AUF SPIELER",
            "SPIELDESIGN",
            "INTRO-ANIMATION",
            "PRODUZENT",
            "INTERNER PRODUZENT",
            "TEAMLEITUNG",
            "GRAFIK",
            "KOMPL. PROGRAMMIERUNG",
            "MUSIK UND SOUNDEFFEKTE",
            "LISA-TEAM",
            "PRODUKTIONSASSISTENZ",
            "ZUSbTZLICHE GRAFIKEN",
            "WEITERE PRODUKTION",
            "JOYSTICK IN ALLE",
            "EXTREMPOSITIONEN FhHREN,",
            "DANN ZENTRIEREN UND",
            "EINEN KNOPF DRhCKEN.",
            "",
            "BITTE KALIBRIEREN SIE",
            "DEN JOYSTICK MIT",
            "HILFE DER WINDOWS-",
            "SYSTEMSTEUERUNG.",
            "",
            "DREHEN SIE DAS LENKRAD",
            "IN DIE EXTREMPOSITIONEN.",
            "TRETEN SIE BEIDE PEDALE",
            "DURCH. DANACH ZENTRIEREN",
            "UND EINEN KNOPF DRhCKEN.",
            "BITTE KALIBRIEREN",
            "SIE DAS LENKRAD",
            "UND DIE PEDALE",
            "IN DER WINDOWS-",
            "SYSTEMSTEUERUNG.",
            "PLEASE WAIT",
            "LADE...",
            "BEENDEN?",
            "EINSTELLUNGEN LcSCHEN?",
            "GEISTERWAGEN-RESET?"
        },
        { /* italien */
            "TASTO GIA ASSEGNATO",
            "PREMI UN TASTO QUALSIASI",
            "",
            "",
            "",
            "GIOCATORE 1, SELEZIONA LA VETTURA",
            "GIOCATORE 2, SELEZIONA LA VETTURA",
            "PARTITA IN RETE",
            "PISTA",
            "GIOCATORI",
            "PREMI INVIO PER INIZIARE",
            "COLLEGAM. CON L'HOST",
            "IN ATTESA DI GIOCATORI",
            "DESIGN DI GIOCO",
            "ANIMAZIONE INTRODUTTIVA",
            "PRODUTTORE",
            "PRODUTTORE INTERNO",
            "CAPO SQUADRA",
            "GRAFICA",
            "PROGR. ADDIZIONALE",
            "MUSICA ED EFFETTI SONORI",
            "TEAM LISA",
            "ASS. ALLA PRODUZIONE",
            "GRAFICA ADDIZIONALE",
            "VICE-PRODUTTORE",
            "SPINGI IL JOYSTICK",
            "FINO AI PUNTI",
            "MASSIMI, POI CENTRALO",
            "E PREMI IL PULSANTE A.",
            "",
            "CALIBRA IL",
            "JOYSTICK SUL",
            "PANNELLO DI CONTROLLO ",
            "DI WINDOWS 95.",
            "",
            "GIRA IL VOLANTE FINO AL",
            "PUNTO MASSIMO A SINISTRA",
            "E DESTRA E PREMI",
            "ENTRAMBI I PEDALI FINO",
            "IN FONDO, POI CENTRALO",
            "CALIBRA IL",
            "VOLANTE E I",
            "PEDALI SUL",
            "PANNELLO DI CONTROLLO",
            "DI WINDOWS 95.",
            "ATTENDI",
            "CARICAMENTO IN CORSO",
            "ESCI?",
            "RIPRISTINI LE IMPOSTAZIONI?",
            "RESETTA LA V. FANTASMA?"
        },
        { /* espagnol */
            "TECLA YA DEFINIDA",
            "PULSA UNA TECLA",
            "",
            "",
            "",
            "JUGADOR 1, SELECCIONA TU COCHE",
            "JUGADOR 2, SELECCIONA TU COCHE",
            "JUEGO DE RED",
            "PISTA",
            "JUGADORES",
            "PULSA INTRO PARA EMPEZAR",
            "CONECTANDO CON ANFITRI\323N...",
            "ESPERANDO A LOS JUGADORES",
            "DISEfO DEL JUEGO",
            "ANIMACI\323N INTRODUCTORIA",
            "PRODUCTOR",
            "PRODUCTOR INTERNO",
            "LIDER DE EQUIPO",
            "GRAFICOS",
            "PROGRAMACION ADICIONAL",
            "MUSICA Y EFECTOS DE SON.",
            "EQUIPO DE LISA",
            "ASISTENTE DE PRODUCCI\323N",
            "GRAFICOS ADICIONALES",
            "PRODUCTOR ASISTENTE",
            "EMPUJA EL JOYSTICK EN",
            "TODAS LAS POSICIONES,",
            "LUEGO CENTRALO Y",
            "PULSA UN BOTON.",
            "",
            "POR FAVOR CALIBRA",
            "EL JOYSTICK EN EL",
            "PANEL DE CONTROL",
            "DE WINDOWS 95.",
            "",
            "GIRA EL VOLANTE A",
            "IZQUIERDA Y DERECHA",
            "Y PULSA AMBOS PEDALES",
            "HASTA EL SUELO, LUEGO",
            "CENTRA Y PULSA UN BOTON.",
            "PULSA CALIBRAR",
            "EL VOLANTE",
            "Y LOS PEDALES EN",
            "EL PANEL DE CONTROL",
            "DE WINDOWS 95.",
            "PLEASE WAIT",
            "CARGANDO",
            "iSALIR?",
            "iRECUPERAR VALORES?",
            "iRESET COCHE FANTASMA?"
        },
        { /* suédois */
            "TANGENTEN ANVbNDS REDAN",
            "TRYCK Pa VALFRI TANGENT",
            "",
            "",
            "",
            "SPELARE 1, VbLJ BIL",
            "SPELARE 2, VbLJ BIL",
            "NbTVERKSSPEL",
            "BANA",
            "SPELARE",
            "RETURN FcR ATT STARTA",
            "ANSLUTER TILL SERVER...",
            "VbNTAR Pa SPELARE",
            "SPELDESIGN",
            "INTRO-ANIMATION",
            "PRODUCENT",
            "INTERNPRODUCENT",
            "TEAMCHEF",
            "GRAFIK",
            "KOMPL. PROGRAMMERING",
            "MUSIK OCH LJUDEFFEKTER",
            "LISATEAMET",
            "PRODUKTIONSASSISTENT",
            "KOMPL. GRAFIK",
            "ASSISTERANDE PRODUCENT",
            "RcR JOYSTICKEN TILL",
            "ALLA DESS MAXPUNKTER,",
            "CENTRERA SEDAN OCH",
            "TRYCK Pa EN KNAPP.",
            "",
            "V.G. KALIBRERA",
            "JOYSTICKEN I",
            "KONTROLLPANELEN",
            "I WINDOWS 95.",
            "",
            "STYR RATTEN Sa LaNGT DET",
            "GaR aT BaDA HaLL OCH",
            "TRYCK BaDA PEDALERNA I",
            "GOLVET. CENTRERA SEDAN",
            "OCH TRYCK Pa EN KNAPP.",
            "V.G.",
            "KALIBRERA",
            "RATTEN I",
            "KONTROLLPANELEN",
            "I WINDOWS 95.",
            "VAR GOD VbNTA",
            "LADDAR",
            "AVSLUTA?",
            "aTERSTbLL INST.?",
            "aTERSTbLL SPcKBIL?"
        },
        { /* français */
            "TOUCHE DEJA DEFINIE",
            "APPUYEZ SUR UNE TOUCHE",
            "",
            "",
            "",
            "JOUEUR 1, CHOISISSEZ VOTRE VOITURE",
            "JOUEUR 2, CHOISISSEZ VOTRE VOITURE",
            "JEU RESEAU",
            "CIRCUIT",
            "JOUEURS",
            "APPUYEZ SUR ENTREE",
            "CONNEXION CLIENT...",
            "ATTENTE DES JOUEURS",
            "CONCEPTION JEU",
            "ANIMATION D'INTRO",
            "PRODUCTEUR",
            "PRODUCTEUR INTERNE",
            "CHEF DE PROJET",
            "INFOGRAPHIE",
            "PROGRAMMATION SUPPL.",
            "MUSIQUE ET EFFETS SON.",
            "LISA TEAM",
            "ASSISTANT DE PRODUCTION",
            "INFOGRAPHIE SUPPL.",
            "PRODUCTEUR ASSISTANT",
            "POUSSEZ LE JOYSTICK",
            "AU MAXIMUM DE SES",
            "POSITIONS, PUIS CENTREZ",
            "ET APPUYEZ SUR UN BOUTON",
            "",
            "CALIBREZ LE JOYSTICK",
            "A PARTIR DU PANNEAU",
            "DE CONFIGURATION",
            "DE WINDOWS 95.",
            "",
            "TOURNEZ LE VOLANT A SES",
            "MAXIMUMS, POUSSEZ LES",
            "PEDALES VERS LE BAS,",
            "PUIS CENTREZ-LE ET",
            "APPUYEZ SUR UN BOUTON.",
            "CALIBREZ LE VOLANT",
            "ET LES PEDALES A",
            "PARTIR DU PANNEAU",
            "DE CONFIGURATION",
            "DE WINDOWS 95.",
            "PLEASE WAIT",
            "CHARGEMENT",
            "QUITTER?",
            "RESTAURER PARAMETRES?",
            "REINIT. VOITURE FANTOME?"
        }
    },
    {
        "OSKAR BURMAN",
        "MIKAEL EMTINGER",
        "JIMMY GUSTAFSSON",
        "CARL LUNDQVIST",
        "PETER ZETTERBERG",
        "MICHAEL BRUNNSTRcM",
        "HANS HbRRcD",
        "TORD JANSSON",
        "TONY HINDS",
        "TOMAS ANDERSSON",
        "MIKKO TbHTINEN",
        "DANIEL STRANDGREN",
        "NILS-ERIK KARLSSON",
        "CHRISTIAN BJcRKLUND",
        "PETRA KARLSSON",
        "KLAUS LYNGELED",
        "MARCUS IREMONGER",
        0
    }
};

/* Origine : 0x0047E4D8 g_FtObservedInitializedBlock_0047E4D8. */
uint8_t g_menu_credits_phases[128] = {
    255, 255, 255, 255, 255, 255, 255, 255, 254, 255, 255, 255, 255, 255, 255, 255,
    253, 255, 255, 255, 255, 255, 255, 255, 15, 0, 16, 0, 255, 255, 255, 255,
    24, 0, 8, 0, 255, 255, 255, 255, 16, 0, 4, 0, 255, 255, 255, 255,
    17, 0, 0, 0, 255, 255, 255, 255, 13, 0, 1, 0, 255, 255, 255, 255,
    18, 0, 2, 0, 255, 255, 255, 255, 20, 0, 13, 0, 255, 255, 255, 255,
    19, 0, 6, 0, 11, 0, 3, 0, 14, 0, 10, 0, 9, 0, 255, 255,
    23, 0, 15, 0, 255, 255, 255, 255, 21, 0, 12, 0, 7, 0, 5, 0,
    22, 0, 14, 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};

/* Origine : 0x0047E558 g_FtObservedPointer_0047E558. */
const char *g_menu_car_short_names[12] = {
    "COO",
    "BAN",
    "VAC",
    "ENF",
    "RED",
    "BUS",
    "MON",
    "BUG",
    "SMO",
    "VEG",
    "IGN",
    0
};

/* Origine : 0x0047E588 g_FtDefaultConfigurationWordStorage. */
unsigned char g_app_default_configuration_word_storage[840] = {
    79, 83, 75, 0, 84, 79, 77, 0, 85, 68, 83, 0, 69, 77, 80, 0,
    68, 32, 83, 0, 0, 0, 0, 0, 0, 32, 98, 64, 0, 0, 0, 0,
    0, 0, 100, 64, 0, 0, 0, 0, 0, 160, 100, 64, 0, 0, 0, 0,
    0, 64, 101, 64, 0, 0, 0, 0, 0, 224, 101, 64, 79, 83, 75, 0,
    84, 79, 77, 0, 85, 68, 83, 0, 69, 77, 80, 0, 68, 32, 83, 0,
    0, 0, 0, 0, 0, 0, 72, 64, 0, 0, 0, 0, 0, 0, 74, 64,
    0, 0, 0, 0, 0, 128, 74, 64, 0, 0, 0, 0, 0, 0, 75, 64,
    0, 0, 0, 0, 0, 128, 75, 64, 80, 69, 90, 0, 67, 89, 80, 0,
    78, 69, 75, 0, 80, 81, 76, 0, 79, 83, 75, 0, 0, 0, 0, 0,
    0, 128, 93, 64, 0, 0, 0, 0, 0, 160, 96, 64, 0, 0, 0, 0,
    0, 64, 97, 64, 0, 0, 0, 0, 0, 224, 97, 64, 0, 0, 0, 0,
    0, 128, 98, 64, 80, 69, 90, 0, 67, 89, 80, 0, 78, 69, 75, 0,
    80, 81, 76, 0, 79, 83, 75, 0, 0, 0, 0, 0, 0, 128, 67, 64,
    0, 0, 0, 0, 0, 128, 69, 64, 0, 0, 0, 0, 0, 0, 70, 64,
    0, 0, 0, 0, 0, 128, 70, 64, 0, 0, 0, 0, 0, 0, 71, 64,
    74, 73, 71, 0, 77, 82, 75, 0, 78, 69, 75, 0, 83, 72, 82, 0,
    85, 68, 83, 0, 0, 0, 0, 0, 0, 224, 101, 64, 0, 0, 0, 0,
    0, 192, 103, 64, 0, 0, 0, 0, 0, 96, 104, 64, 0, 0, 0, 0,
    0, 0, 105, 64, 0, 0, 0, 0, 0, 160, 105, 64, 74, 73, 71, 0,
    77, 82, 75, 0, 78, 69, 75, 0, 83, 72, 82, 0, 85, 68, 83, 0,
    0, 0, 0, 0, 0, 0, 77, 64, 0, 0, 0, 0, 0, 0, 79, 64,
    0, 0, 0, 0, 0, 128, 79, 64, 0, 0, 0, 0, 0, 0, 80, 64,
    0, 0, 0, 0, 0, 64, 80, 64, 69, 77, 80, 0, 68, 32, 83, 0,
    67, 89, 80, 0, 75, 79, 84, 0, 80, 77, 75, 0, 0, 0, 0, 0,
    0, 96, 105, 64, 0, 0, 0, 0, 0, 64, 107, 64, 0, 0, 0, 0,
    0, 224, 107, 64, 0, 0, 0, 0, 0, 128, 108, 64, 0, 0, 0, 0,
    0, 32, 109, 64, 69, 77, 80, 0, 68, 32, 83, 0, 67, 89, 80, 0,
    75, 79, 84, 0, 80, 77, 75, 0, 0, 0, 0, 0, 0, 192, 80, 64,
    0, 0, 0, 0, 0, 192, 81, 64, 0, 0, 0, 0, 0, 0, 82, 64,
    0, 0, 0, 0, 0, 64, 82, 64, 0, 0, 0, 0, 0, 128, 82, 64,
    80, 81, 76, 0, 75, 32, 76, 0, 74, 73, 71, 0, 79, 83, 75, 0,
    77, 82, 75, 0, 0, 0, 0, 0, 0, 96, 105, 64, 0, 0, 0, 0,
    0, 64, 107, 64, 0, 0, 0, 0, 0, 224, 107, 64, 0, 0, 0, 0,
    0, 128, 108, 64, 0, 0, 0, 0, 0, 32, 109, 64, 80, 81, 76, 0,
    75, 32, 76, 0, 74, 73, 71, 0, 79, 83, 75, 0, 77, 82, 75, 0,
    0, 0, 0, 0, 0, 192, 80, 64, 0, 0, 0, 0, 0, 192, 81, 64,
    0, 0, 0, 0, 0, 0, 82, 64, 0, 0, 0, 0, 0, 64, 82, 64,
    0, 0, 0, 0, 0, 128, 82, 64, 83, 72, 82, 0, 80, 77, 75, 0,
    80, 81, 76, 0, 80, 69, 90, 0, 84, 79, 77, 0, 0, 0, 0, 0,
    0, 224, 101, 64, 0, 0, 0, 0, 0, 192, 103, 64, 0, 0, 0, 0,
    0, 96, 104, 64, 0, 0, 0, 0, 0, 0, 105, 64, 0, 0, 0, 0,
    0, 160, 105, 64, 83, 72, 82, 0, 80, 77, 75, 0, 80, 81, 76, 0,
    80, 69, 90, 0, 84, 79, 77, 0, 0, 0, 0, 0, 0, 0, 77, 64,
    0, 0, 0, 0, 0, 0, 79, 64, 0, 0, 0, 0, 0, 128, 79, 64,
    0, 0, 0, 0, 0, 0, 80, 64, 0, 0, 0, 0, 0, 64, 80, 64,
    75, 79, 84, 0, 84, 79, 82, 0, 69, 77, 80, 0, 74, 73, 71, 0,
    75, 32, 76, 0, 0, 0, 0, 0, 0, 32, 109, 64, 0, 0, 0, 0,
    0, 0, 111, 64, 0, 0, 0, 0, 0, 160, 111, 64, 0, 0, 0, 0,
    0, 32, 112, 64, 0, 0, 0, 0, 0, 112, 112, 64, 75, 79, 84, 0,
    84, 79, 82, 0, 69, 77, 80, 0, 74, 73, 71, 0, 75, 32, 76, 0,
    0, 0, 0, 0, 0, 64, 83, 64, 0, 0, 0, 0, 0, 64, 84, 64,
    0, 0, 0, 0, 0, 128, 84, 64, 0, 0, 0, 0, 0, 192, 84, 64,
    0, 0, 0, 0, 0, 0, 85, 64,
};

/* Origine : 0x0047E8D0 g_FtTimedTextSlotCountdowns. */
double g_app_timed_text_slot_countdowns[10] = { 0 };

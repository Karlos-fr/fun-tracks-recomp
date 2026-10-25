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

#include "base_types.h"
#include "application/menu_text_tables.h"

/* Origine : 0x0047DC28 g_FtDisplayDimensions. */
uint8_t g_display_dimensions[24] = {
    64, 1, 0, 0, 200, 0, 0, 0, 128, 2, 0, 0,
    224, 1, 0, 0, 32, 3, 0, 0, 88, 2, 0, 0
};

/* Origine : 0x0047DC40 g_FtObservedAbsoluteData_0047DC40. */
long g_menu_is_ambient_sound_pending = 1;

/* Origine : 0x0047DC44 g_FtSoundCardWarningAcknowledged. */
long g_sound_card_warning_acknowledged = 0;

/* Origine : 0x0047DC48 g_FtObservedPointer_0047DC48. */
FtAddress32 g_menu_intro_video_files[6] = {
    (FtAddress32)"baltazar\\data\\ign1.cdp",
    (FtAddress32)"baltazar\\data\\ign2.cdp",
    (FtAddress32)"baltazar\\data\\fun3_0.cdp",
    (FtAddress32)"baltazar\\data\\fun3_1.cdp",
    (FtAddress32)"baltazar\\data\\fun3_2.cdp",
    (FtAddress32)"baltazar\\data\\fun3_3.cdp"
};

/* Origine : 0x0047DC60 g_FtObservedAbsoluteData_0047DC60. */
long g_menu_is_first_frontend_entry = 1;

/* Four zero bytes referenced by no code; the object's layout holds them. */
/* Origine : 0x0047DC64 g_FtObservedAbsoluteData_0047DC64. */
int32_t g_menu_unused_word_a = 0;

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
extern void __cdecl ft_sys_set_input_counter_and_rate_a_on_code6(long unused, unsigned char code);
extern void __cdecl ft_sys_set_input_counter_and_rate_b_on_code6(long unused, unsigned char code);
extern void __cdecl ft_sys_reinitialize_runtime_subsystems_for_mode_change(long unused, unsigned char code);
extern void __cdecl ft_sys_reset_input_defaults_preserving_selected_fields_on_code6(unsigned long unused, unsigned char code);
extern void __cdecl ft_sys_delete_bundled_ghost_files_on_code6(unsigned long unused, unsigned char code);
typedef void (__cdecl *FtMenuTransitionCallback)(long unused, unsigned char code);
/* Origine : 0x0047DF68 g_FtRendererDefaultTransitionCallbacks. */
FtMenuTransitionCallback g_menu_default_transition_callbacks[5] = {
    ft_sys_set_input_counter_and_rate_a_on_code6,
    ft_sys_set_input_counter_and_rate_b_on_code6,
    ft_sys_reinitialize_runtime_subsystems_for_mode_change,
    (FtMenuTransitionCallback)ft_sys_reset_input_defaults_preserving_selected_fields_on_code6,
    (FtMenuTransitionCallback)ft_sys_delete_bundled_ghost_files_on_code6
};

/* Four zero bytes referenced by no code; the object's layout holds them. */
/* Origine : 0x0047DF7C g_FtObservedAbsoluteData_0047DF7C. */
int32_t g_menu_unused_word_b = 0;

/* Cheat codes, read by ft_app_process_keyboard_cheat_codes (0x00409ED0). */
/* Origine : 0x0047DF80 g_FtKeyboardCheatCodeTable. */
FtAddress32 g_keyboard_cheat_code_table[7] = {
    (FtAddress32)"BANARNE",
    (FtAddress32)"SURMULE",
    (FtAddress32)"SLASKTRATT",
    (FtAddress32)"FILMJOLK",
    (FtAddress32)"SKUNK",
    (FtAddress32)"SVINPOLE",
    (FtAddress32)"STRINGS"
};

/* Four zero bytes referenced by no code; the object's layout holds them. */
/* Origine : 0x0047DF9C g_FtObservedAbsoluteData_0047DF9C. */
int32_t g_menu_unused_word_c = 0;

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
            (FtAddress32)"KEY ALREADY ASSIGNED",
            (FtAddress32)"PRESS ANY KEY",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"PLAYER 1, SELECT YOUR CAR",
            (FtAddress32)"PLAYER 2, SELECT YOUR CAR",
            (FtAddress32)"NETWORK GAME",
            (FtAddress32)"TRACK",
            (FtAddress32)"PLAYERS",
            (FtAddress32)"PRESS RETURN TO START",
            (FtAddress32)"CONNECTING TO HOST...",
            (FtAddress32)"WAITING FOR PLAYERS",
            (FtAddress32)"GAME DESIGN",
            (FtAddress32)"INTRO ANIMATION",
            (FtAddress32)"PRODUCER",
            (FtAddress32)"INTERNAL PRODUCER",
            (FtAddress32)"TEAM LEADER",
            (FtAddress32)"GRAPHICS",
            (FtAddress32)"ADDITIONAL PROGRAMMING",
            (FtAddress32)"MUSIC AND SOUND FX",
            (FtAddress32)"LISA TEAM",
            (FtAddress32)"PRODUCTION ASSISTANT",
            (FtAddress32)"ADDITIONAL GRAPHICS",
            (FtAddress32)"ASSISTANT PRODUCER",
            (FtAddress32)"PUSH THE JOYSTICK",
            (FtAddress32)"TO ALL ITS MAXIMUM",
            (FtAddress32)"POSITIONS, THEN CENTER",
            (FtAddress32)"AND PRESS A BUTTON.",
            (FtAddress32)"",
            (FtAddress32)"PLEASE CALIBRATE",
            (FtAddress32)"THE JOYSTICK IN",
            (FtAddress32)"THE WINDOWS 95",
            (FtAddress32)"CONTROL PANEL.",
            (FtAddress32)"",
            (FtAddress32)"TURN THE WHEEL TO ITS",
            (FtAddress32)"MAXIMUM LEFT AND RIGHT",
            (FtAddress32)"AND PUSH BOTH PEDALS",
            (FtAddress32)"TO THE FLOOR, THEN CENTER",
            (FtAddress32)"AND PRESS A BUTTON.",
            (FtAddress32)"PLEASE CALIBRATE",
            (FtAddress32)"THE STEERING-WHEEL",
            (FtAddress32)"AND PEDALS IN",
            (FtAddress32)"THE WINDOWS 95",
            (FtAddress32)"CONTROL PANEL.",
            (FtAddress32)"PLEASE WAIT",
            (FtAddress32)"LOADING",
            (FtAddress32)"QUIT?",
            (FtAddress32)"RESTORE SETTINGS?",
            (FtAddress32)"RESET GHOST CAR?"
        },
        { /* allemand */
            (FtAddress32)"BELEGTE TASTE",
            (FtAddress32)"TASTE DRhCKEN",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"SPIELER 1, WAGEN WbHLEN",
            (FtAddress32)"SPIELER 2, WAGEN WbHLEN",
            (FtAddress32)"NETZWERKSPIEL",
            (FtAddress32)"STRECKE",
            (FtAddress32)"SPIELER",
            (FtAddress32)"ENTER ZUM STARTEN",
            (FtAddress32)"VERBINDE MIT HOST...",
            (FtAddress32)"WARTE AUF SPIELER",
            (FtAddress32)"SPIELDESIGN",
            (FtAddress32)"INTRO-ANIMATION",
            (FtAddress32)"PRODUZENT",
            (FtAddress32)"INTERNER PRODUZENT",
            (FtAddress32)"TEAMLEITUNG",
            (FtAddress32)"GRAFIK",
            (FtAddress32)"KOMPL. PROGRAMMIERUNG",
            (FtAddress32)"MUSIK UND SOUNDEFFEKTE",
            (FtAddress32)"LISA-TEAM",
            (FtAddress32)"PRODUKTIONSASSISTENZ",
            (FtAddress32)"ZUSbTZLICHE GRAFIKEN",
            (FtAddress32)"WEITERE PRODUKTION",
            (FtAddress32)"JOYSTICK IN ALLE",
            (FtAddress32)"EXTREMPOSITIONEN FhHREN,",
            (FtAddress32)"DANN ZENTRIEREN UND",
            (FtAddress32)"EINEN KNOPF DRhCKEN.",
            (FtAddress32)"",
            (FtAddress32)"BITTE KALIBRIEREN SIE",
            (FtAddress32)"DEN JOYSTICK MIT",
            (FtAddress32)"HILFE DER WINDOWS-",
            (FtAddress32)"SYSTEMSTEUERUNG.",
            (FtAddress32)"",
            (FtAddress32)"DREHEN SIE DAS LENKRAD",
            (FtAddress32)"IN DIE EXTREMPOSITIONEN.",
            (FtAddress32)"TRETEN SIE BEIDE PEDALE",
            (FtAddress32)"DURCH. DANACH ZENTRIEREN",
            (FtAddress32)"UND EINEN KNOPF DRhCKEN.",
            (FtAddress32)"BITTE KALIBRIEREN",
            (FtAddress32)"SIE DAS LENKRAD",
            (FtAddress32)"UND DIE PEDALE",
            (FtAddress32)"IN DER WINDOWS-",
            (FtAddress32)"SYSTEMSTEUERUNG.",
            (FtAddress32)"PLEASE WAIT",
            (FtAddress32)"LADE...",
            (FtAddress32)"BEENDEN?",
            (FtAddress32)"EINSTELLUNGEN LcSCHEN?",
            (FtAddress32)"GEISTERWAGEN-RESET?"
        },
        { /* italien */
            (FtAddress32)"TASTO GIA ASSEGNATO",
            (FtAddress32)"PREMI UN TASTO QUALSIASI",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"GIOCATORE 1, SELEZIONA LA VETTURA",
            (FtAddress32)"GIOCATORE 2, SELEZIONA LA VETTURA",
            (FtAddress32)"PARTITA IN RETE",
            (FtAddress32)"PISTA",
            (FtAddress32)"GIOCATORI",
            (FtAddress32)"PREMI INVIO PER INIZIARE",
            (FtAddress32)"COLLEGAM. CON L'HOST",
            (FtAddress32)"IN ATTESA DI GIOCATORI",
            (FtAddress32)"DESIGN DI GIOCO",
            (FtAddress32)"ANIMAZIONE INTRODUTTIVA",
            (FtAddress32)"PRODUTTORE",
            (FtAddress32)"PRODUTTORE INTERNO",
            (FtAddress32)"CAPO SQUADRA",
            (FtAddress32)"GRAFICA",
            (FtAddress32)"PROGR. ADDIZIONALE",
            (FtAddress32)"MUSICA ED EFFETTI SONORI",
            (FtAddress32)"TEAM LISA",
            (FtAddress32)"ASS. ALLA PRODUZIONE",
            (FtAddress32)"GRAFICA ADDIZIONALE",
            (FtAddress32)"VICE-PRODUTTORE",
            (FtAddress32)"SPINGI IL JOYSTICK",
            (FtAddress32)"FINO AI PUNTI",
            (FtAddress32)"MASSIMI, POI CENTRALO",
            (FtAddress32)"E PREMI IL PULSANTE A.",
            (FtAddress32)"",
            (FtAddress32)"CALIBRA IL",
            (FtAddress32)"JOYSTICK SUL",
            (FtAddress32)"PANNELLO DI CONTROLLO ",
            (FtAddress32)"DI WINDOWS 95.",
            (FtAddress32)"",
            (FtAddress32)"GIRA IL VOLANTE FINO AL",
            (FtAddress32)"PUNTO MASSIMO A SINISTRA",
            (FtAddress32)"E DESTRA E PREMI",
            (FtAddress32)"ENTRAMBI I PEDALI FINO",
            (FtAddress32)"IN FONDO, POI CENTRALO",
            (FtAddress32)"CALIBRA IL",
            (FtAddress32)"VOLANTE E I",
            (FtAddress32)"PEDALI SUL",
            (FtAddress32)"PANNELLO DI CONTROLLO",
            (FtAddress32)"DI WINDOWS 95.",
            (FtAddress32)"ATTENDI",
            (FtAddress32)"CARICAMENTO IN CORSO",
            (FtAddress32)"ESCI?",
            (FtAddress32)"RIPRISTINI LE IMPOSTAZIONI?",
            (FtAddress32)"RESETTA LA V. FANTASMA?"
        },
        { /* espagnol */
            (FtAddress32)"TECLA YA DEFINIDA",
            (FtAddress32)"PULSA UNA TECLA",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"JUGADOR 1, SELECCIONA TU COCHE",
            (FtAddress32)"JUGADOR 2, SELECCIONA TU COCHE",
            (FtAddress32)"JUEGO DE RED",
            (FtAddress32)"PISTA",
            (FtAddress32)"JUGADORES",
            (FtAddress32)"PULSA INTRO PARA EMPEZAR",
            (FtAddress32)"CONECTANDO CON ANFITRI\323N...",
            (FtAddress32)"ESPERANDO A LOS JUGADORES",
            (FtAddress32)"DISEfO DEL JUEGO",
            (FtAddress32)"ANIMACI\323N INTRODUCTORIA",
            (FtAddress32)"PRODUCTOR",
            (FtAddress32)"PRODUCTOR INTERNO",
            (FtAddress32)"LIDER DE EQUIPO",
            (FtAddress32)"GRAFICOS",
            (FtAddress32)"PROGRAMACION ADICIONAL",
            (FtAddress32)"MUSICA Y EFECTOS DE SON.",
            (FtAddress32)"EQUIPO DE LISA",
            (FtAddress32)"ASISTENTE DE PRODUCCI\323N",
            (FtAddress32)"GRAFICOS ADICIONALES",
            (FtAddress32)"PRODUCTOR ASISTENTE",
            (FtAddress32)"EMPUJA EL JOYSTICK EN",
            (FtAddress32)"TODAS LAS POSICIONES,",
            (FtAddress32)"LUEGO CENTRALO Y",
            (FtAddress32)"PULSA UN BOTON.",
            (FtAddress32)"",
            (FtAddress32)"POR FAVOR CALIBRA",
            (FtAddress32)"EL JOYSTICK EN EL",
            (FtAddress32)"PANEL DE CONTROL",
            (FtAddress32)"DE WINDOWS 95.",
            (FtAddress32)"",
            (FtAddress32)"GIRA EL VOLANTE A",
            (FtAddress32)"IZQUIERDA Y DERECHA",
            (FtAddress32)"Y PULSA AMBOS PEDALES",
            (FtAddress32)"HASTA EL SUELO, LUEGO",
            (FtAddress32)"CENTRA Y PULSA UN BOTON.",
            (FtAddress32)"PULSA CALIBRAR",
            (FtAddress32)"EL VOLANTE",
            (FtAddress32)"Y LOS PEDALES EN",
            (FtAddress32)"EL PANEL DE CONTROL",
            (FtAddress32)"DE WINDOWS 95.",
            (FtAddress32)"PLEASE WAIT",
            (FtAddress32)"CARGANDO",
            (FtAddress32)"iSALIR?",
            (FtAddress32)"iRECUPERAR VALORES?",
            (FtAddress32)"iRESET COCHE FANTASMA?"
        },
        { /* suédois */
            (FtAddress32)"TANGENTEN ANVbNDS REDAN",
            (FtAddress32)"TRYCK Pa VALFRI TANGENT",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"SPELARE 1, VbLJ BIL",
            (FtAddress32)"SPELARE 2, VbLJ BIL",
            (FtAddress32)"NbTVERKSSPEL",
            (FtAddress32)"BANA",
            (FtAddress32)"SPELARE",
            (FtAddress32)"RETURN FcR ATT STARTA",
            (FtAddress32)"ANSLUTER TILL SERVER...",
            (FtAddress32)"VbNTAR Pa SPELARE",
            (FtAddress32)"SPELDESIGN",
            (FtAddress32)"INTRO-ANIMATION",
            (FtAddress32)"PRODUCENT",
            (FtAddress32)"INTERNPRODUCENT",
            (FtAddress32)"TEAMCHEF",
            (FtAddress32)"GRAFIK",
            (FtAddress32)"KOMPL. PROGRAMMERING",
            (FtAddress32)"MUSIK OCH LJUDEFFEKTER",
            (FtAddress32)"LISATEAMET",
            (FtAddress32)"PRODUKTIONSASSISTENT",
            (FtAddress32)"KOMPL. GRAFIK",
            (FtAddress32)"ASSISTERANDE PRODUCENT",
            (FtAddress32)"RcR JOYSTICKEN TILL",
            (FtAddress32)"ALLA DESS MAXPUNKTER,",
            (FtAddress32)"CENTRERA SEDAN OCH",
            (FtAddress32)"TRYCK Pa EN KNAPP.",
            (FtAddress32)"",
            (FtAddress32)"V.G. KALIBRERA",
            (FtAddress32)"JOYSTICKEN I",
            (FtAddress32)"KONTROLLPANELEN",
            (FtAddress32)"I WINDOWS 95.",
            (FtAddress32)"",
            (FtAddress32)"STYR RATTEN Sa LaNGT DET",
            (FtAddress32)"GaR aT BaDA HaLL OCH",
            (FtAddress32)"TRYCK BaDA PEDALERNA I",
            (FtAddress32)"GOLVET. CENTRERA SEDAN",
            (FtAddress32)"OCH TRYCK Pa EN KNAPP.",
            (FtAddress32)"V.G.",
            (FtAddress32)"KALIBRERA",
            (FtAddress32)"RATTEN I",
            (FtAddress32)"KONTROLLPANELEN",
            (FtAddress32)"I WINDOWS 95.",
            (FtAddress32)"VAR GOD VbNTA",
            (FtAddress32)"LADDAR",
            (FtAddress32)"AVSLUTA?",
            (FtAddress32)"aTERSTbLL INST.?",
            (FtAddress32)"aTERSTbLL SPcKBIL?"
        },
        { /* français */
            (FtAddress32)"TOUCHE DEJA DEFINIE",
            (FtAddress32)"APPUYEZ SUR UNE TOUCHE",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"",
            (FtAddress32)"JOUEUR 1, CHOISISSEZ VOTRE VOITURE",
            (FtAddress32)"JOUEUR 2, CHOISISSEZ VOTRE VOITURE",
            (FtAddress32)"JEU RESEAU",
            (FtAddress32)"CIRCUIT",
            (FtAddress32)"JOUEURS",
            (FtAddress32)"APPUYEZ SUR ENTREE",
            (FtAddress32)"CONNEXION CLIENT...",
            (FtAddress32)"ATTENTE DES JOUEURS",
            (FtAddress32)"CONCEPTION JEU",
            (FtAddress32)"ANIMATION D'INTRO",
            (FtAddress32)"PRODUCTEUR",
            (FtAddress32)"PRODUCTEUR INTERNE",
            (FtAddress32)"CHEF DE PROJET",
            (FtAddress32)"INFOGRAPHIE",
            (FtAddress32)"PROGRAMMATION SUPPL.",
            (FtAddress32)"MUSIQUE ET EFFETS SON.",
            (FtAddress32)"LISA TEAM",
            (FtAddress32)"ASSISTANT DE PRODUCTION",
            (FtAddress32)"INFOGRAPHIE SUPPL.",
            (FtAddress32)"PRODUCTEUR ASSISTANT",
            (FtAddress32)"POUSSEZ LE JOYSTICK",
            (FtAddress32)"AU MAXIMUM DE SES",
            (FtAddress32)"POSITIONS, PUIS CENTREZ",
            (FtAddress32)"ET APPUYEZ SUR UN BOUTON",
            (FtAddress32)"",
            (FtAddress32)"CALIBREZ LE JOYSTICK",
            (FtAddress32)"A PARTIR DU PANNEAU",
            (FtAddress32)"DE CONFIGURATION",
            (FtAddress32)"DE WINDOWS 95.",
            (FtAddress32)"",
            (FtAddress32)"TOURNEZ LE VOLANT A SES",
            (FtAddress32)"MAXIMUMS, POUSSEZ LES",
            (FtAddress32)"PEDALES VERS LE BAS,",
            (FtAddress32)"PUIS CENTREZ-LE ET",
            (FtAddress32)"APPUYEZ SUR UN BOUTON.",
            (FtAddress32)"CALIBREZ LE VOLANT",
            (FtAddress32)"ET LES PEDALES A",
            (FtAddress32)"PARTIR DU PANNEAU",
            (FtAddress32)"DE CONFIGURATION",
            (FtAddress32)"DE WINDOWS 95.",
            (FtAddress32)"PLEASE WAIT",
            (FtAddress32)"CHARGEMENT",
            (FtAddress32)"QUITTER?",
            (FtAddress32)"RESTAURER PARAMETRES?",
            (FtAddress32)"REINIT. VOITURE FANTOME?"
        }
    },
    {
        (FtAddress32)"OSKAR BURMAN",
        (FtAddress32)"MIKAEL EMTINGER",
        (FtAddress32)"JIMMY GUSTAFSSON",
        (FtAddress32)"CARL LUNDQVIST",
        (FtAddress32)"PETER ZETTERBERG",
        (FtAddress32)"MICHAEL BRUNNSTRcM",
        (FtAddress32)"HANS HbRRcD",
        (FtAddress32)"TORD JANSSON",
        (FtAddress32)"TONY HINDS",
        (FtAddress32)"TOMAS ANDERSSON",
        (FtAddress32)"MIKKO TbHTINEN",
        (FtAddress32)"DANIEL STRANDGREN",
        (FtAddress32)"NILS-ERIK KARLSSON",
        (FtAddress32)"CHRISTIAN BJcRKLUND",
        (FtAddress32)"PETRA KARLSSON",
        (FtAddress32)"KLAUS LYNGELED",
        (FtAddress32)"MARCUS IREMONGER",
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
FtAddress32 g_menu_car_short_names[12] = {
    (FtAddress32)"COO",
    (FtAddress32)"BAN",
    (FtAddress32)"VAC",
    (FtAddress32)"ENF",
    (FtAddress32)"RED",
    (FtAddress32)"BUS",
    (FtAddress32)"MON",
    (FtAddress32)"BUG",
    (FtAddress32)"SMO",
    (FtAddress32)"VEG",
    (FtAddress32)"IGN",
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

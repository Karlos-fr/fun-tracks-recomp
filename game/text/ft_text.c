/**
 * @file ft_text.c
 * @brief Textes du jeu dans ses six langues (anglais, allemand, italien, espagnol, suédois,
 * français), écrits en clair et compilés dans l'exécutable.
 *
 * Origine : textes des tables de 1997 (game_lifecycle_graphics.c, menu_text_tables.c), réunis
 * par la recomp (docs/LANGUAGES_PLAN.md, étape 3). Une correction : la version française disait
 * « ECHEC DE CONNEXION » en attendant l'hôte d'une partie en réseau.
 */
#include "game/text/ft_text.h"

#include <stddef.h>
#include <string.h>

/** Traductions de chaque texte, dans l'ordre des langues (FtLanguage). */
static const char *const s_texts[FT_TEXT_COUNT][FT_LANGUAGE_COUNT] = {
    [FT_TEXT_TRACK_MOOSEJAW_FALLS] = {
        "MOOSEJAW FALLS",
        "MOOSEJAW FALLS",
        "MOOSEJAW FALLS",
        "MOOSEJAW FALLS",
        "MOOSEJAW FALLS",
        "MOOSEJAW FALLS"
    },
    [FT_TEXT_TRACK_GOLD_RUSH] = {
        "GOLD RUSH",
        "GOLD RUSH",
        "GOLD RUSH",
        "GOLD RUSH",
        "GOLD RUSH",
        "GOLD RUSH"
    },
    [FT_TEXT_TRACK_SNAKE_ISLAND] = {
        "SNAKE ISLAND",
        "SNAKE ISLAND",
        "SNAKE ISLAND",
        "SNAKE ISLAND",
        "SNAKE ISLAND",
        "SNAKE ISLAND"
    },
    [FT_TEXT_TRACK_LOST_RUINS] = {
        "LOST RUINS",
        "LOST RUINS",
        "LOST RUINS",
        "LOST RUINS",
        "LOST RUINS",
        "LOST RUINS"
    },
    [FT_TEXT_TRACK_YODEL_PEAKS] = {
        "YODEL PEAKS",
        "YODEL PEAKS",
        "YODEL PEAKS",
        "YODEL PEAKS",
        "YODEL PEAKS",
        "YODEL PEAKS"
    },
    [FT_TEXT_TRACK_CAPE_THOR] = {
        "CAPE THOR",
        "CAPE THOR",
        "CAPE THOR",
        "CAPE THOR",
        "CAPE THOR",
        "CAPE THOR"
    },
    [FT_TEXT_TRACK_TOKYO_BULLET] = {
        "TOKYO BULLET",
        "TOKYO BULLET",
        "TOKYO BULLET",
        "TOKYO BULLET",
        "TOKYO BULLET",
        "TOKYO BULLET"
    },
    [FT_TEXT_PAUSE_CONTINUE] = {
        "CONTINUE",
        "WEITER",
        "CONTINUA",
        "CONTINUAR",
        "FORTSÄTT",
        "CONTINUER"
    },
    [FT_TEXT_PAUSE_RESTART] = {
        "RESTART",
        "NEUSTART",
        "RIAVVIA",
        "REINICIAR",
        "STARTA OM",
        "REDEMARRER"
    },
    [FT_TEXT_PAUSE_QUIT] = {
        "QUIT",
        "BEENDEN",
        "ESCI",
        "SALIR",
        "AVSLUTA",
        "QUITTER"
    },
    [FT_TEXT_PAUSE_CD_TRACK] = {
        "CD TRACK",
        "CD-TITEL",
        "BRANO CD",
        "PISTA CD",
        "CD-SPÅR",
        "PISTE CD "
    },
    [FT_TEXT_PAUSE_RETRY] = {
        "RETRY",
        "NOCHMAL",
        "RIPROVA",
        "REINTENTAR",
        "NYTT FÖRSÖK",
        "REESSAYER"
    },
    [FT_TEXT_PAUSE_DEFAULT] = {
        "DEFAULT",
        "NORMAL",
        "PREDEF.",
        "POR DEF.",
        "STANDARD",
        "DEFAUT"
    },
    [FT_TEXT_PAUSE_RANDOM] = {
        "RANDOM",
        "ZUFÄLLIG",
        "A CASO",
        "ALEATORIO",
        "SLUMP",
        "ALEATOIRE"
    },
    [FT_TEXT_QUIT_PROMPT] = {
        "QUIT? (Y/N)",
        "BEENDEN? (J/N)",
        "ESCI? (S/N)",
        "¿SALIR? (S/N)",
        "AVSLUTA? (J/N)",
        "QUITTER? (O/N)"
    },
    [FT_TEXT_RESTART_PROMPT] = {
        "RESTART? (Y/N)",
        "NEUSTART? (J/N)",
        "RIAVVIA? (S/N)",
        "¿REINICIAR? (S/N)",
        "STARTA OM? (J/N)",
        "REDEMARRER? (O/N)"
    },
    [FT_TEXT_LOADING] = {
        "LOADING",
        "LADE...",
        "CARICAMENTO",
        "CARGANDO",
        "LADDAR",
        "CHARGEMENT"
    },
    [FT_TEXT_TRACK_RESULTS] = {
        "TRACK RESULTS",
        "STRECKENERGEBNISSE",
        "RISULTATI",
        "RESULTADO",
        "BANRESULTAT",
        "RESULTATS DU CIRCUIT"
    },
    [FT_TEXT_TRACK_SCORE] = {
        "TRACK SCORE",
        "STRECKENERGEBNIS",
        "PUNTEGGIO",
        "PUNTUACION",
        "BANPOÄNG",
        "SCORE DU CIRCUIT"
    },
    [FT_TEXT_TOTAL_SCORE] = {
        "TOTAL SCORE",
        "PUNKTE GESAMT",
        "PUNTEGGIO TOTALE",
        "PUNTUACIÓN TOTAL",
        "TOTAL POÄNG",
        "SCORE TOTAL"
    },
    [FT_TEXT_PLAY_TRACK_AGAIN] = {
        "PLAY TRACK AGAIN? (Y/N)",
        "NOCHMAL FAHREN? (J/N)",
        "VUOI RIGIOCARE SULLA STESSA PISTA? (S/N)",
        "¿COMPETIR OTRA VEZ? (S/N)",
        "SPELA BANAN IGEN? (J/N)",
        "RECOMMENCER LE CIRCUIT? (O/N)"
    },
    [FT_TEXT_WAITING_FOR_HOST] = {
        "WAITING FOR HOST",
        "WARTE AUF HOST",
        "IN ATTESA DI UN HOST",
        "ESPERANDO AL ANFITRION",
        "VÄNTAR PÅ SERVER",
        "ATTENTE DE L'HOTE"
    },
    [FT_TEXT_PRESS_RETURN_TO_CONTINUE] = {
        "PRESS RETURN TO CONTINUE",
        "ENTER DRÜCKEN",
        "PREMI INVIO PER CONTINUARE",
        "PULSA INTRO PARA CONTINUAR",
        "TRYCK RETURN FÖR ATT FORTSÄTTA",
        "APPUYEZ SUR ENTREE POUR CONTINUER"
    },
    [FT_TEXT_INSERT_CD_LINE1] = {
        "PLEASE INSERT THE IGNITION CD",
        "BITTE LEGEN SIE DIE BLEIFUSS FUN",
        "INSERISCI IL CD DI IGNITION",
        "PLEASE INSERT THE IGNITION CD",
        "PLEASE INSERT THE IGNITION CD",
        "INSEREZ LE CD-ROM FUN TRACKS ET"
    },
    [FT_TEXT_INSERT_CD_LINE2] = {
        "AND PRESS RETURN.",
        "CD EIN UND DRÜCKEN SIE RETURN.",
        "E PREMI INVIO.",
        "AND PRESS RETURN.",
        "AND PRESS RETURN.",
        "APPUYEZ SUR LA TOUCHE ENTREE."
    },
    [FT_TEXT_PLAYER_QUIT] = {
        "%s HAS QUIT THE GAME",
        "%s HAT DAS SPIEL VERLASSEN",
        "%s HA ABBANDONATO LA PARTITA",
        "%s HA ABANDONADO EL JUEGO",
        "%s HAR AVSLUTAT SPELET",
        "%s A QUITTE LA PARTIE"
    },
    [FT_TEXT_HOST_QUIT] = {
        "HOST HAS QUIT THE GAME",
        "DER HOST HAT DAS SPIEL VERLASSEN",
        "L'HOST HA ABBANDONATO LA PARTITA",
        "EL ANFITRION HA ABANDONADO EL JUEGO",
        "VÄRDDATORN HAR AVSLUTAT SPELET",
        "LE CLIENT A QUITTE LA PARTIE"
    },
    [FT_TEXT_HOST_RESTARTING] = {
        "HOST IS RESTARTING GAME",
        "DER HOST STARTET DAS SPIEL NEU",
        "L'HOST STA RIAVVIANDO LA PARTITA",
        "EL ANFITRION ESTA REINICIANDO EL JUEGO",
        "VÄRDDATORN STARTAR OM SPELET",
        "LE CLIENT REDEMARRE LA PARTIE"
    },
    [FT_TEXT_DIFFICULTY_COMPLETED] = {
        "YOU HAVE COMPLETED THIS DIFFICULTY LEVEL! PRESS RETURN",
        "SEHR GUT! SIE HABEN DIESEN SCHWIERIGKEITSGRAD GEMEISTERT!",
        "BRAVO! HAI COMPLETATO QUESTO DIFFICILE LIVELLO!",
        "¡BIEN HECHO HAS COMPLETADO ESTE DIFICIL NIVEL! PULSA INTRO",
        "DU HAR KLARAT DENNA NIVÅ! TRYCK RETURN",
        "VOUS AVEZ TERMINE CE NIVEAU DE DIFFICULTE! APPUYEZ SUR ENTREE"
    },
    [FT_TEXT_NEXT_TRACK] = {
        "WELL DONE! PRESS RETURN TO ADVANCE TO NEXT TRACK",
        "MIT ENTER GEHT´S ZUR NÄCHSTEN STRECKE",
        "PREMI INVIO PER ACCEDERE ALLA PISTA SUCCESSIVA",
        "PULSA INTRO PARA AVANZAR A LA SIGUIENTE PISTA",
        "BRA GJORT! TRYCK RETURN FÖR ATT KOMMA TILL NÄSTA BANA",
        "APPUYEZ SUR ENTREE POUR AVANCER JUSQU'AU CIRCUIT SUIVANT"
    },
    [FT_TEXT_PLACE_REQUIRED_LINE1] = {
        "SORRY, YOU MUST REACH THIRD",
        "SIE MÜSSEN MINDESTENS DEN DRITTEN",
        "CI DISPIACE, DEVI ARRIVARE ALMENO",
        "LO SIENTO, DEBES OBTENER LA TERCERA",
        "TYVÄRR, DU MÅSTE NÅ TREDJE PLATS",
        "DESOLE, VOUS DEVEZ ARRIVER AU"
    },
    [FT_TEXT_PLACE_REQUIRED_LINE2] = {
        "PLACE OR BETTER TO PROCEED.",
        "PLATZ ERREICHEN UM WEITERZUKOMMEN.",
        "TERZO PER POTER CONTINUARE.",
        "PLAZA O UNA MEJOR PARA CONTINUAR",
        "ELLER BÄTTRE FÖR ATT FÅ FORTSÄTTA",
        "MOINS TROISIEME POUR CONTINUER"
    },
    [FT_TEXT_DIFFICULTY_NOVICE] = {
        "NOVICE",
        "ANFÄNGER",
        "PRINCIPIANTI",
        "NOVATO",
        "NYBÖRJAR",
        "DEBUTANT"
    },
    [FT_TEXT_DIFFICULTY_AMATEUR] = {
        "AMATEUR",
        "AMATEUR",
        "DILETTANTI",
        "AMATEUR",
        "AMATÖR",
        "AMATEUR"
    },
    [FT_TEXT_DIFFICULTY_PRO] = {
        "PRO",
        "PROFI",
        "PRO",
        "PRO",
        "PRO",
        "PRO"
    },
    [FT_TEXT_DIFFICULTY_MIRROR] = {
        "MIRROR MODE",
        "SPIEGELMODUS",
        "SPECCHIO",
        "MODO ESPEJO",
        "SPEGEL",
        "MODE MIRROIR"
    },
    [FT_TEXT_POINTS_FORMAT] = {
        "%d PTS",
        "%d PUNKT.",
        "%d PTS",
        "%d PTS",
        "%d POÄNG",
        "%d POINTS"
    },
    [FT_TEXT_CHAMPIONSHIP_CONGRATULATIONS] = {
        "CONGRATULATIONS!",
        "SUPER!",
        "CONGRATULAZIONI!",
        "¡FELICIDADES!",
        "GRATTIS!",
        "FELICITATIONS !"
    },
    [FT_TEXT_CHAMPIONSHIP_COMPLETED_THE] = {
        "YOU HAVE COMPLETED THE",
        "SIE HABEN DIE",
        "HAI COMPLETATO IL",
        "HAS COMPLETADO EL",
        "DU HAR KLARAT",
        "VOUS AVEZ TERMINE LE"
    },
    [FT_TEXT_CHAMPIONSHIP_CHAMPIONSHIP_NAME] = {
        "%s CHAMPIONSHIP",
        "%s MEISTERSCHAFT",
        "CAMPIONATO %s",
        "CAMPEONATO %s",
        "%s-NIVÅN",
        "CHAMPIONNAT %s"
    },
    [FT_TEXT_CHAMPIONSHIP_FIRST_PLACE] = {
        "AT FIRST PLACE WITH",
        "AUF DEM ERSTEN PLATZ",
        "PRIMO CLASSIFICATO CON",
        "EN PRIMERA POSICION CON",
        "PÅ FÖRSTA PLATS",
        "A LA PREMIERE PLACE AVEC"
    },
    [FT_TEXT_CHAMPIONSHIP_SECOND_PLACE] = {
        "AT SECOND PLACE WITH",
        "AUF DEM ZWEITEN PLATZ",
        "SECONDO CLASSIFICATO CON",
        "EN SEGUNDA POSICION CON",
        "PÅ ANDRA PLATS",
        "A LA SECONDE PLACE AVEC"
    },
    [FT_TEXT_CHAMPIONSHIP_THIRD_PLACE] = {
        "AT THIRD PLACE WITH",
        "AUF DEM DRITTEN PLATZ",
        "TERZO CLASSIFICATO CON",
        "EN TERCERA POSICION CON",
        "PÅ TREDJE PLATS",
        "A LA TROISIEME PLACE AVEC"
    },
    [FT_TEXT_CHAMPIONSHIP_SCORE] = {
        "A SCORE OF %d PTS.",
        "MIT %d PUNKTEN GESCHAFFT!",
        "UN PUNTEGGIO DI %d PUNTI",
        "UNA PUNTUACION DE %d PTS.",
        "MED %d POÄNG.",
        "UN SCORE DE %d POINTS."
    },
    [FT_TEXT_TRY_LEAGUE] = {
        "NOW TRY THE %s LEAGUE!",
        "VERSUCHEN SIE JETZT DIE %s STUFE",
        "ORA PROVA IL CAMPIONATO %s!",
        "AHORA PRUEBA LA LIGA %s!",
        "NU KAN DU PROVA %s-NIVÅN!",
        "ESSAYEZ LE CHAMPIONNAT %s!"
    },
    [FT_TEXT_GOLD_STATUE_LINE1] = {
        "YOU MUST ACHIEVE THE",
        "SIE MÜSSEN DEN GOLD-POKAL GEWINNEN",
        "PER POTER AVANZARE DEVI",
        "DEBES OBTENER LA ESTATUA",
        "DU MÅSTE FÅ GULDSTATYETTEN",
        "VOUS DEVEZ ATTEINDRE LA"
    },
    [FT_TEXT_GOLD_STATUE_LINE2] = {
        "GOLD STATUE TO ADVANCE.",
        "UM ZUR NÄCHSTEN STUFE ZU GELANGEN.",
        "OTTENERE LA STATUA D'ORO.",
        "DE ORO PARA AVANZAR.",
        "FÖR ATT FORTSÄTTA.",
        "STATUE D'OR POUR AVANCER."
    },
    [FT_TEXT_PLAYER_ELIMINATED] = {
        "%s IS OUT",
        "%s IST AUSGESCHIEDEN",
        "%s È FUORI",
        "%s ESTA FUERA",
        "%s ÄR UTE",
        "%s EST ELIMINE"
    },
    [FT_TEXT_WAITING_FOR_PLAYERS] = {
        "WAITING FOR OTHER PLAYERS",
        "WARTE AUF WEITERE SPIELER",
        "IN ATTESA DI ALTRI GIOCATORI",
        "ESPERANDO A OTROS JUGADORES",
        "VÄNTAR PÅ ANDRA SPELARE",
        "ATTENTE DES AUTRES JOUEURS"
    },
    [FT_TEXT_MENU_00_KEY_ALREADY_ASSIGNED] = {
        "KEY ALREADY ASSIGNED",
        "BELEGTE TASTE",
        "TASTO GIA ASSEGNATO",
        "TECLA YA DEFINIDA",
        "TANGENTEN ANVÄNDS REDAN",
        "TOUCHE DEJA DEFINIE"
    },
    [FT_TEXT_MENU_01_PRESS_ANY_KEY] = {
        "PRESS ANY KEY",
        "TASTE DRÜCKEN",
        "PREMI UN TASTO QUALSIASI",
        "PULSA UNA TECLA",
        "TRYCK PÅ VALFRI TANGENT",
        "APPUYEZ SUR UNE TOUCHE"
    },
    [FT_TEXT_MENU_02_EMPTY_2] = {
        "",
        "",
        "",
        "",
        "",
        ""
    },
    [FT_TEXT_MENU_03_EMPTY_3] = {
        "",
        "",
        "",
        "",
        "",
        ""
    },
    [FT_TEXT_MENU_04_EMPTY_4] = {
        "",
        "",
        "",
        "",
        "",
        ""
    },
    [FT_TEXT_MENU_05_PLAYER_1_SELECT_YOUR_CAR] = {
        "PLAYER 1, SELECT YOUR CAR",
        "SPIELER 1, WAGEN WÄHLEN",
        "GIOCATORE 1, SELEZIONA LA VETTURA",
        "JUGADOR 1, SELECCIONA TU COCHE",
        "SPELARE 1, VÄLJ BIL",
        "JOUEUR 1, CHOISISSEZ VOTRE VOITURE"
    },
    [FT_TEXT_MENU_06_PLAYER_2_SELECT_YOUR_CAR] = {
        "PLAYER 2, SELECT YOUR CAR",
        "SPIELER 2, WAGEN WÄHLEN",
        "GIOCATORE 2, SELEZIONA LA VETTURA",
        "JUGADOR 2, SELECCIONA TU COCHE",
        "SPELARE 2, VÄLJ BIL",
        "JOUEUR 2, CHOISISSEZ VOTRE VOITURE"
    },
    [FT_TEXT_MENU_07_NETWORK_GAME] = {
        "NETWORK GAME",
        "NETZWERKSPIEL",
        "PARTITA IN RETE",
        "JUEGO DE RED",
        "NÄTVERKSSPEL",
        "JEU RESEAU"
    },
    [FT_TEXT_MENU_08_TRACK] = {
        "TRACK",
        "STRECKE",
        "PISTA",
        "PISTA",
        "BANA",
        "CIRCUIT"
    },
    [FT_TEXT_MENU_09_PLAYERS] = {
        "PLAYERS",
        "SPIELER",
        "GIOCATORI",
        "JUGADORES",
        "SPELARE",
        "JOUEURS"
    },
    [FT_TEXT_MENU_10_PRESS_RETURN_TO_START] = {
        "PRESS RETURN TO START",
        "ENTER ZUM STARTEN",
        "PREMI INVIO PER INIZIARE",
        "PULSA INTRO PARA EMPEZAR",
        "RETURN FÖR ATT STARTA",
        "APPUYEZ SUR ENTREE"
    },
    [FT_TEXT_MENU_11_CONNECTING_TO_HOST] = {
        "CONNECTING TO HOST...",
        "VERBINDE MIT HOST...",
        "COLLEGAM. CON L'HOST",
        "CONECTANDO CON ANFITRIÓN...",
        "ANSLUTER TILL SERVER...",
        "CONNEXION CLIENT..."
    },
    [FT_TEXT_MENU_12_WAITING_FOR_PLAYERS] = {
        "WAITING FOR PLAYERS",
        "WARTE AUF SPIELER",
        "IN ATTESA DI GIOCATORI",
        "ESPERANDO A LOS JUGADORES",
        "VÄNTAR PÅ SPELARE",
        "ATTENTE DES JOUEURS"
    },
    [FT_TEXT_MENU_13_GAME_DESIGN] = {
        "GAME DESIGN",
        "SPIELDESIGN",
        "DESIGN DI GIOCO",
        "DISEÑO DEL JUEGO",
        "SPELDESIGN",
        "CONCEPTION JEU"
    },
    [FT_TEXT_MENU_14_INTRO_ANIMATION] = {
        "INTRO ANIMATION",
        "INTRO-ANIMATION",
        "ANIMAZIONE INTRODUTTIVA",
        "ANIMACIÓN INTRODUCTORIA",
        "INTRO-ANIMATION",
        "ANIMATION D'INTRO"
    },
    [FT_TEXT_MENU_15_PRODUCER] = {
        "PRODUCER",
        "PRODUZENT",
        "PRODUTTORE",
        "PRODUCTOR",
        "PRODUCENT",
        "PRODUCTEUR"
    },
    [FT_TEXT_MENU_16_INTERNAL_PRODUCER] = {
        "INTERNAL PRODUCER",
        "INTERNER PRODUZENT",
        "PRODUTTORE INTERNO",
        "PRODUCTOR INTERNO",
        "INTERNPRODUCENT",
        "PRODUCTEUR INTERNE"
    },
    [FT_TEXT_MENU_17_TEAM_LEADER] = {
        "TEAM LEADER",
        "TEAMLEITUNG",
        "CAPO SQUADRA",
        "LIDER DE EQUIPO",
        "TEAMCHEF",
        "CHEF DE PROJET"
    },
    [FT_TEXT_MENU_18_GRAPHICS] = {
        "GRAPHICS",
        "GRAFIK",
        "GRAFICA",
        "GRAFICOS",
        "GRAFIK",
        "INFOGRAPHIE"
    },
    [FT_TEXT_MENU_19_ADDITIONAL_PROGRAMMING] = {
        "ADDITIONAL PROGRAMMING",
        "KOMPL. PROGRAMMIERUNG",
        "PROGR. ADDIZIONALE",
        "PROGRAMACION ADICIONAL",
        "KOMPL. PROGRAMMERING",
        "PROGRAMMATION SUPPL."
    },
    [FT_TEXT_MENU_20_MUSIC_AND_SOUND_FX] = {
        "MUSIC AND SOUND FX",
        "MUSIK UND SOUNDEFFEKTE",
        "MUSICA ED EFFETTI SONORI",
        "MUSICA Y EFECTOS DE SON.",
        "MUSIK OCH LJUDEFFEKTER",
        "MUSIQUE ET EFFETS SON."
    },
    [FT_TEXT_MENU_21_LISA_TEAM] = {
        "LISA TEAM",
        "LISA-TEAM",
        "TEAM LISA",
        "EQUIPO DE LISA",
        "LISATEAMET",
        "LISA TEAM"
    },
    [FT_TEXT_MENU_22_PRODUCTION_ASSISTANT] = {
        "PRODUCTION ASSISTANT",
        "PRODUKTIONSASSISTENZ",
        "ASS. ALLA PRODUZIONE",
        "ASISTENTE DE PRODUCCIÓN",
        "PRODUKTIONSASSISTENT",
        "ASSISTANT DE PRODUCTION"
    },
    [FT_TEXT_MENU_23_ADDITIONAL_GRAPHICS] = {
        "ADDITIONAL GRAPHICS",
        "ZUSÄTZLICHE GRAFIKEN",
        "GRAFICA ADDIZIONALE",
        "GRAFICOS ADICIONALES",
        "KOMPL. GRAFIK",
        "INFOGRAPHIE SUPPL."
    },
    [FT_TEXT_MENU_24_ASSISTANT_PRODUCER] = {
        "ASSISTANT PRODUCER",
        "WEITERE PRODUKTION",
        "VICE-PRODUTTORE",
        "PRODUCTOR ASISTENTE",
        "ASSISTERANDE PRODUCENT",
        "PRODUCTEUR ASSISTANT"
    },
    [FT_TEXT_MENU_25_PUSH_THE_JOYSTICK] = {
        "PUSH THE JOYSTICK",
        "JOYSTICK IN ALLE",
        "SPINGI IL JOYSTICK",
        "EMPUJA EL JOYSTICK EN",
        "RÖR JOYSTICKEN TILL",
        "POUSSEZ LE JOYSTICK"
    },
    [FT_TEXT_MENU_26_TO_ALL_ITS_MAXIMUM] = {
        "TO ALL ITS MAXIMUM",
        "EXTREMPOSITIONEN FÜHREN,",
        "FINO AI PUNTI",
        "TODAS LAS POSICIONES,",
        "ALLA DESS MAXPUNKTER,",
        "AU MAXIMUM DE SES"
    },
    [FT_TEXT_MENU_27_POSITIONS_THEN_CENTER] = {
        "POSITIONS, THEN CENTER",
        "DANN ZENTRIEREN UND",
        "MASSIMI, POI CENTRALO",
        "LUEGO CENTRALO Y",
        "CENTRERA SEDAN OCH",
        "POSITIONS, PUIS CENTREZ"
    },
    [FT_TEXT_MENU_28_AND_PRESS_A_BUTTON] = {
        "AND PRESS A BUTTON.",
        "EINEN KNOPF DRÜCKEN.",
        "E PREMI IL PULSANTE A.",
        "PULSA UN BOTON.",
        "TRYCK PÅ EN KNAPP.",
        "ET APPUYEZ SUR UN BOUTON"
    },
    [FT_TEXT_MENU_29_EMPTY_29] = {
        "",
        "",
        "",
        "",
        "",
        ""
    },
    [FT_TEXT_MENU_30_PLEASE_CALIBRATE] = {
        "PLEASE CALIBRATE",
        "BITTE KALIBRIEREN SIE",
        "CALIBRA IL",
        "POR FAVOR CALIBRA",
        "V.G. KALIBRERA",
        "CALIBREZ LE JOYSTICK"
    },
    [FT_TEXT_MENU_31_THE_JOYSTICK_IN] = {
        "THE JOYSTICK IN",
        "DEN JOYSTICK MIT",
        "JOYSTICK SUL",
        "EL JOYSTICK EN EL",
        "JOYSTICKEN I",
        "A PARTIR DU PANNEAU"
    },
    [FT_TEXT_MENU_32_THE_WINDOWS_95] = {
        "THE WINDOWS 95",
        "HILFE DER WINDOWS-",
        "PANNELLO DI CONTROLLO ",
        "PANEL DE CONTROL",
        "KONTROLLPANELEN",
        "DE CONFIGURATION"
    },
    [FT_TEXT_MENU_33_CONTROL_PANEL] = {
        "CONTROL PANEL.",
        "SYSTEMSTEUERUNG.",
        "DI WINDOWS 95.",
        "DE WINDOWS 95.",
        "I WINDOWS 95.",
        "DE WINDOWS 95."
    },
    [FT_TEXT_MENU_34_EMPTY_34] = {
        "",
        "",
        "",
        "",
        "",
        ""
    },
    [FT_TEXT_MENU_35_TURN_THE_WHEEL_TO_ITS] = {
        "TURN THE WHEEL TO ITS",
        "DREHEN SIE DAS LENKRAD",
        "GIRA IL VOLANTE FINO AL",
        "GIRA EL VOLANTE A",
        "STYR RATTEN SÅ LÅNGT DET",
        "TOURNEZ LE VOLANT A SES"
    },
    [FT_TEXT_MENU_36_MAXIMUM_LEFT_AND_RIGHT] = {
        "MAXIMUM LEFT AND RIGHT",
        "IN DIE EXTREMPOSITIONEN.",
        "PUNTO MASSIMO A SINISTRA",
        "IZQUIERDA Y DERECHA",
        "GÅR ÅT BÅDA HÅLL OCH",
        "MAXIMUMS, POUSSEZ LES"
    },
    [FT_TEXT_MENU_37_AND_PUSH_BOTH_PEDALS] = {
        "AND PUSH BOTH PEDALS",
        "TRETEN SIE BEIDE PEDALE",
        "E DESTRA E PREMI",
        "Y PULSA AMBOS PEDALES",
        "TRYCK BÅDA PEDALERNA I",
        "PEDALES VERS LE BAS,"
    },
    [FT_TEXT_MENU_38_TO_THE_FLOOR_THEN_CENTER] = {
        "TO THE FLOOR, THEN CENTER",
        "DURCH. DANACH ZENTRIEREN",
        "ENTRAMBI I PEDALI FINO",
        "HASTA EL SUELO, LUEGO",
        "GOLVET. CENTRERA SEDAN",
        "PUIS CENTREZ-LE ET"
    },
    [FT_TEXT_MENU_39_AND_PRESS_A_BUTTON] = {
        "AND PRESS A BUTTON.",
        "UND EINEN KNOPF DRÜCKEN.",
        "IN FONDO, POI CENTRALO",
        "CENTRA Y PULSA UN BOTON.",
        "OCH TRYCK PÅ EN KNAPP.",
        "APPUYEZ SUR UN BOUTON."
    },
    [FT_TEXT_MENU_40_PLEASE_CALIBRATE] = {
        "PLEASE CALIBRATE",
        "BITTE KALIBRIEREN",
        "CALIBRA IL",
        "PULSA CALIBRAR",
        "V.G.",
        "CALIBREZ LE VOLANT"
    },
    [FT_TEXT_MENU_41_THE_STEERING_WHEEL] = {
        "THE STEERING-WHEEL",
        "SIE DAS LENKRAD",
        "VOLANTE E I",
        "EL VOLANTE",
        "KALIBRERA",
        "ET LES PEDALES A"
    },
    [FT_TEXT_MENU_42_AND_PEDALS_IN] = {
        "AND PEDALS IN",
        "UND DIE PEDALE",
        "PEDALI SUL",
        "Y LOS PEDALES EN",
        "RATTEN I",
        "PARTIR DU PANNEAU"
    },
    [FT_TEXT_MENU_43_THE_WINDOWS_95] = {
        "THE WINDOWS 95",
        "IN DER WINDOWS-",
        "PANNELLO DI CONTROLLO",
        "EL PANEL DE CONTROL",
        "KONTROLLPANELEN",
        "DE CONFIGURATION"
    },
    [FT_TEXT_MENU_44_CONTROL_PANEL] = {
        "CONTROL PANEL.",
        "SYSTEMSTEUERUNG.",
        "DI WINDOWS 95.",
        "DE WINDOWS 95.",
        "I WINDOWS 95.",
        "DE WINDOWS 95."
    },
    [FT_TEXT_MENU_45_PLEASE_WAIT] = {
        "PLEASE WAIT",
        "PLEASE WAIT",
        "ATTENDI",
        "PLEASE WAIT",
        "VAR GOD VÄNTA",
        "PLEASE WAIT"
    },
    [FT_TEXT_MENU_46_LOADING] = {
        "LOADING",
        "LADE...",
        "CARICAMENTO IN CORSO",
        "CARGANDO",
        "LADDAR",
        "CHARGEMENT"
    },
    [FT_TEXT_MENU_47_QUIT] = {
        "QUIT?",
        "BEENDEN?",
        "ESCI?",
        "¿SALIR?",
        "AVSLUTA?",
        "QUITTER?"
    },
    [FT_TEXT_MENU_48_RESTORE_SETTINGS] = {
        "RESTORE SETTINGS?",
        "EINSTELLUNGEN LÖSCHEN?",
        "RIPRISTINI LE IMPOSTAZIONI?",
        "¿RECUPERAR VALORES?",
        "ÅTERSTÄLL INST.?",
        "RESTAURER PARAMETRES?"
    },
    [FT_TEXT_MENU_49_RESET_GHOST_CAR] = {
        "RESET GHOST CAR?",
        "GEISTERWAGEN-RESET?",
        "RESETTA LA V. FANTASMA?",
        "¿RESET COCHE FANTASMA?",
        "ÅTERSTÄLL SPÖKBIL?",
        "REINIT. VOITURE FANTOME?"
    },
    [FT_TEXT_MENU_YES] = {
        "YES",
        "JA",
        "SI",
        "SI",
        "JA",
        "OUI"
    },
    [FT_TEXT_MENU_NO] = {
        "NO",
        "NEIN",
        "NO",
        "NO",
        "NEJ",
        "NON"
    },
    [FT_TEXT_MENU_TURN_LEFT] = {
        "TURN LEFT",
        "LINKS",
        "GIRA A SIN.",
        "IZQUIERDA",
        "VÄNSTER",
        "GAUCHE"
    },
    [FT_TEXT_MENU_TURN_RIGHT] = {
        "TURN RIGHT",
        "RECHTS",
        "GIRA A DESTRA",
        "DERECHA",
        "HÖGER",
        "DROITE"
    },
    [FT_TEXT_MENU_ACC] = {
        "ACC.",
        "GAS",
        "ACCELERA",
        "ACELERAR",
        "ACCELERERA",
        "ACCELERER"
    },
    [FT_TEXT_MENU_BRAKE] = {
        "BRAKE",
        "BREMSE",
        "FRENA",
        "FRENO",
        "BROMSA",
        "FREINER"
    },
    [FT_TEXT_MENU_GEAR_UP] = {
        "GEAR UP",
        "GANG RAUF",
        "AUM. MARCIA",
        "SUBIR MARCHA",
        "VÄXLA UPP",
        "VITESSE SUP."
    },
    [FT_TEXT_MENU_GEAR_DOWN] = {
        "GEAR DOWN",
        "GANG RUNTER",
        "SCALA MARCIA",
        "BAJAR MAR.",
        "VÄXLA NER",
        "VITESSE INF."
    },
    [FT_TEXT_MENU_BOOST] = {
        "BOOST",
        "BOOST",
        "TURBO",
        "TURBO",
        "TURBO",
        "TURBO"
    },
    [FT_TEXT_MENU_REAR_VIEW] = {
        "REAR VIEW",
        "HECKANSICHT",
        "VIS. POST.",
        "VISTA TRAS.",
        "BACKSPEGEL",
        "VUE ARRIERE"
    },
    [FT_TEXT_MENU_DIFFICULTY] = {
        "DIFFICULTY",
        "STUFE",
        "DIFFICOLTA",
        "DIFICULTAD",
        "NIVÅ",
        "DIFFICULTE"
    },
    [FT_TEXT_MENU_NOVICE] = {
        "NOVICE",
        "ANFÄNGER",
        "PRINCIPIANTE",
        "NOVATO",
        "NYBÖRJARE",
        "DEBUTANT"
    },
    [FT_TEXT_MENU_AMATEUR] = {
        "AMATEUR",
        "AMATEUR",
        "DILETTANTE",
        "AMATEUR",
        "AMATÖR",
        "AMATEUR"
    },
    [FT_TEXT_MENU_PRO] = {
        "PRO",
        "PROFI",
        "PRO",
        "PRO",
        "PROFF.",
        "PRO"
    },
    [FT_TEXT_MENU_MIRROR] = {
        "MIRROR",
        "GESPIEGELT",
        "SPECCHIO",
        "ESPEJO",
        "SPEGLAT",
        "MIRROIR"
    },
    [FT_TEXT_MENU_GHOST_CAR] = {
        "GHOST CAR",
        "GEIST",
        "FANTASMA",
        "FANTASMA",
        "SPÖKBIL",
        "FANTOME"
    },
    [FT_TEXT_MENU_OFF] = {
        "OFF",
        "AUS",
        "NO",
        "NO",
        "AV",
        "NON"
    },
    [FT_TEXT_MENU_ON] = {
        "ON",
        "AN",
        "SI",
        "SI",
        "PÅ",
        "OUI"
    },
    [FT_TEXT_MENU_OBSTACLES] = {
        "OBSTACLES",
        "HINDERNISSE",
        "OSTACOLI",
        "OBSTACULOS",
        "HINDER",
        "OBSTACLES"
    },
    [FT_TEXT_MENU_RESOLUTION] = {
        "RESOLUTION",
        "AUFLÖSUNG",
        "RISOLUZIONE",
        "RESOLUCION",
        "UPPLÖSNING",
        "RESOLUTION"
    },
    [FT_TEXT_MENU_320X200] = {
        "320X200",
        "320X200",
        "320X200",
        "320X200",
        "320X200",
        "320X200"
    },
    [FT_TEXT_MENU_640X480] = {
        "640X480",
        "640X480",
        "640X480",
        "640X480",
        "640X480",
        "640X480"
    },
    [FT_TEXT_MENU_800X600] = {
        "800X600",
        "800X600",
        "800X600",
        "800X600",
        "800X600",
        "800X600"
    },
    [FT_TEXT_MENU_SCREEN_SIZE] = {
        "SCREEN SIZE",
        "BILDGRÖSSE",
        "DIM. VIDEATA",
        "PANTALLA",
        "SKÄRMSTORL.",
        "TAILLE ECRAN"
    },
    [FT_TEXT_MENU_TINY] = {
        "TINY",
        "WINZIG",
        "MINI",
        "DIMINUTA",
        "PYTTE",
        "VIGNETTE"
    },
    [FT_TEXT_MENU_SMALL] = {
        "SMALL",
        "KLEIN",
        "PICCOLA",
        "PEQUEÑA",
        "LITEN",
        "PETIT"
    },
    [FT_TEXT_MENU_MEDIUM] = {
        "MEDIUM",
        "MITTEL",
        "MEDIA",
        "MEDIO",
        "MEDIUM",
        "MOYEN"
    },
    [FT_TEXT_MENU_FULL] = {
        "FULL",
        "VOLLBILD",
        "GRANDE",
        "ENTERA",
        "HELSKÄRM",
        "GRAND"
    },
    [FT_TEXT_MENU_MIP_MAPPING] = {
        "MIP MAPPING",
        "MIP-MAPPING",
        "MIP MAPPING",
        "MIP MAPPING",
        "MIP-MAPPNING",
        "LISSAGE"
    },
    [FT_TEXT_MENU_OFF_2] = {
        "OFF",
        "AUS",
        "NO",
        "OFF",
        "AV",
        "NON"
    },
    [FT_TEXT_MENU_ON_2] = {
        "ON",
        "AN",
        "SI",
        "ON",
        "PÅ",
        "OUI"
    },
    [FT_TEXT_MENU_PERSP_POLY] = {
        "PERSP. POLY",
        "PERSP.KORR.",
        "PROSP. POLIG.",
        "PERSP. POLY",
        "PERSP. POLY",
        "POLY. PERSP."
    },
    [FT_TEXT_MENU_SKID_MARKS] = {
        "SKID MARKS",
        "REIFENSPUREN",
        "SEGNI",
        "MARCAS",
        "SLADDSPÅR",
        "TRACES"
    },
    [FT_TEXT_MENU_SMOKE] = {
        "SMOKE",
        "RAUCH",
        "FUMO",
        "HUMO",
        "RÖK",
        "FUMEE"
    },
    [FT_TEXT_MENU_CD_MUSIC] = {
        "CD MUSIC",
        "CD-MUSIK",
        "MUSICA CD",
        "MUSICA CD",
        "CD-MUSIK",
        "MUSIQUE CD"
    },
    [FT_TEXT_MENU_SFX_VOLUME] = {
        "SFX VOLUME",
        "SFX-LAUTST.",
        "VOLUME SFX",
        "VOL. EFECTOS",
        "LJUDEFF.VOL.",
        "VOL. EFFETS"
    },
    [FT_TEXT_MENU_0] = {
        "0",
        "0",
        "0",
        "0",
        "0",
        "0"
    },
    [FT_TEXT_MENU_1] = {
        "1",
        "1",
        "1",
        "1",
        "1",
        "1"
    },
    [FT_TEXT_MENU_2] = {
        "2",
        "2",
        "2",
        "2",
        "2",
        "2"
    },
    [FT_TEXT_MENU_3] = {
        "3",
        "3",
        "3",
        "3",
        "3",
        "3"
    },
    [FT_TEXT_MENU_4] = {
        "4",
        "4",
        "4",
        "4",
        "4",
        "4"
    },
    [FT_TEXT_MENU_5] = {
        "5",
        "5",
        "5",
        "5",
        "5",
        "5"
    },
    [FT_TEXT_MENU_6] = {
        "6",
        "6",
        "6",
        "6",
        "6",
        "6"
    },
    [FT_TEXT_MENU_7] = {
        "7",
        "7",
        "7",
        "7",
        "7",
        "7"
    },
    [FT_TEXT_MENU_8] = {
        "8",
        "8",
        "8",
        "8",
        "8",
        "8"
    },
    [FT_TEXT_MENU_9] = {
        "9",
        "9",
        "9",
        "9",
        "9",
        "9"
    },
    [FT_TEXT_MENU_10] = {
        "10",
        "10",
        "10",
        "10",
        "10",
        "10"
    },
    [FT_TEXT_MENU_CD_TRACK] = {
        "CD TRACK",
        "CD TITEL",
        "BRANO CD",
        "PISTA CD",
        "CD-SPÅR",
        "PISTE CD"
    },
    [FT_TEXT_MENU_RANDOM] = {
        "RANDOM",
        "ZUFÄLLIG",
        "A CASO",
        "ALEATORIA",
        "SLUMP",
        "ALEATOIRE"
    },
    [FT_TEXT_MENU_DEFAULT] = {
        "DEFAULT",
        "STANDARD",
        "PREDEFINITO",
        "POR DEF.",
        "FÖRVALT",
        "DEFAUT"
    },
    [FT_TEXT_MENU_11] = {
        "11",
        "11",
        "11",
        "11",
        "11",
        "11"
    },
    [FT_TEXT_MENU_12] = {
        "12",
        "12",
        "12",
        "12",
        "12",
        "12"
    },
    [FT_TEXT_MENU_13] = {
        "13",
        "13",
        "13",
        "13",
        "13",
        "13"
    },
    [FT_TEXT_MENU_14] = {
        "14",
        "14",
        "14",
        "14",
        "14",
        "14"
    },
    [FT_TEXT_MENU_15] = {
        "15",
        "15",
        "15",
        "15",
        "15",
        "15"
    },
    [FT_TEXT_MENU_16] = {
        "16",
        "16",
        "16",
        "16",
        "16",
        "16"
    },
    [FT_TEXT_MENU_17] = {
        "17",
        "17",
        "17",
        "17",
        "17",
        "17"
    },
    [FT_TEXT_MENU_18] = {
        "18",
        "18",
        "18",
        "18",
        "18",
        "18"
    },
    [FT_TEXT_MENU_19] = {
        "19",
        "19",
        "19",
        "19",
        "19",
        "19"
    },
    [FT_TEXT_MENU_20] = {
        "20",
        "20",
        "20",
        "20",
        "20",
        "20"
    },
    [FT_TEXT_MENU_21] = {
        "21",
        "21",
        "21",
        "21",
        "21",
        "21"
    },
    [FT_TEXT_MENU_22] = {
        "22",
        "22",
        "22",
        "22",
        "22",
        "22"
    },
    [FT_TEXT_MENU_23] = {
        "23",
        "23",
        "23",
        "23",
        "23",
        "23"
    },
    [FT_TEXT_MENU_24] = {
        "24",
        "24",
        "24",
        "24",
        "24",
        "24"
    },
    [FT_TEXT_MENU_25] = {
        "25",
        "25",
        "25",
        "25",
        "25",
        "25"
    },
    [FT_TEXT_MENU_NAME] = {
        "NAME",
        "NAME",
        "NOME",
        "NOMBRE",
        "NAMN",
        "NOM"
    },
    [FT_TEXT_MENU_GEARBOX] = {
        "GEARBOX",
        "SCHALTUNG",
        "CAMBIO",
        "CAMBIO",
        "VÄXELLÅDA",
        "BOITE DE VIT."
    },
    [FT_TEXT_MENU_MANUAL] = {
        "MANUAL",
        "MANUELL",
        "MANUALE",
        "MANUAL",
        "MANUELL",
        "MANUEL"
    },
    [FT_TEXT_MENU_AUTO] = {
        "AUTO",
        "AUTOMATIK",
        "AUTOMATICO",
        "AUTO",
        "AUTOMAT",
        "AUTO"
    },
    [FT_TEXT_MENU_CONTROLS] = {
        "CONTROLS",
        "STEUERUNG",
        "COMANDI",
        "CONTROLES",
        "STYRDON",
        "CONTROLES"
    },
    [FT_TEXT_MENU_KEYBOARD] = {
        "KEYBOARD",
        "TASTATUR",
        "TASTIERA",
        "TECLADO",
        "TANGENTER",
        "CLAVIER"
    },
    [FT_TEXT_MENU_JOYSTICK] = {
        "JOYSTICK",
        "JOYSTICK",
        "JOYSTICK",
        "JOYSTICK",
        "JOYSTICK",
        "JOYSTICK"
    },
    [FT_TEXT_MENU_PEDALS] = {
        "PEDALS",
        "LENKRAD",
        "PEDALI",
        "PEDALES",
        "PEDALER",
        "VOLANT"
    },
    [FT_TEXT_MENU_JOYPAD] = {
        "JOYPAD",
        "JOYPAD",
        "PULSANTIERA",
        "JOYPAD",
        "JOYPAD",
        "JOYPAD"
    },
    [FT_TEXT_MENU_AUTO_ACC] = {
        "AUTO ACC",
        "DAUERGAS",
        "ACC. AUTO",
        "AUTO ACC",
        "AUTO-ACC.",
        "ACC. AUTO"
    },
    [FT_TEXT_MENU_KEYBOARD_CONFIG] = {
        "KEYBOARD CONFIG",
        "TASTATURBELEGUNG",
        "CONFIG. TASTIERA",
        "CONFIG TECLADO",
        "TANGENTBORDSINST.",
        "CONFIG CLAVIER"
    },
    [FT_TEXT_MENU_JOYSTICK_CALIB] = {
        "JOYSTICK CALIB",
        "STICK-KALIBRIERUNG",
        "CALIB. JOYSTICK",
        "CALIB JOYSTICK",
        "KALIBRERA JOYSTICK",
        "CALIBRER JOYSTICK"
    },
    [FT_TEXT_MENU_PEDALS_CALIB] = {
        "PEDALS CALIB",
        "LENKRAD-KALIBRIERUNG",
        "CALIB. PEDALI",
        "CALIB PEDALES",
        "KALIBRERA PEDALER",
        "CALIBRER VOLANT"
    },
    [FT_TEXT_MENU_CHAMPIONSHIP] = {
        "CHAMPIONSHIP",
        "MEISTERSCHAFT",
        "CAMPIONATO",
        "CAMPEONATO",
        "MÄSTERSKAP",
        "CHAMPIONNAT"
    },
    [FT_TEXT_MENU_SINGLE_RACE] = {
        "SINGLE RACE",
        "EINZELRENNEN",
        "GARA SINGOLA",
        "CARRERA UNICA",
        "SEPARAT LOPP",
        "COURSE UNIQUE"
    },
    [FT_TEXT_MENU_TIME_TRIAL] = {
        "TIME TRIAL",
        "ZEITRENNEN",
        "PROVE CRONOMETRATE",
        "TIEMPO",
        "TIDSMATCH",
        "TEMPS LIMITE"
    },
    [FT_TEXT_MENU_PURSUE_MODE] = {
        "PURSUE MODE",
        "VERFOLGERMODUS",
        "MODALITA INSEGUIMENTO",
        "PERSECUCION",
        "FÖRFÖLJELSE",
        "MODE POURSUITE"
    },
    [FT_TEXT_MENU_SPLITSCREEN] = {
        "SPLITSCREEN",
        "SPLIT-SCREEN",
        "VIDEATA DIVISA",
        "PARTIR PANTALLA",
        "DELAD SKÄRM",
        "ECRAN DIVISE"
    },
    [FT_TEXT_MENU_NETWORK_GAME] = {
        "NETWORK GAME",
        "NETZWERKSPIEL",
        "PARTITA IN RETE",
        "JUEGO EN RED",
        "NÄTVERKSSPEL",
        "JEU EN RESEAU"
    },
    [FT_TEXT_MENU_MOOSEJAW_FALLS] = {
        "MOOSEJAW FALLS",
        "MOOSEJAW F.",
        "MOOSEJAW FALLS",
        "MOOSEJAW F.",
        "MOOSEJAW FALLS",
        "MOOSEJAW F."
    },
    [FT_TEXT_MENU_TIME] = {
        "TIME",
        "ZEIT",
        "TEMPO",
        "TIEMPO",
        "TID",
        "TEMPS"
    },
    [FT_TEXT_MENU_TOTAL] = {
        "TOTAL",
        "GESAMT",
        "TOTALE",
        "TOTAL",
        "TOTAL",
        "TOTAL"
    },
    [FT_TEXT_MENU_LAP] = {
        "LAP",
        "RUNDE",
        "GIRO",
        "VUELTA",
        "VARV",
        "TOUR"
    },
    [FT_TEXT_MENU_GAME_OPTIONS] = {
        "GAME OPTIONS",
        "SPIEL-OPTIONEN",
        "OPZIONI DI GIOCO",
        "OPCIONES DE JUEGO",
        "SPELINST.",
        "OPTIONS DE JEU"
    },
    [FT_TEXT_MENU_GFX_OPTIONS] = {
        "GFX OPTIONS",
        "GRAFIK-OPTIONEN",
        "OPZIONI GFX",
        "OPCIONES GFX",
        "GRAFIKINST.",
        "OPTIONS D'AFFICHAGE"
    },
    [FT_TEXT_MENU_SOUND_OPTIONS] = {
        "SOUND OPTIONS",
        "SOUND-OPTIONEN",
        "OPZIONI SONORE",
        "OPCIONES DE SONIDO",
        "LJUDINST.",
        "OPTIONS SONORES"
    },
    [FT_TEXT_MENU_PLAYER_1_OPTIONS] = {
        "PLAYER 1 OPTIONS",
        "SPIELER 1 OPTIONEN",
        "OPZIONI GIOCATORE 1",
        "OPCIONES JUGADOR 1",
        "SPELARE 1 INST.",
        "OPTIONS JOUEUR 1"
    },
    [FT_TEXT_MENU_PLAYER_2_OPTIONS] = {
        "PLAYER 2 OPTIONS",
        "SPIELER 2 OPTIONEN",
        "OPZIONI GIOCATORE 2",
        "OPCIONES JUGADOR 2",
        "SPELARE 2 INST.",
        "OPTIONS JOUEUR 2"
    },
    [FT_TEXT_MENU_RESTORE_SETTINGS] = {
        "RESTORE SETTINGS",
        "EINSTELLUNGEN LÖSCHEN",
        "RIPRISTINA IMPOSTAZIONI",
        "RECUPERAR VALORES",
        "ÅTERSTÄLL INST.",
        "RESTAURER PARAMETRES"
    },
    [FT_TEXT_MENU_RESET_GHOST_CAR] = {
        "RESET GHOST CAR",
        "GEISTERWAGEN-RESET",
        "RES. VETTURA FANTASMA",
        "RESET COCHE FANTASMA",
        "ÅTERSTÄLL SPÖKBIL",
        "REINIT. VOITURE FANTOME"
    },
    [FT_TEXT_MENU_SINGLE_PLAYER] = {
        "SINGLE PLAYER",
        "EINZELSPIELER",
        "GIOCATORE SINGOLO",
        "UN JUGADOR",
        "EN SPELARE",
        "JEU EN SOLO"
    },
    [FT_TEXT_MENU_MULTI_PLAYER] = {
        "MULTI PLAYER",
        "MEHRSPIELER",
        "MULTIGIOCATORE",
        "MULTIJUGADOR",
        "FLERA SPELARE",
        "MULTI JOUEURS"
    },
    [FT_TEXT_MENU_OPTIONS] = {
        "OPTIONS",
        "OPTIONEN",
        "OPZIONI",
        "OPCIONES",
        "INSTÄLLNINGAR",
        "OPTIONS"
    },
    [FT_TEXT_MENU_BEST_TIMES] = {
        "BEST TIMES",
        "REKORDE",
        "TEMPI MIGLIORI",
        "MEJORES TIEMPOS",
        "BÄSTA TIDER",
        "MEILLEURS TEMPS"
    },
    [FT_TEXT_MENU_LANGUAGE] = {
        "LANGUAGE",
        "SPRACHE",
        "LINGUA",
        "IDIOMA",
        "SPRÅK",
        "LANGUE"
    },
    [FT_TEXT_MENU_LANGUAGE_AUTO] = {
        "AUTO",
        "AUTO",
        "AUTO",
        "AUTO",
        "AUTO",
        "AUTO"
    },
    [FT_TEXT_MENU_LANGUAGE_ENGLISH] = {
        "ENGLISH",
        "ENGLISH",
        "ENGLISH",
        "ENGLISH",
        "ENGLISH",
        "ENGLISH"
    },
    [FT_TEXT_MENU_LANGUAGE_GERMAN] = {
        "DEUTSCH",
        "DEUTSCH",
        "DEUTSCH",
        "DEUTSCH",
        "DEUTSCH",
        "DEUTSCH"
    },
    [FT_TEXT_MENU_LANGUAGE_ITALIAN] = {
        "ITALIANO",
        "ITALIANO",
        "ITALIANO",
        "ITALIANO",
        "ITALIANO",
        "ITALIANO"
    },
    [FT_TEXT_MENU_LANGUAGE_SPANISH] = {
        "ESPAÑOL",
        "ESPAÑOL",
        "ESPAÑOL",
        "ESPAÑOL",
        "ESPAÑOL",
        "ESPAÑOL"
    },
    [FT_TEXT_MENU_LANGUAGE_SWEDISH] = {
        "SVENSKA",
        "SVENSKA",
        "SVENSKA",
        "SVENSKA",
        "SVENSKA",
        "SVENSKA"
    },
    [FT_TEXT_MENU_LANGUAGE_FRENCH] = {
        "FRANCAIS",
        "FRANCAIS",
        "FRANCAIS",
        "FRANCAIS",
        "FRANCAIS",
        "FRANCAIS"
    },
    [FT_TEXT_MENU_ENGINE] = {
        "RENDERER",
        "DARSTELLUNG",
        "RENDERING",
        "MOTOR",
        "RENDERARE",
        "MOTEUR"
    },
    [FT_TEXT_MENU_ENGINE_SOFTWARE] = {
        "SOFTWARE",
        "SOFTWARE",
        "SOFTWARE",
        "SOFTWARE",
        "MJUKVARA",
        "LOGICIEL"
    },
    [FT_TEXT_MENU_ENGINE_DIRECT3D] = {
        "DIRECT3D",
        "DIRECT3D",
        "DIRECT3D",
        "DIRECT3D",
        "DIRECT3D",
        "DIRECT3D"
    },
    [FT_TEXT_MENU_ENGINE_VULKAN] = {
        "VULKAN",
        "VULKAN",
        "VULKAN",
        "VULKAN",
        "VULKAN",
        "VULKAN"
    },
    [FT_TEXT_MENU_ENGINE_METAL] = {
        "METAL",
        "METAL",
        "METAL",
        "METAL",
        "METAL",
        "METAL"
    },
    [FT_TEXT_MENU_FORMAT] = {
        "ASPECT",
        "FORMAT",
        "FORMATO",
        "FORMATO",
        "FORMAT",
        "FORMAT"
    },
    [FT_TEXT_MENU_FORMAT_WIDE] = {
        "WIDE",
        "BREIT",
        "LARGO",
        "ANCHO",
        "BRED",
        "LARGE"
    },
    [FT_TEXT_WARNING_LAST] = {
        "WARNING, YOU'RE LAST!",
        "SIE SIND LETZTER!",
        "ATTENZIONE, SEI ULTIMO",
        "AVISO, ERES EL ULTIMO",
        "VARNING, DU LIGGER SIST!",
        "ATTENTION, VOUS ETES DERNIER!"
    },
    [FT_TEXT_LAP_RECORD] = {
        "LAP RECORD",
        "RUNDENREKORD",
        "RECORD SUL GIRO",
        "RECORD DE VUELTA",
        "VARV REKORD",
        "RECORD DU TOUR"
    },
    [FT_TEXT_PLAYERS_TITLE] = {
        "PLAYERS",
        "SPIELER",
        "GIOCATORI",
        "JUGADORES",
        "SPELARE",
        "JOUEURS"
    },
    [FT_TEXT_PLAYERS_FREE] = {
        "PRESS Y",
        "Y DRUECKEN",
        "PREMI Y",
        "PULSA Y",
        "TRYCK Y",
        "APPUYEZ SUR Y"
    },
    [FT_TEXT_PLAYERS_KEYBOARD_LEFT] = {
        "LEFT KEYBOARD",
        "TASTATUR LINKS",
        "TASTIERA SINISTRA",
        "TECLADO IZQUIERDO",
        "VANSTER TANGENTBORD",
        "CLAVIER GAUCHE"
    },
    [FT_TEXT_PLAYERS_KEYBOARD_RIGHT] = {
        "RIGHT KEYBOARD",
        "TASTATUR RECHTS",
        "TASTIERA DESTRA",
        "TECLADO DERECHO",
        "HOGER TANGENTBORD",
        "CLAVIER DROIT"
    },
    [FT_TEXT_PLAYERS_UNPLUGGED] = {
        "UNPLUGGED",
        "GETRENNT",
        "SCOLLEGATO",
        "DESCONECTADO",
        "URKOPPLAD",
        "DEBRANCHE"
    },
    [FT_TEXT_PLAYERS_CHOOSE_CAR] = {
        "CHOOSE YOUR CAR",
        "WAEHLE DEIN AUTO",
        "SCEGLI LA TUA AUTO",
        "ELIGE TU COCHE",
        "VALJ DIN BIL",
        "CHOISISSEZ VOTRE VOITURE"
    },
    [FT_TEXT_PLAYERS_READY] = {
        "READY",
        "BEREIT",
        "PRONTO",
        "LISTO",
        "REDO",
        "PRET"
    },
    [FT_TEXT_PLAYERS_SETTINGS] = {
        "PLAYER SETTINGS",
        "SPIELER-EINSTELLUNGEN",
        "IMPOSTAZIONI GIOCATORE",
        "AJUSTES DEL JUGADOR",
        "SPELARINSTALLNINGAR",
        "REGLAGES DU JOUEUR"
    },
    [FT_TEXT_PLAYERS_DEVICE] = {
        "DEVICE",
        "GERAET",
        "DISPOSITIVO",
        "DISPOSITIVO",
        "ENHET",
        "APPAREIL"
    },
    [FT_TEXT_PLAYERS_ACTION_LEFT] = {
        "STEER LEFT",
        "LINKS",
        "SINISTRA",
        "IZQUIERDA",
        "VANSTER",
        "GAUCHE"
    },
    [FT_TEXT_PLAYERS_ACTION_RIGHT] = {
        "STEER RIGHT",
        "RECHTS",
        "DESTRA",
        "DERECHA",
        "HOGER",
        "DROITE"
    },
    [FT_TEXT_PLAYERS_ACTION_ACCELERATE] = {
        "ACCELERATE",
        "GAS",
        "ACCELERA",
        "ACELERAR",
        "GAS",
        "ACCELERER"
    },
    [FT_TEXT_PLAYERS_ACTION_BRAKE] = {
        "BRAKE",
        "BREMSE",
        "FRENO",
        "FRENAR",
        "BROMS",
        "FREINER"
    },
    [FT_TEXT_PLAYERS_ACTION_GEAR_UP] = {
        "GEAR UP",
        "GANG HOCH",
        "MARCIA SU",
        "SUBIR MARCHA",
        "VAXEL UPP",
        "RAPPORT +"
    },
    [FT_TEXT_PLAYERS_ACTION_GEAR_DOWN] = {
        "GEAR DOWN",
        "GANG RUNTER",
        "MARCIA GIU",
        "BAJAR MARCHA",
        "VAXEL NER",
        "RAPPORT -"
    },
    [FT_TEXT_PLAYERS_ACTION_TURBO] = {
        "TURBO",
        "TURBO",
        "TURBO",
        "TURBO",
        "TURBO",
        "TURBO"
    },
    [FT_TEXT_PLAYERS_ACTION_REAR_VIEW] = {
        "LOOK BACK",
        "RUECKBLICK",
        "GUARDA DIETRO",
        "MIRAR ATRAS",
        "BAKATSIKT",
        "REGARD ARRIERE"
    },
    [FT_TEXT_PLAYERS_ACTION_PAUSE] = {
        "PAUSE",
        "PAUSE",
        "PAUSA",
        "PAUSA",
        "PAUS",
        "PAUSE"
    },
    [FT_TEXT_PLAYERS_ACTION_HEADLIGHTS] = {
        "HEADLIGHTS",
        "SCHEINWERFER",
        "FARI",
        "FAROS",
        "STRALKASTARE",
        "PHARES"
    },
    [FT_TEXT_PLAYERS_DEFAULTS] = {
        "DEFAULT CONTROLS",
        "STANDARDTASTEN",
        "COMANDI PREDEFINITI",
        "CONTROLES POR DEFECTO",
        "STANDARDKONTROLLER",
        "COMMANDES PAR DEFAUT"
    },
    [FT_TEXT_PLAYERS_GEARBOX] = {
        "GEARBOX",
        "GETRIEBE",
        "CAMBIO",
        "CAMBIO",
        "VAXELLADA",
        "BOITE"
    },
    [FT_TEXT_PLAYERS_MANUAL] = {
        "MANUAL",
        "MANUELL",
        "MANUALE",
        "MANUAL",
        "MANUELL",
        "MANUELLE"
    },
    [FT_TEXT_PLAYERS_AUTOMATIC] = {
        "AUTOMATIC",
        "AUTOMATIK",
        "AUTOMATICO",
        "AUTOMATICO",
        "AUTOMATISK",
        "AUTOMATIQUE"
    },
    [FT_TEXT_PLAYERS_AUTO_ACCELERATE] = {
        "AUTO ACCELERATE",
        "AUTO-GAS",
        "ACCELERAZIONE AUTO",
        "ACELERACION AUTO",
        "AUTOGAS",
        "ACCELERATION AUTO"
    },
    [FT_TEXT_PLAYERS_PRESS_CONTROL] = {
        "PRESS A KEY OR BUTTON",
        "TASTE ODER KNOPF DRUECKEN",
        "PREMI UN TASTO",
        "PULSA UNA TECLA O BOTON",
        "TRYCK PA EN TANGENT",
        "APPUYEZ SUR UNE TOUCHE"
    },
    [FT_TEXT_PLAYERS_TAKEN] = {
        "ALREADY USED BY",
        "SCHON BELEGT VON",
        "GIA USATO DA",
        "YA USADO POR",
        "REDAN ANVAND AV",
        "DEJA PRISE PAR"
    },
    [FT_TEXT_3DFX_TITLE] = {
        "3DFX EDITION",
        "3DFX-VERSION",
        "VERSIONE 3DFX",
        "VERSION 3DFX",
        "3DFX-VERSION",
        "VERSION 3DFX"
    },
    [FT_TEXT_MENU_OPTIONS_ATMOSPHERE] = {
        "ATMOSPHERE",
        "ATMOSPHAERE",
        "ATMOSFERA",
        "ATMOSFERA",
        "ATMOSFAR",
        "ATMOSPHERE"
    },
    [FT_TEXT_ATMOSPHERE_TITLE] = {
        "WEATHER AND SKY",
        "WETTER UND HIMMEL",
        "METEO E CIELO",
        "TIEMPO Y CIELO",
        "VADER OCH HIMMEL",
        "METEO ET CIEL"
    },
    [FT_TEXT_3DFX_PRESET] = {
        "PRESET",
        "VORGABE",
        "PREIMPOSTAZIONE",
        "PREAJUSTE",
        "FORVAL",
        "PREREGLAGE"
    },
    [FT_TEXT_3DFX_EFFECTS] = {
        "EFFECTS",
        "EFFEKTE",
        "EFFETTI",
        "EFECTOS",
        "EFFEKTER",
        "EFFETS"
    },
    [FT_TEXT_3DFX_SCENERY] = {
        "SCENERY",
        "KULISSE",
        "SCENARIO",
        "DECORADO",
        "LANDSKAP",
        "DECOR"
    },
    [FT_TEXT_3DFX_RAIN] = {
        "RAIN",
        "REGEN",
        "PIOGGIA",
        "LLUVIA",
        "REGN",
        "PLUIE"
    },
    [FT_TEXT_3DFX_SHADOWS] = {
        "SHADOWS",
        "SCHATTEN",
        "OMBRE",
        "SOMBRAS",
        "SKUGGOR",
        "OMBRES"
    },
    [FT_TEXT_3DFX_COLORS] = {
        "COLOURS",
        "FARBEN",
        "COLORI",
        "COLORES",
        "FARGER",
        "COULEURS"
    },
    [FT_TEXT_3DFX_ORIGINAL] = {
        "ORIGINAL",
        "ORIGINAL",
        "ORIGINALE",
        "ORIGINAL",
        "ORIGINAL",
        "ORIGINAL"
    },
    [FT_TEXT_3DFX_3DFX] = {
        "3DFX",
        "3DFX",
        "3DFX",
        "3DFX",
        "3DFX",
        "3DFX"
    },
    [FT_TEXT_3DFX_CUSTOM] = {
        "CUSTOM",
        "EIGENE",
        "PERSONALIZZATO",
        "PERSONALIZADO",
        "EGET",
        "PERSONNALISE"
    },
    [FT_TEXT_3DFX_24_BIT] = {
        "24 BIT",
        "24 BIT",
        "24 BIT",
        "24 BITS",
        "24 BITAR",
        "24 BITS"
    },
    [FT_TEXT_3DFX_16_BIT] = {
        "16 BIT",
        "16 BIT",
        "16 BIT",
        "16 BITS",
        "16 BITAR",
        "16 BITS"
    },
    [FT_TEXT_MENU_OPTIONS_3DFX] = {
        "3DFX",
        "3DFX",
        "3DFX",
        "3DFX",
        "3DFX",
        "3DFX"
    },
    [FT_TEXT_LOBBY_NAME] = {
        "NAME",
        "NAME",
        "NOME",
        "NOMBRE",
        "NAMN",
        "NOM"
    },
    [FT_TEXT_LOBBY_CREATE] = {
        "CREATE A GAME",
        "SPIEL ERSTELLEN",
        "CREA UNA PARTITA",
        "CREAR UNA PARTIDA",
        "SKAPA ETT SPEL",
        "CREER UNE PARTIE"
    },
    [FT_TEXT_LOBBY_ADDRESS] = {
        "ADDRESS",
        "ADRESSE",
        "INDIRIZZO",
        "DIRECCION",
        "ADRESS",
        "ADRESSE"
    },
    [FT_TEXT_LOBBY_JOIN] = {
        "JOIN THIS ADDRESS",
        "DIESER ADRESSE BEITRETEN",
        "UNISCITI A QUESTO INDIRIZZO",
        "UNIRSE A ESTA DIRECCION",
        "ANSLUT TILL ADRESSEN",
        "REJOINDRE CETTE ADRESSE"
    },
    [FT_TEXT_LOBBY_FOUND] = {
        "LOCAL NETWORK GAMES",
        "SPIELE IM LOKALEN NETZ",
        "PARTITE IN RETE LOCALE",
        "PARTIDAS EN RED LOCAL",
        "SPEL I LOKALA NATET",
        "PARTIES DU RESEAU LOCAL"
    },
    [FT_TEXT_LOBBY_SEARCHING] = {
        "SEARCHING...",
        "SUCHE...",
        "RICERCA...",
        "BUSCANDO...",
        "SOKER...",
        "RECHERCHE..."
    },
    [FT_TEXT_LOBBY_CONNECTING] = {
        "CONNECTING...",
        "VERBINDUNG...",
        "CONNESSIONE...",
        "CONECTANDO...",
        "ANSLUTER...",
        "CONNEXION..."
    },
    /* Les polices du jeu n'ont pas de signe % : les pertes sont comptées sur 100. */
    [FT_TEXT_NETWORK_LINK] = {
        "PING %d MS - LOSS %d/100",
        "PING %d MS - VERLUST %d/100",
        "PING %d MS - PERDITA %d/100",
        "PING %d MS - PERDIDA %d/100",
        "PING %d MS - FORLUST %d/100",
        "PING %d MS - PERTES %d/100"
    },
    [FT_TEXT_NET_NOT_FOUND] = {
        "GAME NOT FOUND",
        "KEIN SPIEL GEFUNDEN",
        "PARTITA NON TROVATA",
        "PARTIDA NO HALLADA",
        "SPELET HITTADES EJ",
        "PARTIE INTROUVABLE"
    },
    [FT_TEXT_NET_CLOSED] = {
        "GAME STARTED OR FULL",
        "SPIEL LAEUFT/VOLL",
        "PARTITA GIA IN CORSO",
        "PARTIDA EN CURSO",
        "SPELET HAR BORJAT",
        "PARTIE COMMENCEE"
    },
    [FT_TEXT_NET_VERSION] = {
        "OTHER VERSION",
        "ANDERE VERSION",
        "ALTRA VERSIONE",
        "OTRA VERSION",
        "ANNAN VERSION",
        "AUTRE VERSION"
    },
    [FT_TEXT_NET_PORT_BUSY] = {
        "PORT IN USE",
        "PORT BELEGT",
        "PORTA IN USO",
        "PUERTO EN USO",
        "PORTEN UPPTAGEN",
        "PORT DEJA PRIS"
    },
    [FT_TEXT_NET_HOST_LEFT] = {
        "HOST HAS LEFT",
        "HOST IST WEG",
        "L'HOST E USCITO",
        "EL ANFITRION SE FUE",
        "VARDEN HAR GATT",
        "L'HOTE EST PARTI"
    },
    [FT_TEXT_TRACK_RECORD] = {
        "TRACK RECORD",
        "STRECKENREKORD",
        "RECORD DELLA PISTA",
        "RECORD DE PISTA",
        "BAN REKORD",
        "RECORD DU CIRCUIT"
    },
    [FT_TEXT_MENU_FORMAT_4_3] = {
        "4:3",
        "4:3",
        "4:3",
        "4:3",
        "4:3",
        "4:3"
    },
    [FT_TEXT_MENU_UPDATES] = {
        "UPDATES",
        "UPDATES",
        "AGGIORNAMENTI",
        "ACTUALIZACIONES",
        "UPPDATERINGAR",
        "MISES A JOUR"
    },
    [FT_TEXT_UPDATE_AVAILABLE] = {
        "NEW VERSION",
        "NEUE VERSION",
        "NUOVA VERSIONE",
        "NUEVA VERSION",
        "NY VERSION",
        "NOUVELLE VERSION"
    },
    [FT_TEXT_UPDATE_INSTALL] = {
        "INSTALL AND RESTART",
        "INSTALLIEREN UND NEU STARTEN",
        "INSTALLA E RIAVVIA",
        "INSTALAR Y REINICIAR",
        "INSTALLERA OCH STARTA OM",
        "INSTALLER ET RELANCER"
    },
    [FT_TEXT_UPDATE_LATER] = {
        "LATER",
        "SPATER",
        "PIU TARDI",
        "MAS TARDE",
        "SENARE",
        "PLUS TARD"
    },
    [FT_TEXT_UPDATE_DOWNLOADING] = {
        "DOWNLOADING...",
        "WIRD GELADEN...",
        "DOWNLOAD IN CORSO...",
        "DESCARGANDO...",
        "LADDAR NER...",
        "TELECHARGEMENT..."
    },
    [FT_TEXT_UPDATE_FAILED] = {
        "DOWNLOAD FAILED",
        "DOWNLOAD FEHLGESCHLAGEN",
        "DOWNLOAD NON RIUSCITO",
        "ERROR DE DESCARGA",
        "NEDLADDNINGEN MISSLYCKADES",
        "ECHEC DU TELECHARGEMENT"
    },
    [FT_TEXT_PREPARING_3D] = {
        "PREPARING 3D",
        "3D WIRD VORBEREITET",
        "PREPARAZIONE 3D",
        "PREPARANDO 3D",
        "FORBEREDER 3D",
        "PREPARATION 3D"
    },
    [FT_TEXT_MENU_CONTROLLER] = {
        "CONTROLLER",
        "GAMEPAD",
        "CONTROLLER",
        "MANDO",
        "HANDKONTROLL",
        "MANETTE"
    },
    [FT_TEXT_MENU_DEMO] = {
        "LIVE DEMO",
        "LIVE DEMO",
        "DEMO LIVE",
        "DEMO EN VIVO",
        "LIVE DEMO",
        "DEMO EN FOND"
    },
    [FT_TEXT_MENU_FILTERING] = {
        "FILTERING",
        "FILTERUNG",
        "FILTRO",
        "FILTRADO",
        "FILTRERING",
        "FILTRAGE"
    },
    [FT_TEXT_MENU_FILTERING_SHARP] = {
        "SHARP",
        "SCHARF",
        "NITIDO",
        "NITIDO",
        "SKARP",
        "NET"
    },
    [FT_TEXT_MENU_FILTERING_SMOOTH] = {
        "SMOOTH",
        "WEICH",
        "MORBIDO",
        "SUAVE",
        "MJUK",
        "LISSE"
    },
    [FT_TEXT_MENU_MIPMAPS] = {
        "MIPMAPS",
        "MIPMAPS",
        "MIPMAPS",
        "MIPMAPS",
        "MIPMAPS",
        "MIPMAPS"
    },
    [FT_TEXT_MENU_ANISOTROPY] = {
        "ANISOTROPIC",
        "ANISOTROP",
        "ANISOTROPO",
        "ANISOTROPICO",
        "ANISOTROP",
        "ANISOTROPE"
    },
    [FT_TEXT_MENU_TIMES_2] = {
        "2X",
        "2X",
        "2X",
        "2X",
        "2X",
        "2X"
    },
    [FT_TEXT_MENU_TIMES_4] = {
        "4X",
        "4X",
        "4X",
        "4X",
        "4X",
        "4X"
    },
    [FT_TEXT_MENU_TIMES_8] = {
        "8X",
        "8X",
        "8X",
        "8X",
        "8X",
        "8X"
    },
    [FT_TEXT_MENU_SHARPNESS] = {
        "SHARPENING",
        "SCHAERFE",
        "NITIDEZZA",
        "NITIDEZ",
        "SKARPA",
        "NETTETE"
    },
    [FT_TEXT_MENU_SHARPNESS_LOW] = {
        "LOW",
        "NIEDRIG",
        "BASSA",
        "BAJA",
        "LAG",
        "FAIBLE"
    },
    [FT_TEXT_MENU_SHARPNESS_MEDIUM] = {
        "MEDIUM",
        "MITTEL",
        "MEDIA",
        "MEDIA",
        "MEDEL",
        "MOYENNE"
    },
    [FT_TEXT_MENU_ANTIALIASING] = {
        "ANTI-ALIASING",
        "KANTENGLAETTUNG",
        "ANTIALIASING",
        "SUAVIZADO",
        "KANTUTJAMNING",
        "ANTICRENELAGE"
    },
    [FT_TEXT_MENU_FXAA] = {
        "FXAA",
        "FXAA",
        "FXAA",
        "FXAA",
        "FXAA",
        "FXAA"
    },
    [FT_TEXT_MENU_MSAA_4] = {
        "MSAA 4X",
        "MSAA 4X",
        "MSAA 4X",
        "MSAA 4X",
        "MSAA 4X",
        "MSAA 4X"
    },
    [FT_TEXT_MENU_TEXTURES] = {
        "TEXTURES",
        "TEXTUREN",
        "TEXTURE",
        "TEXTURAS",
        "TEXTURER",
        "TEXTURES"
    },
    [FT_TEXT_MENU_TEXTURES_ORIGINAL] = {
        "ORIGINAL",
        "ORIGINAL",
        "ORIGINALI",
        "ORIGINALES",
        "ORIGINAL",
        "ORIGINE"
    },
    [FT_TEXT_MENU_WEATHER] = {
        "WEATHER",
        "WETTER",
        "METEO",
        "CLIMA",
        "VADER",
        "METEO"
    },
    [FT_TEXT_MENU_WEATHER_ORIGINAL] = {
        "ORIGINAL",
        "ORIGINAL",
        "ORIGINALE",
        "ORIGINAL",
        "ORIGINAL",
        "ORIGINE"
    },
    [FT_TEXT_MENU_WEATHER_RAIN] = {
        "RAIN",
        "REGEN",
        "PIOGGIA",
        "LLUVIA",
        "REGN",
        "PLUIE"
    },
    [FT_TEXT_MENU_WEATHER_STORM] = {
        "STORM",
        "GEWITTER",
        "TEMPORALE",
        "TORMENTA",
        "OVADER",
        "ORAGE"
    },
    [FT_TEXT_MENU_WEATHER_SNOW] = {
        "SNOW",
        "SCHNEE",
        "NEVE",
        "NIEVE",
        "SNO",
        "NEIGE"
    },
    [FT_TEXT_MENU_WEATHER_ON_CAMERA] = {
        "WEATHER ON CAMERA",
        "WETTER AUF KAMERA",
        "METEO SU CAMERA",
        "CLIMA EN CAMARA",
        "VADER PA KAMERAN",
        "METEO SUR CAMERA"
    },
    [FT_TEXT_MENU_LIGHTING] = {
        "LIGHTING",
        "BELEUCHTUNG",
        "LUCI",
        "ILUMINACION",
        "LJUS",
        "ECLAIRAGE"
    },
    [FT_TEXT_MENU_LIGHTING_DYNAMIC] = {
        "DYNAMIC",
        "DYNAMISCH",
        "DINAMICA",
        "DINAMICA",
        "DYNAMISKT",
        "DYNAMIQUE"
    },
    [FT_TEXT_MENU_SHADOWS] = {
        "SHADOWS",
        "SCHATTEN",
        "OMBRE",
        "SOMBRAS",
        "SKUGGOR",
        "OMBRES"
    },
    [FT_TEXT_MENU_SHADOWS_SIMPLE] = {
        "SIMPLE",
        "EINFACH",
        "SEMPLICI",
        "SIMPLES",
        "ENKLA",
        "SIMPLES"
    },
    [FT_TEXT_MENU_SHADOWS_DETAILED] = {
        "DETAILED",
        "DETAILLIERT",
        "DETTAGLIATE",
        "DETALLADAS",
        "DETALJERADE",
        "DETAILLEES"
    },
    [FT_TEXT_MENU_REFLECTIONS] = {
        "REFLECTIONS",
        "SPIEGELUNGEN",
        "RIFLESSI",
        "REFLEJOS",
        "REFLEXER",
        "REFLETS"
    },
    [FT_TEXT_MENU_FPS_COUNTER] = {
        "FPS COUNTER",
        "FPS-ANZEIGE",
        "CONTATORE FPS",
        "CONTADOR FPS",
        "FPS-RAKNARE",
        "COMPTEUR FPS"
    },
    [FT_TEXT_MENU_SMOOTH_INTERFACE] = {
        "SMOOTH INTERFACE",
        "WEICHE OBERFLAECHE",
        "INTERFACCIA LISCIA",
        "INTERFAZ SUAVE",
        "MJUKT GRANSSNITT",
        "LISSAGE INTERFACE"
    },
    [FT_TEXT_MENU_REFLECTIONS_FULL] = {
        "FULL",
        "VOLL",
        "COMPLETI",
        "COMPLETOS",
        "FULLA",
        "COMPLETS"
    },
    [FT_TEXT_MENU_SKY] = {
        "SKY",
        "HIMMEL",
        "CIELO",
        "CIELO",
        "HIMMEL",
        "CIEL"
    },
    [FT_TEXT_MENU_RIPPLES] = {
        "RAIN RIPPLES",
        "REGENRINGE",
        "CERCHI DI PIOGGIA",
        "ONDAS DE LLUVIA",
        "REGNRINGAR",
        "IMPACTS DE PLUIE"
    },
    [FT_TEXT_MENU_RELIEF] = {
        "SURFACE RELIEF",
        "RELIEF",
        "RILIEVO",
        "RELIEVE",
        "RELIEF",
        "RELIEF"
    },
    [FT_TEXT_MENU_ROUND_WHEELS] = {
        "ROUND WHEELS",
        "RUNDE RÄDER",
        "RUOTE TONDE",
        "RUEDAS REDONDAS",
        "RUNDA HJUL",
        "ROUES RONDES"
    },
    [FT_TEXT_MENU_FRAME_RATE] = {
        "FRAME RATE",
        "BILDRATE",
        "FOTOGRAMMI/SEC",
        "IMAGENES/SEG",
        "BILDER/SEK",
        "IMAGES/SECONDE"
    },
    [FT_TEXT_MENU_FPS_36] = { "36", "36", "36", "36", "36", "36" },
    [FT_TEXT_MENU_FPS_60] = { "60", "60", "60", "60", "60", "60" },
    [FT_TEXT_MENU_FPS_120] = { "120", "120", "120", "120", "120", "120" },
    [FT_TEXT_MENU_FPS_144] = { "144", "144", "144", "144", "144", "144" },
    [FT_TEXT_MENU_FPS_MAX] = { "MAX", "MAX", "MAX", "MAX", "MAX", "MAX" },
    [FT_TEXT_MENU_MENU_SIZE] = {
        "MENU SIZE",
        "MENÜGRÖSSE",
        "DIMENSIONE MENU",
        "TAMAÑO MENUS",
        "MENYSTORLEK",
        "TAILLE MENUS"
    },
    [FT_TEXT_MENU_SIZE_NORMAL] = {
        "NORMAL",
        "NORMAL",
        "NORMALE",
        "NORMAL",
        "NORMAL",
        "NORMALE"
    },
    [FT_TEXT_MENU_SIZE_LARGE] = {
        "LARGE",
        "GROSS",
        "GRANDE",
        "GRANDE",
        "STOR",
        "GRANDE"
    },
    [FT_TEXT_MENU_SIZE_LARGER] = {
        "LARGER",
        "GRÖSSER",
        "MOLTO GRANDE",
        "MUY GRANDE",
        "STÖRRE",
        "TRES GRANDE"
    },
    [FT_TEXT_MENU_SUSPENSION] = {
        "SUSPENSION",
        "FEDERUNG",
        "SOSPENSIONI",
        "SUSPENSION",
        "FJÄDRING",
        "SUSPENSION"
    },
    [FT_TEXT_MENU_SMOOTH_SURFACES] = {
        "SMOOTH SURFACES",
        "GLATTE FLAECHEN",
        "SUPERFICI LISCE",
        "SUPERFICIES SUAVES",
        "MJUKA YTOR",
        "SURFACES LISSES"
    },
    [FT_TEXT_MENU_ROUNDED_SHAPES] = {
        "ROUNDED SHAPES",
        "RUNDE FORMEN",
        "FORME ARROTONDATE",
        "FORMAS REDONDEADAS",
        "RUNDADE FORMER",
        "FORMES ARRONDIES"
    },
    [FT_TEXT_MENU_CAMERA_SHAKE] = {
        "CAMERA SHAKE",
        "KAMERAWACKELN",
        "SCOSSE CAMERA",
        "TEMBLOR DE CAMARA",
        "KAMERASKAKNING",
        "SECOUSSES CAMERA"
    },
    [FT_TEXT_MENU_TIME_OF_DAY] = {
        "TIME OF DAY",
        "TAGESZEIT",
        "ORA",
        "HORA",
        "TID",
        "MOMENT"
    },
    [FT_TEXT_MENU_DAY] = {
        "DAY",
        "TAG",
        "GIORNO",
        "DIA",
        "DAG",
        "JOUR"
    },
    [FT_TEXT_MENU_DUSK] = {
        "DUSK",
        "DAEMMERUNG",
        "TRAMONTO",
        "OCASO",
        "SKYMNING",
        "CREPUSCULE"
    },
    [FT_TEXT_MENU_NIGHT] = {
        "NIGHT",
        "NACHT",
        "NOTTE",
        "NOCHE",
        "NATT",
        "NUIT"
    },
    [FT_TEXT_MENU_LIGHT_BALANCE] = {
        "LIGHT",
        "LICHT",
        "LUCE",
        "LUZ",
        "LJUS",
        "LUMIERE"
    },
    [FT_TEXT_MENU_LIGHT_SOFT] = {
        "SOFT",
        "WEICH",
        "MORBIDA",
        "SUAVE",
        "MJUKT",
        "DOUCE"
    },
    [FT_TEXT_MENU_LIGHT_REALISTIC] = {
        "REALISTIC",
        "REALISTISCH",
        "REALISTICA",
        "REALISTA",
        "REALISTISKT",
        "REALISTE"
    },
    [FT_TEXT_MENU_SUN_HEIGHT] = {
        "SUN HEIGHT",
        "SONNENHOEHE",
        "ALTEZZA SOLE",
        "ALTURA DEL SOL",
        "SOLHOJD",
        "HAUTEUR SOLEIL"
    },
    [FT_TEXT_MENU_SUN_DIRECTION] = {
        "SUN DIRECTION",
        "SONNENRICHTUNG",
        "DIREZIONE SOLE",
        "DIRECCION DEL SOL",
        "SOLRIKTNING",
        "DIRECTION SOLEIL"
    },
    [FT_TEXT_MENU_MOON_PHASE] = {
        "MOON PHASE",
        "MONDPHASE",
        "FASE LUNARE",
        "FASE LUNAR",
        "MÅNFAS",
        "PHASE LUNE"
    },
    [FT_TEXT_MENU_SOFT_SHADOWS] = {
        "SOFT SHADOWS",
        "WEICHE SCHATTEN",
        "OMBRE MORBIDE",
        "SOMBRAS SUAVES",
        "MJUKA SKUGGOR",
        "OMBRES DOUCES"
    },
    [FT_TEXT_MENU_FILM_LOOK] = {
        "FILM LOOK",
        "FILMLOOK",
        "LOOK CINEMA",
        "ASPECTO CINE",
        "FILMKANSLA",
        "RENDU FILM"
    },
    [FT_TEXT_MENU_BLOOM] = {
        "GLOW",
        "LEUCHTEN",
        "BAGLIORE",
        "RESPLANDOR",
        "GLOD",
        "HALO"
    },
    [FT_TEXT_MENU_GOD_RAYS] = {
        "LIGHT RAYS",
        "LICHTSTRAHLEN",
        "RAGGI DI LUCE",
        "RAYOS DE LUZ",
        "LJUSSTRALAR",
        "RAYONS LUMINEUX"
    },
    [FT_TEXT_MENU_AMBIENT_OCCLUSION] = {
        "AMBIENT SHADING",
        "UMGEBUNGSSCHATTEN",
        "OCCLUSIONE",
        "OCLUSION",
        "SKUGGHORN",
        "OCCLUSION"
    },
    [FT_TEXT_MENU_CLOUDS] = {
        "CLOUDS",
        "WOLKEN",
        "NUVOLE",
        "NUBES",
        "MOLN",
        "NUAGES"
    },
    [FT_TEXT_MENU_RAIN_AMOUNT] = {
        "RAIN AMOUNT",
        "REGENMENGE",
        "QUANTITA PIOGGIA",
        "CANTIDAD DE LLUVIA",
        "REGNMANGD",
        "FORCE DE LA PLUIE"
    },
    [FT_TEXT_MENU_WIND] = {
        "WIND",
        "WIND",
        "VENTO",
        "VIENTO",
        "VIND",
        "VENT"
    },
    [FT_TEXT_MENU_TIMES_16] = {
        "16X",
        "16X",
        "16X",
        "16X",
        "16X",
        "16X"
    },
};

/** Lettre accentuée (point de code) et son code dans les polices du jeu. */
typedef struct FontLetter {
    unsigned code_point;
    char font_code;
} FontLetter;

/** Lettres accentuées des polices du jeu. */
static const FontLetter s_font_letters[] = {
    { 0x00C4, 'b' }, /* Ä */
    { 0x00C5, 'a' }, /* Å */
    { 0x00D6, 'c' }, /* Ö */
    { 0x00DC, 'h' }, /* Ü */
    { 0x00D3, 'e' }, /* Ó */
    { 0x00D1, 'f' }, /* Ñ */
    { 0x00BF, 'i' }, /* ¿ */
    { 0x00A1, 'j' } /* ¡ */
};

/** Textes convertis pour les polices, faits au premier appel de ft_text. */
static char *s_font_texts[FT_TEXT_COUNT][FT_LANGUAGE_COUNT];
/** Mémoire des textes convertis (environ 15 600 octets en 2026-10). */
static char s_font_text_storage[24576];

/**
 * @brief Convertit un texte UTF-8 dans le codage des polices du jeu (lettres accentuées en
 *        minuscules, autres lettres Latin-1 telles quelles, le reste en « ? »).
 * @param utf8 Texte UTF-8.
 * @param font_text Reçoit le texte converti (zéro final compris).
 * @param capacity Taille de font_text.
 */
void ft_text_encode_for_font(const char *utf8, char *font_text, int capacity)
{
    const unsigned char *in = (const unsigned char *)utf8;
    int length = 0;

    while (*in != 0 && length + 1 < capacity) {
        unsigned code_point = *in++;
        size_t index;

        if (code_point >= 0x80) {
            /* Suite UTF-8 de deux octets (les lettres des polices sont toutes sous U+0800). */
            if ((code_point & 0xE0) == 0xC0 && (*in & 0xC0) == 0x80) {
                code_point = ((code_point & 0x1F) << 6) | (*in++ & 0x3F);
            } else {
                while ((*in & 0xC0) == 0x80) {
                    ++in;
                }
                code_point = '?';
            }
            for (index = 0; index < sizeof(s_font_letters) / sizeof(s_font_letters[0]); ++index) {
                if (s_font_letters[index].code_point == code_point) {
                    break;
                }
            }
            if (index < sizeof(s_font_letters) / sizeof(s_font_letters[0])) {
                font_text[length++] = s_font_letters[index].font_code;
            } else {
                /* Autre caractère Latin-1 (È, ´…) : son octet, comme dans les textes d'origine. */
                font_text[length++] = code_point < 0x100 ? (char)code_point : '?';
            }
            continue;
        }
        font_text[length++] = (char)code_point;
    }
    font_text[length] = '\0';
}

/** @brief Convertit tous les textes pour les polices du jeu. */
static void convert_texts(void)
{
    size_t used = 0;
    int id;
    int language;

    for (id = 0; id < FT_TEXT_COUNT; ++id) {
        for (language = 0; language < FT_LANGUAGE_COUNT; ++language) {
            char *text = s_font_text_storage + used;
            int capacity = (int)(sizeof(s_font_text_storage) - used);

            ft_text_encode_for_font(s_texts[id][language], text, capacity);
            s_font_texts[id][language] = text;
            used += strlen(text) + 1;
        }
    }
}

/**
 * @brief Texte dans une langue, dans le codage des polices du jeu.
 * @param id Texte.
 * @param language Langue (FtLanguage) ; hors limites : anglais.
 * @return Le texte, valable jusqu'à la fin du programme ; "" si id est hors limites.
 */
const char *ft_text(int id, int language)
{
    if (id < 0 || id >= FT_TEXT_COUNT) {
        return "";
    }
    if (language < 0 || language >= FT_LANGUAGE_COUNT) {
        language = FT_LANGUAGE_ENGLISH;
    }
    if (s_font_texts[0][0] == NULL) {
        convert_texts();
    }
    return s_font_texts[id][language];
}

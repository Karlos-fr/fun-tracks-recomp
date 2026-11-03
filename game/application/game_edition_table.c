/**
 * @file game_edition_table.c
 * @brief Éditions reconnues par la recomp (voir game_edition.h). Fichier généré par
 * tools/gen_edition_table.py depuis docs/editions/all-files.csv : ne pas modifier à la main.
 *
 * Origine : aucune ; ajout de la recomp (docs/EDITIONS_PLAN.md, brique 3).
 */
#include "game/application/game_edition.h"

/** Éditions connues : fichier témoin (première partie de la troisième introduction) et sa taille. */
const FtGameEditionInfo g_game_editions[] = {
    { "Fun Tracks", "baltazar\\data\\fun3_0.cdp", 697878, "fun_win.btz" },
    { "Bleifuss Fun", "baltazar\\data\\fun3_0.cdp", 171682, "fun_win.btz" },
    { "Ignition", "baltazar\\data\\ign3_0.cdp", 681732, "ign_win.btz" },
};

/** Nombre d'éditions connues. */
const int g_game_edition_count = (int)(sizeof(g_game_editions) / sizeof(g_game_editions[0]));

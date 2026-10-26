/**
 * @file reset_menu_input_and_selection_state.h
 * @brief Actions des entrées de menu (départ, réseau, réglages par défaut, fantômes) et
 * report des choix des menus dans les réglages.
 */
#ifndef FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H
#define FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H

#include "game/input/input_mode_switch.h"

/** Action « Départ » (code 6) : bloque les commandes du menu et lance le fondu de départ de la
 *  course (g_menu_start_race_fade_time). Le premier paramètre est ignoré. */
void ft_sys_set_input_counter_and_rate_b_on_code6(int32_t unused, unsigned char code);
/**
 * Code 6 (entrée « Jeu en réseau ») : ferme la session réseau, laisse le joueur en choisir une,
 * puis prépare la page du réseau ou revient au menu.
 *
 * Paramètres : unused est ignoré ; seul le code 6 lance la séquence.
 */
void ft_sys_reinitialize_runtime_subsystems_for_mode_change(
    int32_t unused,
    unsigned char code);
/** Action « Réglages par défaut » (code 6) : remet les réglages d'origine en gardant les voitures
 *  bonus débloquées et la langue. Le premier paramètre est ignoré. */
void ft_sys_reset_input_defaults_preserving_selected_fields_on_code6(
    int32_t unused,
    unsigned char code);
/** Action « Effacer les fantômes » (code 6) : supprime les sept fichiers .GST du dossier GHOSTS. Le premier
 *  paramètre est ignoré. */
void ft_sys_delete_bundled_ghost_files_on_code6(
    int32_t unused,
    unsigned char code);
/** Reporte les choix des pages de menu dans g_settings_menu (mode de jeu, voitures, noms,
 *  boîtes, commandes, circuit, nombre de participants), avant l'écriture de fun_win.btz. */
void ft_sys_reset_menu_input_and_selection_state(void);

#endif /* FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H */

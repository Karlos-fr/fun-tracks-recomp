/**
 * @file file_utility.h
 * @brief Lecture et écriture de fichiers du jeu.
 */
#ifndef FUNTRACKS_FILE_UTILITY_H
#define FUNTRACKS_FILE_UTILITY_H

#include "game/base_types.h"
#include "platform/ft_fs.h"
#include "game/settings/settings_file.h"

/**
 * @brief Lit des octets d'un fichier à partir d'une position.
 * @param file_name Chemin du jeu du fichier.
 * @param destination Reçoit les octets.
 * @param byte_count Nombre d'octets.
 * @param offset Position de départ dans le fichier.
 * @return 1, 2000 (ouverture) ou 2010 (lecture courte).
 */
int32_t ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    uint32_t byte_count,
    int32_t offset);
/**
 * @brief Charge un fichier entier dans un bloc de l'arène 0.
 * @param file_name Chemin du jeu du fichier.
 * @return Le bloc, ou 0 avec g_diag_last_diagnostic_line à 2030 (illisible), 2040 (vide), 2050 (mémoire),
 *         2000 ou 2010.
 */
uint8_t *ft_file_load_file_into_tracked_allocation(const char *file_name);
/**
 * @brief Écrit un fichier entier.
 * @param file_name Chemin du jeu du fichier.
 * @param source Octets écrits.
 * @param byte_count Nombre d'octets.
 * @return 1, 2000 (ouverture) ou 2020 (écriture courte).
 */
int32_t ft_file_write_exact_file_contents(
    const char *file_name,
    const void *source,
    uint32_t byte_count);
/**
 * @brief Taille d'un fichier désigné par son chemin. Bizarrerie d'origine : le fichier absent n'était pas
 *        testé (ftell sur un flux nul).
 * @param file_name Chemin du jeu du fichier.
 * @return La taille en octets, ou -1 si le fichier n'existe pas.
 */
int32_t ft_file_get_file_size_by_path(const char *file_name);
/**
 * @brief Supprime un fichier.
 * @param file_name Chemin du jeu du fichier.
 * @return 1, ou 2060 s'il n'a pas été supprimé (absent compris).
 */
int32_t ft_file_delete_file_and_map_result(const char *file_name);
/**
 * @brief Dit si un fichier s'ouvre en lecture.
 * @param file_name Chemin du jeu du fichier.
 * @return 1 s'il s'ouvre, 2031 sinon.
 */
int32_t ft_file_check_readable_file(const char *file_name);
/**
 * @brief Réglages lus d'un fichier (fun_win.btz) par ft_settings_decode. Recomp (étape 8.4) : le jeu lisait
 *        le fichier comme l'image de sa structure en mémoire.
 * @param file_name Chemin du jeu du fichier.
 * @param settings Reçoit les réglages.
 * @return 1, ou 0 si le fichier est illisible.
 */
int32_t ft_file_read_settings(const char *file_name, FtSettings *settings);
/**
 * @brief Réglages écrits dans la disposition du fichier (fun_win.btz).
 * @param file_name Chemin du jeu du fichier.
 * @param settings Réglages écrits.
 * @return Le résultat de ft_file_write_exact_file_contents.
 */
int32_t ft_file_write_settings(const char *file_name, const FtSettings *settings);


#endif /* FUNTRACKS_FILE_UTILITY_H */

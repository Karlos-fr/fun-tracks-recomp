/**
 * @file file_utility.h
 * @brief Lecture et écriture de fichiers du jeu.
 */
#ifndef FUNTRACKS_FILE_UTILITY_H
#define FUNTRACKS_FILE_UTILITY_H

#include "game/base_types.h"
#include "platform/ft_fs.h"
#include "game/settings/settings_file.h"

/** Lit byte_count octets à partir de offset. Renvoie 1, 2000 (ouverture) ou 2010 (lecture courte). */
int32_t ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    uint32_t byte_count,
    int32_t offset);
/**
 * Charge un fichier entier dans un bloc de l'arène 0. Renvoie le bloc, ou 0 avec
 * g_diag_last_diagnostic_line à 2030 (illisible), 2040 (vide), 2050 (mémoire), 2000 ou 2010.
 */
uint8_t *ft_file_load_file_into_tracked_allocation(const char *file_name);
/** Écrit un fichier entier. Renvoie 1, 2000 (ouverture) ou 2020 (écriture courte). */
int32_t ft_file_write_exact_file_contents(
    const char *file_name,
    const void *source,
    uint32_t byte_count);
/**
 * Taille d'un fichier désigné par son chemin.
 * Bizarrerie d'origine : le fichier absent n'était pas testé (ftell sur un flux nul) ; -1 ici.
 */
int32_t ft_file_get_file_size_by_path(const char *file_name);
/** Supprime un fichier. Renvoie 1, ou 2060 s'il n'a pas été supprimé (absent compris). */
int32_t ft_file_delete_file_and_map_result(const char *file_name);
/** Renvoie 1 si le fichier s'ouvre en lecture, 2031 sinon. */
int32_t ft_file_check_readable_file(const char *file_name);
/** Réglages lus d'un fichier (fun_win.btz) par ft_settings_decode : 1, ou 0 si illisible. */
int32_t ft_file_read_settings(const char *file_name, FtSettings *settings);
/** Réglages écrits dans la disposition du fichier ; même résultat que ft_file_write_exact_file_contents. */
int32_t ft_file_write_settings(const char *file_name, const FtSettings *settings);


#endif /* FUNTRACKS_FILE_UTILITY_H */

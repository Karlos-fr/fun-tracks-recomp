/**
 * @file file_utility.c
 * @brief Lecture et écriture des fichiers du jeu, avec les codes de résultat de 1997 (1 : réussite ;
 * 2000 à 2070 : échec, aussi notés dans g_diag_last_diagnostic_line par certaines routines).
 *
 * Origine : FUN_WIN.EXE 0x00457550-0x004578C2. En 1997, enveloppes de la CRT de fichiers (fopen,
 * fsetpos, fread, fwrite, ftell, fseek, remove, rename) ; elles passent maintenant par
 * platform/ft_fs.h (chemins « \ », casse indifférente).
 */
#include "platform/engine/file_utility.h"
#include "platform/engine/memory_resource_management.h"
#include <stdlib.h>
#include <string.h>
#include "platform/engine/application_diagnostics.h"


/* Origine : 0x00457550 ReadExactFileSliceAtOffset. */
/* Lit byte_count octets à partir de offset. Renvoie 1, 2000 (ouverture) ou 2010 (lecture courte). */
/** @brief Lit des octets d'un fichier à partir d'une position (voir file_utility.h). */
int32_t ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    uint32_t byte_count,
    int32_t offset)
{
    int32_t transferred;

    transferred = ft_fs_read_slice(file_name, offset, destination, byte_count);
    if (transferred < 0) {
        return 2000;
    }
    /* En 1997, le fichier restait ouvert après une lecture courte ; il est fermé ici. */
    if ((uint32_t)transferred != byte_count) {
        return 2010;
    }
    return 1;
}

/* Origine : 0x004575D0 LoadFileIntoTrackedAllocation. */
/*
 * Charge un fichier entier dans un bloc de l'arène 0. Renvoie le bloc, ou 0 avec
 * g_diag_last_diagnostic_line à 2030 (illisible), 2040 (vide), 2050 (mémoire), 2000 ou 2010.
 */
/** @brief Charge un fichier entier dans un bloc de l'arène 0 (voir file_utility.h). */
uint8_t *ft_file_load_file_into_tracked_allocation(const char *file_name)
{
    FtFsFile *file;
    uint32_t file_size;
    uint8_t *allocation;

    if (ft_file_check_readable_file(file_name) != 1) {
        g_diag_last_diagnostic_line = 2030;
        return 0;
    }

    file_size = ft_file_get_file_size_by_path(file_name);
    if (file_size == 0) {
        g_diag_last_diagnostic_line = 2040;
        return 0;
    }

    allocation = ft_platform_allocate_named_memory_arena_block(0, file_size);
    if (allocation == 0) {
        g_diag_last_diagnostic_line = 2050;
        return 0;
    }

    file = ft_fs_open_read(file_name);
    if (file == NULL) {
        g_diag_last_diagnostic_line = 2000;
        return 0;
    }

    if (ft_fs_read(file, allocation, file_size) != file_size) {
        ft_fs_close(file);
        g_diag_last_diagnostic_line = 2010;
        return 0;
    }

    ft_fs_close(file);
    return allocation;
}

/* Origine : 0x004576C0 WriteExactFileContents. */
/* Écrit un fichier entier. Renvoie 1, 2000 (ouverture) ou 2020 (écriture courte). */
/** @brief Écrit un fichier entier (voir file_utility.h). */
int32_t ft_file_write_exact_file_contents(
    const char *file_name,
    const void *source,
    uint32_t byte_count)
{
    int32_t transferred;

    transferred = ft_fs_write_file(file_name, source, byte_count);
    if (transferred < 0) {
        return 2000;
    }
    if ((uint32_t)transferred != byte_count) {
        return 2020;
    }
    return 1;
}

/* Origine : 0x00457760 GetFileSizeByPath. */
/*
 * Taille d'un fichier désigné par son chemin.
 * Bizarrerie d'origine : le fichier absent n'était pas testé (ftell sur un flux nul) ; -1 ici.
 */
/** @brief Taille d'un fichier désigné par son chemin (voir file_utility.h). */
int32_t ft_file_get_file_size_by_path(const char *file_name)
{
    return ft_fs_get_file_size(file_name);
}

/* Origine : 0x00457790 DeleteFileAndMapResult. */
/* Supprime un fichier. Renvoie 1, ou 2060 s'il n'a pas été supprimé (absent compris). */
/** @brief Supprime un fichier (voir file_utility.h). */
int32_t ft_file_delete_file_and_map_result(const char *file_name)
{
    return ft_fs_delete(file_name) ? 1 : 2060;
}

/* Origine : 0x004577E0 CheckReadableFile. */
/* Renvoie 1 si le fichier s'ouvre en lecture, 2031 sinon. */
/** @brief Dit si un fichier s'ouvre en lecture (voir file_utility.h). */
int32_t ft_file_check_readable_file(const char *file_name)
{
    FtFsFile *file;

    file = ft_fs_open_read(file_name);
    if (file == NULL) {
        return 2031;
    }

    ft_fs_close(file);
    return 1;
}

/* Recomp (étape 8.4) : le jeu lisait et écrivait fun_win.btz comme l'image de sa structure en
 * mémoire ; ces deux fonctions passent par la lecture champ par champ (game/settings). */
/** @brief Réglages lus d'un fichier (fun_win.btz) par ft_settings_decode (voir file_utility.h). */
int32_t ft_file_read_settings(const char *file_name, FtSettings *settings)
{
    FtFsFile *file;
    int32_t size;
    uint8_t *bytes;
    int32_t transferred;

    file = ft_fs_open_read(file_name);
    if (file == NULL) {
        return 0;
    }
    size = (int32_t)ft_fs_get_size(file);
    bytes = (uint8_t *)malloc(size > 0 ? (size_t)size : 1);
    if (bytes == NULL) {
        ft_fs_close(file);
        return 0;
    }
    transferred = (int32_t)ft_fs_read(file, bytes, (uint32_t)size);
    ft_fs_close(file);
    if (transferred != size) {
        free(bytes);
        return 0;
    }
    ft_settings_decode(bytes, (size_t)size, settings);
    free(bytes);
    return 1;
}

/** @brief Réglages écrits dans la disposition du fichier (fun_win.btz) (voir file_utility.h). */
int32_t ft_file_write_settings(const char *file_name, const FtSettings *settings)
{
    uint8_t bytes[FT_SETTINGS_FILE_SIZE];

    ft_settings_encode(settings, bytes);
    return ft_file_write_exact_file_contents(file_name, bytes, FT_SETTINGS_FILE_SIZE);
}

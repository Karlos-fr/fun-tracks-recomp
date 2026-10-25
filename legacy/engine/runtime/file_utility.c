/* Audit 2026-10-17: reconstructed bodies 0x00457550-0x004578C2 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Lecture et écriture des fichiers du jeu, avec les codes de résultat de 1997 (1 : réussite ;
 * 2000 à 2070 : échec, aussi notés dans g_diag_last_diagnostic_line par certaines routines).
 *
 * Origine : FUN_WIN.EXE 0x00457550-0x004578C2. En 1997, enveloppes de la CRT de fichiers (fopen,
 * fsetpos, fread, fwrite, ftell, fseek, remove, rename) ; elles passent maintenant par
 * platform/ft_fs.h (chemins « \ », casse indifférente).
 */
#include "runtime/file_utility.h"
#include <string.h>
/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BA780 g_FtString004BA780. */
char g_file_version_string[] = "File 1.00.0";

extern long g_diag_last_diagnostic_line;
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(long arena_index, unsigned long size);

/* Origine : 0x00457550 ReadExactFileSliceAtOffset. */
/* Lit byte_count octets à partir de offset. Renvoie 1, 2000 (ouverture) ou 2010 (lecture courte). */
long ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset)
{
    long transferred;

    transferred = ft_fs_read_slice(file_name, offset, destination, byte_count);
    if (transferred < 0) {
        return 2000;
    }
    /* En 1997, le fichier restait ouvert après une lecture courte ; il est fermé ici. */
    if ((unsigned long)transferred != byte_count) {
        return 2010;
    }
    return 1;
}

/* Origine : 0x004575D0 LoadFileIntoTrackedAllocation. */
/*
 * Charge un fichier entier dans un bloc de l'arène 0. Renvoie le bloc, ou 0 avec
 * g_diag_last_diagnostic_line à 2030 (illisible), 2040 (vide), 2050 (mémoire), 2000 ou 2010.
 */
FtAddress32 ft_file_load_file_into_tracked_allocation(const char *file_name)
{
    FtFsFile *file;
    unsigned long file_size;
    FtAddress32 allocation;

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

    if (ft_fs_read(file, (void *)allocation, file_size) != file_size) {
        ft_fs_close(file);
        g_diag_last_diagnostic_line = 2010;
        return 0;
    }

    ft_fs_close(file);
    return allocation;
}

/* Origine : 0x004576C0 WriteExactFileContents. */
/* Écrit un fichier entier. Renvoie 1, 2000 (ouverture) ou 2020 (écriture courte). */
long ft_file_write_exact_file_contents(
    const char *file_name,
    const void *source,
    unsigned long byte_count)
{
    long transferred;

    transferred = ft_fs_write_file(file_name, source, byte_count);
    if (transferred < 0) {
        return 2000;
    }
    if ((unsigned long)transferred != byte_count) {
        return 2020;
    }
    return 1;
}

/* Origine : 0x00457720 MeasureStreamLengthPreservingPosition. */
/* Taille d'un fichier ouvert, sans changer sa position. */
long ft_file_measure_stream_length_preserving_position(FtFsFile *file)
{
    return ft_fs_get_size(file);
}

/* Origine : 0x00457760 GetFileSizeByPath. */
/*
 * Taille d'un fichier désigné par son chemin.
 * Bizarrerie d'origine : le fichier absent n'était pas testé (ftell sur un flux nul) ; -1 ici.
 */
long ft_file_get_file_size_by_path(const char *file_name)
{
    return ft_fs_get_file_size(file_name);
}

/* Origine : 0x00457790 DeleteFileAndMapResult. */
/* Supprime un fichier. Renvoie 1, ou 2060 s'il n'a pas été supprimé (absent compris). */
long ft_file_delete_file_and_map_result(const char *file_name)
{
    return ft_fs_delete(file_name) ? 1 : 2060;
}

/* Origine : 0x004577B0 MoveFileAndMapResult. */
/* Renomme un fichier. Renvoie 1, ou 2070 en cas d'échec (destination existante comprise). */
long ft_file_move_file_and_map_result(
    const char *existing_name,
    const char *new_name)
{
    return ft_fs_rename(existing_name, new_name) ? 1 : 2070;
}

/* Origine : 0x004577E0 CheckReadableFile. */
/* Renvoie 1 si le fichier s'ouvre en lecture, 2031 sinon. */
long ft_file_check_readable_file(const char *file_name)
{
    FtFsFile *file;

    file = ft_fs_open_read(file_name);
    if (file == NULL) {
        return 2031;
    }

    ft_fs_close(file);
    return 1;
}

/* Origine : 0x00457810 OpenFirstCandidatePathWithSuffix. */
/*
 * Ouvre en lecture et écriture « <préfixe><suffixe> » pour le premier préfixe d'une liste
 * terminée par une chaîne vide. Aucun appelant connu.
 * Bizarrerie d'origine : la lisibilité est testée sur le suffixe seul, et le test rend 2031 (non
 * nul) en cas d'échec : le premier préfixe est toujours pris.
 */
FtFsFile *ft_file_open_first_candidate_path_with_suffix(
    const char *suffix,
    const char *const *path_prefixes)
{
    char file_name[516];

    while ((*path_prefixes)[0] != '\0') {
        strcpy(file_name, *path_prefixes);
        strcat(file_name, suffix);
        if (ft_file_check_readable_file(suffix) != 0) {
            return ft_fs_open_update(file_name);
        }
        ++path_prefixes;
    }

    return 0;
}

/* Audit 2026-10-17: reconstructed bodies 0x00457550-0x004578C2 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * File utility wrappers around the C runtime file routines.
 *
 * Probable original compilation unit: 0x00457550-0x004578C2
 */
#include "runtime/file_utility.h"
#include <stdio.h>
#include <string.h>
/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BA780 g_FtString004BA780. */
char g_file_version_string[] = "File 1.00.0";

extern long g_diag_last_diagnostic_line;
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(long arena_index, unsigned long size);

/* Origine : 0x00457550 ReadExactFileSliceAtOffset. */
long ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset)
{
    fpos_t position;
    FILE *stream;

    stream = fopen(file_name, "rb");
    if (stream == 0) {
        return 2000;
    }

    position = offset;
    fsetpos(stream, &position);
    if (fread(destination, 1u, byte_count, stream) != byte_count) {
        return 2010;
    }

    fclose(stream);
    return 1;
}

/* Origine : 0x004575D0 LoadFileIntoTrackedAllocation. */
FtAddress32 ft_file_load_file_into_tracked_allocation(const char *file_name)
{
    FILE *stream;
    unsigned long file_size;
    FtAddress32 allocation;
    fpos_t position;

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

    stream = fopen(file_name, "rb");
    if (stream == 0) {
        g_diag_last_diagnostic_line = 2000;
        return 0;
    }

    position = 0;
    fsetpos(stream, &position);
    if (file_size != fread((void *)allocation, 1, file_size, stream)) {
        g_diag_last_diagnostic_line = 2010;
        return 0;
    }

    fclose(stream);
    return allocation;
}

/* Origine : 0x004576C0 WriteExactFileContents. */
long ft_file_write_exact_file_contents(
    const char *file_name,
    const void *source,
    unsigned long byte_count)
{
    FILE *stream;

    stream = fopen(file_name, "wb");
    if (stream == 0) {
        return 2000;
    }

    if (byte_count != fwrite(source, 1u, byte_count, stream)) {
        return 2020;
    }

    fclose(stream);
    return 1;
}

/* Origine : 0x00457720 MeasureStreamLengthPreservingPosition. */
long ft_file_measure_stream_length_preserving_position(FILE *stream)
{
    long original_position;
    long stream_length;

    original_position = ftell(stream);
    fseek(stream, 0, SEEK_END);
    stream_length = ftell(stream);
    fseek(stream, original_position, SEEK_SET);
    return stream_length;
}

/* Origine : 0x00457760 GetFileSizeByPath. */
long ft_file_get_file_size_by_path(const char *file_name)
{
    FILE *stream;
    long size;

    stream = fopen(file_name, "r");
    size = ft_file_measure_stream_length_preserving_position(stream);
    fclose(stream);
    return size;
}

/* Origine : 0x00457790 DeleteFileAndMapResult. */
long ft_file_delete_file_and_map_result(const char *file_name)
{
    return remove(file_name) != 0 ? 2060 : 1;
}

/* Origine : 0x004577B0 MoveFileAndMapResult. */
long ft_file_move_file_and_map_result(
    const char *existing_name,
    const char *new_name)
{
    return rename(existing_name, new_name) != 0 ? 2070 : 1;
}

/* Origine : 0x004577E0 CheckReadableFile. */
long ft_file_check_readable_file(const char *file_name)
{
    FILE *stream;

    stream = fopen(file_name, "r");
    if (stream == 0) {
        return 2031;
    }

    fclose(stream);
    return 1;
}

/* Origine : 0x00457810 OpenFirstCandidatePathWithSuffix. */
/* Open "<prefix><suffix>" for the first prefix of the empty-string-terminated
 * list. The original checks the suffix alone for readability. */
FILE *ft_file_open_first_candidate_path_with_suffix(
    const char *suffix,
    const char *const *path_prefixes)
{
    char file_name[516];

    while ((*path_prefixes)[0] != '\0') {
        strcpy(file_name, *path_prefixes);
        strcat(file_name, suffix);
        if (ft_file_check_readable_file(suffix) != 0) {
            return fopen(file_name, "rb+");
        }
        ++path_prefixes;
    }

    return 0;
}


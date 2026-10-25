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
/* Version string opening the file's data; no routine reads it. */
// GLOBAL: FUNWIN 0x004BA780
char g_FtString004BA780[] = "File 1.00.0";

extern long g_FtLastDiagnosticLine;
extern FtAddress32 AllocateNamedMemoryArenaBlock(long arena_index, unsigned long size);

// FUNCTION: FUNWIN 0x00457550
long ReadExactFileSliceAtOffset(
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

// FUNCTION: FUNWIN 0x004575D0
FtAddress32 LoadFileIntoTrackedAllocation(const char *file_name)
{
    FILE *stream;
    unsigned long file_size;
    FtAddress32 allocation;
    fpos_t position;

    if (CheckReadableFile(file_name) != 1) {
        g_FtLastDiagnosticLine = 2030;
        return 0;
    }

    file_size = GetFileSizeByPath(file_name);
    if (file_size == 0) {
        g_FtLastDiagnosticLine = 2040;
        return 0;
    }

    allocation = AllocateNamedMemoryArenaBlock(0, file_size);
    if (allocation == 0) {
        g_FtLastDiagnosticLine = 2050;
        return 0;
    }

    stream = fopen(file_name, "rb");
    if (stream == 0) {
        g_FtLastDiagnosticLine = 2000;
        return 0;
    }

    position = 0;
    fsetpos(stream, &position);
    if (file_size != fread((void *)allocation, 1, file_size, stream)) {
        g_FtLastDiagnosticLine = 2010;
        return 0;
    }

    fclose(stream);
    return allocation;
}

// FUNCTION: FUNWIN 0x004576C0
long WriteExactFileContents(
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

// FUNCTION: FUNWIN 0x00457720
long MeasureStreamLengthPreservingPosition(FILE *stream)
{
    long original_position;
    long stream_length;

    original_position = ftell(stream);
    fseek(stream, 0, SEEK_END);
    stream_length = ftell(stream);
    fseek(stream, original_position, SEEK_SET);
    return stream_length;
}

// FUNCTION: FUNWIN 0x00457760
long GetFileSizeByPath(const char *file_name)
{
    FILE *stream;
    long size;

    stream = fopen(file_name, "r");
    size = MeasureStreamLengthPreservingPosition(stream);
    fclose(stream);
    return size;
}

// FUNCTION: FUNWIN 0x00457790
long DeleteFileAndMapResult(const char *file_name)
{
    return remove(file_name) != 0 ? 2060 : 1;
}

// FUNCTION: FUNWIN 0x004577B0
long MoveFileAndMapResult(
    const char *existing_name,
    const char *new_name)
{
    return rename(existing_name, new_name) != 0 ? 2070 : 1;
}

// FUNCTION: FUNWIN 0x004577E0
long CheckReadableFile(const char *file_name)
{
    FILE *stream;

    stream = fopen(file_name, "r");
    if (stream == 0) {
        return 2031;
    }

    fclose(stream);
    return 1;
}

// FUNCTION: FUNWIN 0x00457810
/* Open "<prefix><suffix>" for the first prefix of the empty-string-terminated
 * list. The original checks the suffix alone for readability. */
FILE *OpenFirstCandidatePathWithSuffix(
    const char *suffix,
    const char *const *path_prefixes)
{
    char file_name[516];

    while ((*path_prefixes)[0] != '\0') {
        strcpy(file_name, *path_prefixes);
        strcat(file_name, suffix);
        if (CheckReadableFile(suffix) != 0) {
            return fopen(file_name, "rb+");
        }
        ++path_prefixes;
    }

    return 0;
}


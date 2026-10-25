#ifndef FUNTRACKS_FILE_UTILITY_H
#define FUNTRACKS_FILE_UTILITY_H

#include "base_types.h"
#include <stdio.h>

long ReadExactFileSliceAtOffset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset);
FtAddress32 LoadFileIntoTrackedAllocation(const char *file_name);
long WriteExactFileContents(
    const char *file_name,
    const void *source,
    unsigned long byte_count);
long MeasureStreamLengthPreservingPosition(FILE *stream);
long GetFileSizeByPath(const char *file_name);
long DeleteFileAndMapResult(const char *file_name);
long MoveFileAndMapResult(
    const char *existing_name,
    const char *new_name);
long CheckReadableFile(const char *file_name);
FILE *OpenFirstCandidatePathWithSuffix(
    const char *suffix,
    const char *const *path_prefixes);


#endif /* FUNTRACKS_FILE_UTILITY_H */

#ifndef FUNTRACKS_FILE_UTILITY_H
#define FUNTRACKS_FILE_UTILITY_H

#include "base_types.h"
#include "platform/ft_fs.h"

int32_t ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    uint32_t byte_count,
    int32_t offset);
FtAddress32 ft_file_load_file_into_tracked_allocation(const char *file_name);
int32_t ft_file_write_exact_file_contents(
    const char *file_name,
    const void *source,
    uint32_t byte_count);
int32_t ft_file_measure_stream_length_preserving_position(FtFsFile *file);
int32_t ft_file_get_file_size_by_path(const char *file_name);
int32_t ft_file_delete_file_and_map_result(const char *file_name);
int32_t ft_file_move_file_and_map_result(
    const char *existing_name,
    const char *new_name);
int32_t ft_file_check_readable_file(const char *file_name);
FtFsFile *ft_file_open_first_candidate_path_with_suffix(
    const char *suffix,
    const char *const *path_prefixes);


#endif /* FUNTRACKS_FILE_UTILITY_H */

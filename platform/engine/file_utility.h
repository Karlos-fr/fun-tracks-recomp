#ifndef FUNTRACKS_FILE_UTILITY_H
#define FUNTRACKS_FILE_UTILITY_H

#include "game/base_types.h"
#include "platform/ft_fs.h"
#include "game/settings/settings_file.h"

int32_t ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    uint32_t byte_count,
    int32_t offset);
uint8_t *ft_file_load_file_into_tracked_allocation(const char *file_name);
int32_t ft_file_write_exact_file_contents(
    const char *file_name,
    const void *source,
    uint32_t byte_count);
int32_t ft_file_get_file_size_by_path(const char *file_name);
int32_t ft_file_delete_file_and_map_result(const char *file_name);
int32_t ft_file_check_readable_file(const char *file_name);
/* Réglages lus d'un fichier (fun_win.btz) par ft_settings_decode : 1, ou 0 si illisible. */
int32_t ft_file_read_settings(const char *file_name, FtSettings *settings);
/* Réglages écrits dans la disposition du fichier ; même résultat que ft_file_write_exact_file_contents. */
int32_t ft_file_write_settings(const char *file_name, const FtSettings *settings);


#endif /* FUNTRACKS_FILE_UTILITY_H */

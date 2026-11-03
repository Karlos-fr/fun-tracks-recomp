/**
 * @file srf_file.c
 * @brief Lecture d'un fichier .SRF dans des tableaux natifs (voir srf_file.h).
 *
 * Origine : LoadSrfLevelData (FUN_WIN.EXE 0x004125B0), qui relogeait les décalages en place.
 */
#include "game/world/srf_file.h"

#include <stdlib.h>
#include <string.h>

#include "game/io/le_reader.h"

/** Tailles des éléments dans le fichier. */
enum FtSrfFileLayout {
    SRF_HEADER_SIZE = 36,
    SRF_CELL_SIZE = 12,
    SRF_BOUND_SIZE = 24,
    SRF_LIST_ENTRY_SIZE = 4
};

/**
 * @brief Pointeur sur l'entrée d'une liste désignée par un décalage en octets.
 * @param list Liste.
 * @param list_count Nombre d'entrées de la liste.
 * @param byte_offset Décalage, en octets.
 * @param count Nombre d'entrées de la plage.
 * @param valid Mis à 0 si le décalage ou la plage sort de la liste.
 * @return L'entrée, ou 0 si le décalage n'est pas une entrée de la liste ou si la plage en sort.
 */
static const FtSpatialBound *const *list_entry(const FtSpatialBound **list, int32_t list_count,
                                               uint32_t byte_offset, uint16_t count, int *valid)
{
    uint32_t index = byte_offset / SRF_LIST_ENTRY_SIZE;

    if (byte_offset % SRF_LIST_ENTRY_SIZE != 0 || index > (uint32_t)list_count ||
        count > (uint32_t)list_count - index) {
        *valid = 0;
        return 0;
    }
    return list + index;
}

/**
 * @brief Lit un fichier .SRF chargé.
 * @param data Octets du fichier.
 * @param size Taille du fichier.
 * @param level Rempli ; ses tableaux sont alloués (ft_srf_release les libère).
 * @return 1 si le fichier est complet et cohérent, 0 sinon (level est alors vide).
 */
int ft_srf_parse(const void *data, size_t size, FtSrfLevel *level)
{
    FtLeReader reader;
    size_t cell_count;
    size_t index;
    int valid = 1;
    int32_t list_count;

    memset(level, 0, sizeof(*level));
    ft_le_reader_init(&reader, data, size);
    level->view_width = ft_le_read_i32(&reader);
    level->view_height = ft_le_read_i32(&reader);
    level->cell_height = ft_le_read_i32(&reader);
    level->cell_width = ft_le_read_i32(&reader);
    level->column_count = ft_le_read_i32(&reader);
    level->row_count = ft_le_read_i32(&reader);
    level->bound_count = ft_le_read_i32(&reader);
    level->upper_list_count = ft_le_read_i32(&reader);
    level->lower_list_count = ft_le_read_i32(&reader);
    if (reader.failed || level->column_count <= 0 || level->row_count <= 0 || level->bound_count < 0 ||
        level->upper_list_count < 0 || level->lower_list_count < 0 ||
        /* Par division : le produit des dimensions déborderait en 32 bits avant d'être comparé. */
        (size_t)level->column_count > size / SRF_CELL_SIZE / (size_t)level->row_count ||
        (size_t)level->bound_count > size / SRF_BOUND_SIZE ||
        (size_t)level->upper_list_count + (size_t)level->lower_list_count > size / SRF_LIST_ENTRY_SIZE) {
        memset(level, 0, sizeof(*level));
        return 0;
    }

    cell_count = (size_t)level->column_count * (size_t)level->row_count;
    list_count = level->upper_list_count + level->lower_list_count;
    level->cells = (FtSpatialCell *)calloc(cell_count, sizeof(FtSpatialCell));
    level->bounds = (FtSpatialBound *)calloc((size_t)level->bound_count + 1, sizeof(FtSpatialBound));
    level->owner_indices = (uint32_t *)calloc((size_t)level->bound_count + 1, sizeof(uint32_t));
    level->upper_list = (const FtSpatialBound **)calloc((size_t)list_count + 1, sizeof(FtSpatialBound *));
    if (!level->cells || !level->bounds || !level->owner_indices || !level->upper_list) {
        ft_srf_release(level);
        return 0;
    }
    level->lower_list = level->upper_list + level->upper_list_count;

    /* Bords, puis listes : les cellules désignent des entrées des listes. */
    ft_le_reader_seek(&reader, SRF_HEADER_SIZE + cell_count * SRF_CELL_SIZE);
    for (index = 0; index < (size_t)level->bound_count; ++index) {
        FtSpatialBound *bound = &level->bounds[index];
        uint32_t owner_offset;

        bound->base_position = ft_le_read_i32(&reader);
        bound->start_depth = ft_le_read_i32(&reader);
        bound->first_slope = ft_le_read_i32(&reader);
        bound->second_slope = ft_le_read_i32(&reader);
        bound->span = ft_le_read_i16(&reader);
        bound->triplet_index = ft_le_read_u16(&reader);
        bound->owner = 0;
        owner_offset = ft_le_read_u32(&reader);
        if (owner_offset % FT_SRF_FILE_OWNER_SIZE != 0) {
            valid = 0;
        }
        level->owner_indices[index] = owner_offset / FT_SRF_FILE_OWNER_SIZE;
    }
    for (index = 0; index < (size_t)list_count; ++index) {
        uint32_t bound_offset = ft_le_read_u32(&reader);
        uint32_t bound_index = bound_offset / SRF_BOUND_SIZE;

        if (bound_offset % SRF_BOUND_SIZE != 0 || bound_index >= (uint32_t)level->bound_count) {
            valid = 0;
            bound_index = 0;
        }
        level->upper_list[index] = &level->bounds[bound_index];
    }

    ft_le_reader_seek(&reader, SRF_HEADER_SIZE);
    for (index = 0; index < cell_count; ++index) {
        FtSpatialCell *cell = &level->cells[index];
        uint32_t lower_offset = ft_le_read_u32(&reader);
        uint32_t upper_offset = ft_le_read_u32(&reader);

        cell->upper_count = ft_le_read_u16(&reader);
        cell->lower_count = ft_le_read_u16(&reader);
        /* Une liste vide garde un décalage sans objet : elle reste à 0. */
        if (cell->lower_count != 0) {
            cell->lower_items = list_entry(level->lower_list, level->lower_list_count, lower_offset,
                                           cell->lower_count, &valid);
        }
        if (cell->upper_count != 0) {
            cell->upper_items = list_entry(level->upper_list, level->upper_list_count, upper_offset,
                                           cell->upper_count, &valid);
        }
    }

    if (reader.failed || !valid) {
        ft_srf_release(level);
        return 0;
    }
    return 1;
}

/**
 * @brief Relie chaque bord à son objet propriétaire : owner_base + rang × owner_stride.
 * @param level Fichier lu.
 * @param owner_base Premier objet de la réserve d'objets spatiaux.
 * @param owner_stride Taille d'un objet de la réserve dans ce programme.
 */
void ft_srf_bind_owners(FtSrfLevel *level, const void *owner_base, size_t owner_stride)
{
    int32_t index;

    for (index = 0; index < level->bound_count; ++index) {
        level->bounds[index].owner = (const FtSpatialBoundOwner *)((const uint8_t *)owner_base +
                                                                   level->owner_indices[index] * owner_stride);
    }
}

/** @brief Libère les tableaux d'un fichier lu et remet la structure à zéro (voir srf_file.h). */
void ft_srf_release(FtSrfLevel *level)
{
    free(level->cells);
    free(level->bounds);
    free(level->owner_indices);
    free((void *)level->upper_list);
    memset(level, 0, sizeof(*level));
}

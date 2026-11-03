/**
 * @file ghost_file.c
 * @brief Lecture et écriture des fichiers fantômes (voir ghost_file.h).
 *
 * Origine : LoadGhostCarRecording (FUN_WIN.EXE 0x00420230) pour la lecture ; l'enregistrement
 * d'un nouveau meilleur temps dans ProcessRaceFrameInputAndState pour l'écriture.
 */
#include "game/race/ghost_file.h"

#include <string.h>

#include "game/io/le_reader.h"

/** Début des images dans le fichier. */
enum FtGhostFileLayout { GHOST_FRAMES_OFFSET = 10 };

/**
 * @brief Écrit un entier de 16 bits signé en petit-boutiste.
 * @param bytes Reçoit les deux octets.
 * @param value Entier.
 */
static void put_i16(uint8_t *bytes, int16_t value)
{
    bytes[0] = (uint8_t)((uint16_t)value & 0xFF);
    bytes[1] = (uint8_t)((uint16_t)value >> 8);
}

/**
 * @brief Lit un fichier fantôme.
 * @param file FT_GHOST_FILE_SIZE octets.
 * @param header En-tête lu ; le nom est coupé à 15 caractères (l'original pouvait déborder).
 * @param frames FT_GHOST_FILE_FRAME_COUNT × 7 entiers, ou 0 pour ne lire que l'en-tête.
 */
void ft_ghost_file_decode(const uint8_t *file, FtGhostFileHeader *header, int16_t *frames)
{
    size_t index;

    header->car_index = (int16_t)ft_le_u16_at(file, 0);
    header->track_index = (int16_t)ft_le_u16_at(file, 2);
    header->time_cs = (int16_t)ft_le_u16_at(file, 4);
    /* Nom : jusqu'au premier octet nul, même dans les images qui le suivent. */
    for (index = 0; index + 1 < FT_GHOST_FILE_NAME_LENGTH && 6 + index < FT_GHOST_FILE_SIZE &&
                    file[6 + index] != 0;
         ++index) {
        header->driver_name[index] = (char)file[6 + index];
    }
    header->driver_name[index] = 0;

    if (frames != 0) {
        for (index = 0; index < (size_t)FT_GHOST_FILE_FRAME_COUNT * FT_GHOST_FILE_FRAME_VALUES; ++index) {
            frames[index] = (int16_t)ft_le_u16_at(file, GHOST_FRAMES_OFFSET + index * 2);
        }
    }
}

/**
 * @brief Écrit un fichier fantôme.
 * @param header En-tête ; seuls les quatre premiers octets du nom tiennent dans le fichier.
 * @param frames FT_GHOST_FILE_FRAME_COUNT × 7 entiers.
 * @param file FT_GHOST_FILE_SIZE octets écrits.
 */
void ft_ghost_file_encode(const FtGhostFileHeader *header, const int16_t *frames, uint8_t *file)
{
    size_t name_length;
    size_t index;

    memset(file, 0, FT_GHOST_FILE_SIZE);
    put_i16(file, header->car_index);
    put_i16(file + 2, header->track_index);
    put_i16(file + 4, header->time_cs);
    /* Le nom et son zéro final, recouverts au-delà de +10 par les images. */
    name_length = strlen(header->driver_name) + 1;
    memcpy(file + 6, header->driver_name, name_length < 4 ? name_length : 4);
    for (index = 0; index < (size_t)FT_GHOST_FILE_FRAME_COUNT * FT_GHOST_FILE_FRAME_VALUES; ++index) {
        put_i16(file + GHOST_FRAMES_OFFSET + index * 2, frames[index]);
    }
}

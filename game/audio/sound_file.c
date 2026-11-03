/**
 * @file sound_file.c
 * @brief Lecture des en-têtes des fichiers de sons (voir sound_file.h).
 *
 * Origine : LoadGf1PatchSoundResource (FUN_WIN.EXE 0x004583E0), LoadXiSoundResource (0x00458600)
 * et LoadWaveSoundResource (0x00458900), qui lisaient ces en-têtes dans des structures par fread.
 */
#include "game/audio/sound_file.h"

#include <string.h>

#include "game/io/le_reader.h"

/**
 * @brief Lit les champs utiles des FT_SOUND_FILE_GF1_HEADER_SIZE premiers octets d'un .PAT
 *        (voir sound_file.h).
 */
void ft_sound_file_read_gf1(const uint8_t *bytes, FtSoundFileGf1 *header)
{
    memcpy(header->signature, bytes, sizeof(header->signature));
    header->data_byte_count = (int32_t)ft_le_u32_at(bytes, 0xF7);
    header->loop_start_bytes = (int32_t)ft_le_u32_at(bytes, 0xFB);
    header->loop_end_bytes = (int32_t)ft_le_u32_at(bytes, 0xFF);
    header->sample_rate = ft_le_u16_at(bytes, 0x103);
    header->modes = bytes[0x126];
}

/**
 * @brief Lit les champs utiles des FT_SOUND_FILE_XI_HEADER_SIZE octets de l'en-tête d'un .XI
 *        (voir sound_file.h).
 */
void ft_sound_file_read_xi(const uint8_t *bytes, FtSoundFileXi *header)
{
    header->data_byte_count = (int32_t)ft_le_u32_at(bytes, 0);
    header->loop_start_bytes = (int32_t)ft_le_u32_at(bytes, 4);
    header->loop_length_bytes = (int32_t)ft_le_u32_at(bytes, 8);
    header->sample_flags = bytes[14];
}

/** @brief Lit les FT_SOUND_FILE_WAVE_FORMAT_SIZE premiers octets d'un bloc « fmt » (voir sound_file.h). */
void ft_sound_file_read_wave_format(const uint8_t *bytes, FtSoundFileWaveFormat *format)
{
    format->format_tag = ft_le_u16_at(bytes, 0);
    format->channel_count = ft_le_u16_at(bytes, 2);
    format->sample_rate = ft_le_u32_at(bytes, 4);
    format->bits_per_sample = ft_le_u16_at(bytes, 14);
}

/**
 * @brief Mot de 32 bits d'un bloc lu en partie.
 * @param bytes Début du bloc.
 * @param size Octets lus.
 * @param offset Position du mot.
 * @return Le mot, ou 0 s'il n'a pas été lu.
 */
static uint32_t read_u32_within(const uint8_t *bytes, size_t size, size_t offset)
{
    return offset + 4 <= size ? ft_le_u32_at(bytes, offset) : 0;
}

/** @brief Lit la boucle d'un bloc « smpl » (voir sound_file.h). */
void ft_sound_file_read_wave_loop(const uint8_t *bytes, size_t size, FtSoundFileWaveLoop *loop)
{
    loop->loop_count = read_u32_within(bytes, size, 28);
    loop->loop_start = read_u32_within(bytes, size, 44);
    loop->loop_end = read_u32_within(bytes, size, 48);
}

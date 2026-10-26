/**
 * @file settings_file.c
 * @brief Lecture et écriture de fun_win.btz champ par champ (voir settings_file.h).
 */
#include "game/settings/settings_file.h"

#include <string.h>

#include "game/io/le_reader.h"

/** Parcours du fichier, dans un sens ou dans l'autre. */
typedef struct FtSettingsCodec {
    uint8_t *bytes; /**< Image du fichier. */
    size_t position;
    int writing;    /**< 1 : réglages vers fichier ; 0 : fichier vers réglages. */
} FtSettingsCodec;

static void codec_i32(FtSettingsCodec *codec, int32_t *value)
{
    uint8_t *bytes = codec->bytes + codec->position;

    if (codec->writing) {
        uint32_t bits = (uint32_t)*value;

        bytes[0] = (uint8_t)bits;
        bytes[1] = (uint8_t)(bits >> 8);
        bytes[2] = (uint8_t)(bits >> 16);
        bytes[3] = (uint8_t)(bits >> 24);
    } else {
        *value = (int32_t)ft_le_u32_at(bytes, 0);
    }
    codec->position += 4;
}

static void codec_i32_array(FtSettingsCodec *codec, int32_t *values, size_t count)
{
    size_t index;

    for (index = 0; index < count; ++index) {
        codec_i32(codec, &values[index]);
    }
}

static void codec_bytes(FtSettingsCodec *codec, void *values, size_t count)
{
    if (codec->writing) {
        memcpy(codec->bytes + codec->position, values, count);
    } else {
        memcpy(values, codec->bytes + codec->position, count);
    }
    codec->position += count;
}

/** @brief Double IEEE 754 de 64 bits, petit-boutiste. */
static void codec_f64(FtSettingsCodec *codec, double *value)
{
    uint8_t *bytes = codec->bytes + codec->position;
    uint64_t bits;
    int shift;

    if (codec->writing) {
        memcpy(&bits, value, sizeof(bits));
        for (shift = 0; shift < 8; ++shift) {
            bytes[shift] = (uint8_t)(bits >> (8 * shift));
        }
    } else {
        bits = 0;
        for (shift = 0; shift < 8; ++shift) {
            bits |= (uint64_t)bytes[shift] << (8 * shift);
        }
        memcpy(value, &bits, sizeof(bits));
    }
    codec->position += 8;
}

static void codec_records(FtSettingsCodec *codec, FtSettingsRecordTable *table)
{
    size_t index;

    codec_bytes(codec, table->names, sizeof(table->names));
    for (index = 0; index < FT_SETTINGS_RECORD_COUNT; ++index) {
        codec_f64(codec, &table->times_s[index]);
    }
}

/** @brief Tous les champs, dans l'ordre du fichier. */
static void codec_settings(FtSettingsCodec *codec, FtSettings *settings)
{
    size_t track;

    codec_i32(codec, &settings->version);
    codec_i32(codec, &settings->is_two_players);
    codec_i32(codec, &settings->game_mode);
    codec_i32(codec, &settings->difficulty);
    codec_i32(codec, &settings->is_ghost_car_enabled);
    codec_i32(codec, &settings->has_obstacles);
    codec_i32(codec, &settings->unused_after_obstacles);
    codec_i32_array(codec, settings->participant_cars, FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_i32(codec, &settings->unused_after_cars);
    codec_i32_array(codec, settings->player_cars, 2);
    codec_i32_array(codec, settings->participant_gearboxes, FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_i32(codec, &settings->player2_gearbox);
    codec_bytes(codec, settings->participant_names, sizeof(settings->participant_names));
    codec_bytes(codec, settings->player2_name, sizeof(settings->player2_name));
    codec_i32(codec, &settings->track_index);
    codec_i32(codec, &settings->cd_track);
    codec_i32(codec, &settings->is_cd_music_enabled);
    codec_i32(codec, &settings->sfx_volume);
    codec_i32(codec, &settings->screen_size);
    codec_i32(codec, &settings->view_size_index);
    codec_i32(codec, &settings->resolution);
    codec_i32(codec, &settings->has_perspective_polygons);
    codec_i32(codec, &settings->has_skid_marks);
    codec_i32(codec, &settings->has_smoke);
    codec_i32_array(codec, settings->unused_after_smoke, 2);
    codec_i32_array(codec, settings->player_controls, 2);
    codec_i32_array(codec, settings->player_auto_accelerate, 2);
    codec_i32_array(codec, settings->participant_order, FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_i32(codec, &settings->participant_count);
    codec_i32(codec, &settings->unused_after_participant_count);
    codec_i32(codec, &settings->is_mip_mapping_enabled);
    codec_i32_array(codec, settings->participant_controls, FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_bytes(codec, settings->key_bindings, sizeof(settings->key_bindings));
    codec_i32_array(codec, settings->unused_after_key_bindings, 2);
    codec_i32(codec, &settings->network_mode);
    codec_bytes(codec, settings->unused_texts, sizeof(settings->unused_texts));
    codec_bytes(codec, settings->unused_after_texts, sizeof(settings->unused_after_texts));
    for (track = 0; track < FT_SETTINGS_TRACK_COUNT; ++track) {
        codec_records(codec, &settings->track_records[track].race);
        codec_records(codec, &settings->track_records[track].lap);
    }
    codec_i32_array(codec, settings->menu_option_values, FT_SETTINGS_MENU_OPTION_COUNT);
    codec_i32_array(codec, settings->unused_after_menu_values, 5);
    codec_i32(codec, &settings->records_view_track);
    codec_i32(codec, &settings->records_view_kind);
    codec_i32(codec, &settings->unlocked_bonus_car_count);
    codec_i32(codec, &settings->is_last_bonus_car_unlocked);
    codec_i32(codec, &settings->cleared_on_menu_reset);
    codec_i32(codec, &settings->language);
}

void ft_settings_encode(const FtSettings *settings, uint8_t *out)
{
    FtSettingsCodec codec;
    FtSettings copy = *settings;

    codec.bytes = out;
    codec.position = 0;
    codec.writing = 1;
    codec_settings(&codec, &copy);
}

void ft_settings_decode(const void *data, size_t size, FtSettings *settings)
{
    uint8_t image[FT_SETTINGS_FILE_SIZE];
    FtSettingsCodec codec;

    if (size > FT_SETTINGS_FILE_SIZE) {
        size = FT_SETTINGS_FILE_SIZE;
    }
    /* Un fichier court ne remplace que ses premiers octets. */
    ft_settings_encode(settings, image);
    memcpy(image, data, size);
    codec.bytes = image;
    codec.position = 0;
    codec.writing = 0;
    codec_settings(&codec, settings);
}

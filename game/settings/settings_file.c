/**
 * @file settings_file.c
 * @brief Lecture et écriture de fun_win.btz champ par champ (voir settings_file.h).
 *
 * La structure FtSettings est compactée : beaucoup de ses entiers ne sont pas alignés. Aucun
 * pointeur vers un de ses champs n'est donc formé (lecture interdite sur certains processeurs) :
 * chaque champ est copié octet par octet d'après son décalage (offsetof).
 */
#include "game/settings/settings_file.h"

#include <string.h>

#include "game/io/le_reader.h"

/** Parcours du fichier, dans un sens ou dans l'autre. */
typedef struct FtSettingsCodec {
    uint8_t *file;     /**< Image du fichier. */
    uint8_t *settings; /**< Octets de la structure FtSettings. */
    size_t position;   /**< Position dans le fichier. */
    int writing;       /**< 1 : réglages vers fichier ; 0 : fichier vers réglages. */
} FtSettingsCodec;

/** Décalage et taille d'un champ de FtSettings. */
#define FIELD(name) offsetof(FtSettings, name)
#define FIELD_SIZE(name) sizeof(((const FtSettings *)0)->name)

/**
 * @brief Lit ou écrit des entiers de 32 bits à partir d'un décalage de la structure.
 * @param codec Lecture ou écriture en cours, dont la position avance.
 * @param offset Décalage dans la structure.
 * @param count Nombre d'entiers.
 */
static void codec_i32(FtSettingsCodec *codec, size_t offset, size_t count)
{
    size_t index;

    for (index = 0; index < count; ++index) {
        uint8_t *bytes = codec->file + codec->position;
        uint8_t *field = codec->settings + offset + index * 4;
        int32_t value;

        if (codec->writing) {
            uint32_t bits;

            memcpy(&value, field, sizeof(value));
            bits = (uint32_t)value;
            bytes[0] = (uint8_t)bits;
            bytes[1] = (uint8_t)(bits >> 8);
            bytes[2] = (uint8_t)(bits >> 16);
            bytes[3] = (uint8_t)(bits >> 24);
        } else {
            value = (int32_t)ft_le_u32_at(bytes, 0);
            memcpy(field, &value, sizeof(value));
        }
        codec->position += 4;
    }
}

/**
 * @brief Lit ou écrit des octets tels quels (textes, codes de touches).
 * @param codec Lecture ou écriture en cours, dont la position avance.
 * @param offset Décalage dans la structure.
 * @param count Nombre d'octets.
 */
static void codec_bytes(FtSettingsCodec *codec, size_t offset, size_t count)
{
    if (codec->writing) {
        memcpy(codec->file + codec->position, codec->settings + offset, count);
    } else {
        memcpy(codec->settings + offset, codec->file + codec->position, count);
    }
    codec->position += count;
}

/**
 * @brief Lit ou écrit un double IEEE 754 de 64 bits, petit-boutiste.
 * @param codec Lecture ou écriture en cours, dont la position avance.
 * @param offset Décalage dans la structure.
 */
static void codec_f64(FtSettingsCodec *codec, size_t offset)
{
    uint8_t *bytes = codec->file + codec->position;
    uint8_t *field = codec->settings + offset;
    uint64_t bits = 0;
    double value;
    int shift;

    if (codec->writing) {
        memcpy(&value, field, sizeof(value));
        memcpy(&bits, &value, sizeof(bits));
        for (shift = 0; shift < 8; ++shift) {
            bytes[shift] = (uint8_t)(bits >> (8 * shift));
        }
    } else {
        for (shift = 0; shift < 8; ++shift) {
            bits |= (uint64_t)bytes[shift] << (8 * shift);
        }
        memcpy(&value, &bits, sizeof(value));
        memcpy(field, &value, sizeof(value));
    }
    codec->position += 8;
}

/**
 * @brief Lit ou écrit un tableau de meilleurs temps.
 * @param codec Lecture ou écriture en cours, dont la position avance.
 * @param offset Décalage du tableau dans la structure.
 */
static void codec_records(FtSettingsCodec *codec, size_t offset)
{
    size_t index;

    codec_bytes(codec, offset + offsetof(FtSettingsRecordTable, names), sizeof(((const FtSettingsRecordTable *)0)->names));
    for (index = 0; index < FT_SETTINGS_RECORD_COUNT; ++index) {
        codec_f64(codec, offset + offsetof(FtSettingsRecordTable, times_s) + index * sizeof(double));
    }
}

/**
 * @brief Lit ou écrit tous les champs, dans l'ordre du fichier.
 * @param codec Lecture ou écriture en cours.
 */
static void codec_settings(FtSettingsCodec *codec)
{
    size_t track;

    codec_i32(codec, FIELD(version), 1);
    codec_i32(codec, FIELD(is_two_players), 1);
    codec_i32(codec, FIELD(game_mode), 1);
    codec_i32(codec, FIELD(difficulty), 1);
    codec_i32(codec, FIELD(is_ghost_car_enabled), 1);
    codec_i32(codec, FIELD(has_obstacles), 1);
    codec_i32(codec, FIELD(unused_after_obstacles), 1);
    codec_i32(codec, FIELD(participant_cars), FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_i32(codec, FIELD(unused_after_cars), 1);
    codec_i32(codec, FIELD(player_cars), 2);
    codec_i32(codec, FIELD(participant_gearboxes), FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_i32(codec, FIELD(player2_gearbox), 1);
    codec_bytes(codec, FIELD(participant_names), FIELD_SIZE(participant_names));
    codec_bytes(codec, FIELD(player2_name), FIELD_SIZE(player2_name));
    codec_i32(codec, FIELD(track_index), 1);
    codec_i32(codec, FIELD(cd_track), 1);
    codec_i32(codec, FIELD(is_cd_music_enabled), 1);
    codec_i32(codec, FIELD(sfx_volume), 1);
    codec_i32(codec, FIELD(screen_size), 1);
    codec_i32(codec, FIELD(view_size_index), 1);
    codec_i32(codec, FIELD(resolution), 1);
    codec_i32(codec, FIELD(has_perspective_polygons), 1);
    codec_i32(codec, FIELD(has_skid_marks), 1);
    codec_i32(codec, FIELD(has_smoke), 1);
    codec_i32(codec, FIELD(unused_after_smoke), 2);
    codec_i32(codec, FIELD(player_controls), 2);
    codec_i32(codec, FIELD(player_auto_accelerate), 2);
    codec_i32(codec, FIELD(participant_order), FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_i32(codec, FIELD(participant_count), 1);
    codec_i32(codec, FIELD(unused_after_participant_count), 1);
    codec_i32(codec, FIELD(is_mip_mapping_enabled), 1);
    codec_i32(codec, FIELD(participant_controls), FT_SETTINGS_PARTICIPANT_COUNT_MAX);
    codec_bytes(codec, FIELD(key_bindings), FIELD_SIZE(key_bindings));
    codec_i32(codec, FIELD(unused_after_key_bindings), 2);
    codec_i32(codec, FIELD(network_mode), 1);
    codec_bytes(codec, FIELD(unused_texts), FIELD_SIZE(unused_texts));
    codec_bytes(codec, FIELD(unused_after_texts), FIELD_SIZE(unused_after_texts));
    for (track = 0; track < FT_SETTINGS_TRACK_COUNT; ++track) {
        size_t records = FIELD(track_records) + track * sizeof(FtSettingsTrackRecords);

        codec_records(codec, records + offsetof(FtSettingsTrackRecords, race));
        codec_records(codec, records + offsetof(FtSettingsTrackRecords, lap));
    }
    codec_i32(codec, FIELD(menu_option_values), FT_SETTINGS_MENU_OPTION_COUNT);
    codec_i32(codec, FIELD(unused_after_menu_values), 5);
    codec_i32(codec, FIELD(records_view_track), 1);
    codec_i32(codec, FIELD(records_view_kind), 1);
    codec_i32(codec, FIELD(unlocked_bonus_car_count), 1);
    codec_i32(codec, FIELD(is_last_bonus_car_unlocked), 1);
    codec_i32(codec, FIELD(cleared_on_menu_reset), 1);
    codec_i32(codec, FIELD(language), 1);
}

/**
 * @brief Écrit les réglages dans la disposition du fichier.
 * @param settings Réglages.
 * @param out FT_SETTINGS_FILE_SIZE octets.
 */
void ft_settings_encode(const FtSettings *settings, uint8_t *out)
{
    FtSettingsCodec codec;
    FtSettings copy = *settings;

    codec.file = out;
    codec.settings = (uint8_t *)&copy;
    codec.position = 0;
    codec.writing = 1;
    codec_settings(&codec);
}

/**
 * @brief Lit les réglages d'un fichier fun_win.btz chargé.
 * Comme le jeu d'origine, un fichier plus court ne remplace que ses premiers octets (le reste de
 * settings est gardé) ; au-delà de 1 431 octets, la suite est ignorée (l'original débordait).
 * @param data Octets du fichier.
 * @param size Taille du fichier.
 * @param settings Réglages mis à jour.
 */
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
    codec.file = image;
    codec.settings = (uint8_t *)settings;
    codec.position = 0;
    codec.writing = 0;
    codec_settings(&codec);
}

/**
 * @file asset_dump.c
 * @brief Outil de l'étape 8.4 : lit les fichiers du jeu avec les lecteurs de game/ et imprime une
 * empreinte de tout ce qui a été lu.
 *
 * Chaque valeur lue est ajoutée à l'empreinte sur 8 octets petit-boutistes, quelle que soit la
 * taille de son type ; les pointeurs sont ramenés à des rangs. Deux builds (32 et 64 bits, ou deux
 * systèmes) qui lisent les mêmes données impriment donc les mêmes lignes.
 *
 * Usage : ft_asset_dump <dossier du jeu> < liste des fichiers (chemins relatifs, un par ligne).
 * Origine : aucune (outil de la recomp).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "game/audio/sound_file.h"
#include "game/io/le_reader.h"
#include "game/race/ghost_file.h"
#include "game/settings/settings_file.h"
#include "game/ui/li_chunk.h"
#include "game/ui/lft_file.h"
#include "game/video/cdp_file.h"
#include "game/world/srf_file.h"
#include "game/world/tri_file.h"

/** Empreinte FNV-1a de 64 bits et nombre de valeurs. */
typedef struct Digest {
    uint64_t hash;
    uint64_t count;
} Digest;

/**
 * @brief Empreinte vide.
 * @param digest Empreinte préparée.
 */
static void digest_init(Digest *digest)
{
    digest->hash = 14695981039346656037ull;
    digest->count = 0;
}

/**
 * @brief Ajoute un octet à l'empreinte (FNV-1a).
 * @param digest Empreinte.
 * @param byte Octet.
 */
static void feed_byte(Digest *digest, uint8_t byte)
{
    digest->hash ^= byte;
    digest->hash *= 1099511628211ull;
}

/**
 * @brief Ajoute une valeur, toujours sur 8 octets.
 * @param digest Empreinte.
 * @param value Valeur.
 */
static void feed(Digest *digest, int64_t value)
{
    int shift;

    for (shift = 0; shift < 64; shift += 8) {
        feed_byte(digest, (uint8_t)((uint64_t)value >> shift));
    }
    ++digest->count;
}

/**
 * @brief Ajoute des octets un à un.
 * @param digest Empreinte.
 * @param bytes Octets.
 * @param count Nombre d'octets.
 */
static void feed_bytes(Digest *digest, const void *bytes, size_t count)
{
    size_t index;

    for (index = 0; index < count; ++index) {
        feed_byte(digest, ((const uint8_t *)bytes)[index]);
    }
    feed(digest, (int64_t)count);
}

/**
 * @brief Lit un fichier entier.
 * @param path Chemin du fichier.
 * @param size Reçoit sa taille.
 * @return Son contenu (à libérer par free), ou NULL.
 */
static uint8_t *load_file(const char *path, size_t *size)
{
    FILE *file = fopen(path, "rb");
    uint8_t *bytes;
    long length;

    if (file == NULL) {
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fseek(file, 0, SEEK_SET);
    bytes = (uint8_t *)malloc(length > 0 ? (size_t)length : 1);
    if (bytes != NULL && fread(bytes, 1, (size_t)length, file) != (size_t)length) {
        free(bytes);
        bytes = NULL;
    }
    fclose(file);
    *size = (size_t)length;
    return bytes;
}

/**
 * @brief Dit si un chemin finit par une extension, sans tenir compte de la casse.
 * @param path Chemin.
 * @param extension Extension, point compris.
 * @return 1 si oui, 0 sinon.
 */
static int has_extension(const char *path, const char *extension)
{
    size_t path_length = strlen(path);
    size_t extension_length = strlen(extension);
    size_t index;

    if (path_length < extension_length) {
        return 0;
    }
    for (index = 0; index < extension_length; ++index) {
        if (tolower((unsigned char)path[path_length - extension_length + index]) != extension[index]) {
            return 0;
        }
    }
    return 1;
}

/**
 * @brief Lit un fichier SRF (grille de collision du circuit) avec les lecteurs du jeu et ajoute ce qui est lu
 *        à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_srf(const uint8_t *bytes, size_t size, Digest *digest)
{
    FtSrfLevel level;
    int32_t index;
    size_t cell;

    if (!ft_srf_parse(bytes, size, &level)) {
        return "srf refusé";
    }
    feed(digest, level.view_width);
    feed(digest, level.view_height);
    feed(digest, level.cell_height);
    feed(digest, level.cell_width);
    feed(digest, level.column_count);
    feed(digest, level.row_count);
    feed(digest, level.bound_count);
    feed(digest, level.upper_list_count);
    feed(digest, level.lower_list_count);
    for (cell = 0; cell < (size_t)level.column_count * (size_t)level.row_count; ++cell) {
        const FtSpatialCell *item = &level.cells[cell];

        feed(digest, item->upper_count);
        feed(digest, item->lower_count);
        feed(digest, item->lower_items ? (int64_t)(item->lower_items - level.lower_list) : -1);
        feed(digest, item->upper_items ? (int64_t)(item->upper_items - level.upper_list) : -1);
    }
    for (index = 0; index < level.bound_count; ++index) {
        const FtSpatialBound *bound = &level.bounds[index];

        feed(digest, bound->base_position);
        feed(digest, bound->start_depth);
        feed(digest, bound->first_slope);
        feed(digest, bound->second_slope);
        feed(digest, bound->span);
        feed(digest, bound->triplet_index);
        feed(digest, level.owner_indices[index]);
    }
    for (index = 0; index < level.upper_list_count + level.lower_list_count; ++index) {
        feed(digest, (int64_t)(level.upper_list[index] - level.bounds));
    }
    ft_srf_release(&level);
    return "srf";
}

/**
 * @brief Lit un fichier de mots de 32 bits avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_words(uint8_t *bytes, size_t size, Digest *digest)
{
    size_t offset;

    ft_le_decode_words(bytes, size);
    for (offset = 0; offset + 4 <= size; offset += 4) {
        int32_t value;

        memcpy(&value, bytes + offset, sizeof(value));
        feed(digest, value);
    }
    return "mots";
}

/**
 * @brief Lit un fichier .TRI (bords de route) avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_tri(const uint8_t *bytes, size_t size, Digest *digest)
{
    int32_t row_count = (int32_t)((size - FT_TRI_FILE_HEADER_SIZE) / FT_TRI_FILE_ROW_SIZE);
    FtTrackTriangleRow *rows = (FtTrackTriangleRow *)malloc((size_t)row_count * sizeof(*rows) + 1);
    int32_t index;

    ft_tri_file_decode_rows(bytes, size, row_count, rows);
    for (index = 0; index < row_count; ++index) {
        feed(digest, rows[index].surface_code);
        feed(digest, rows[index].edge_a_vertex);
        feed(digest, rows[index].edge_b_vertex);
        feed(digest, rows[index].split_mode);
    }
    free(rows);
    return "tri";
}

/**
 * @brief Lit une police LFT avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_lft(const uint8_t *bytes, size_t size, Digest *digest)
{
    FtLftFile font;
    int glyph;

    if (ft_lft_file_parse(bytes, size, &font) != FT_LFT_FILE_OK) {
        return "lft refusé";
    }
    feed(digest, font.header_metric);
    feed(digest, font.default_glyph_width);
    feed(digest, font.glyph_height);
    for (glyph = 0; glyph < FT_LFT_FILE_GLYPH_COUNT; ++glyph) {
        feed(digest, font.glyph_offsets[glyph]);
        feed(digest, font.glyph_widths[glyph]);
    }
    feed_bytes(digest, font.pixels, size - (size_t)(font.pixels - bytes));
    return "lft";
}

/**
 * @brief Lit une vidéo CDP avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_cdp(const uint8_t *bytes, size_t size, Digest *digest)
{
    FtCdpFileInfo info;

    if (!ft_cdp_file_read_header(bytes, size, &info)) {
        return "cdp refusé";
    }
    feed(digest, info.frame_count);
    feed(digest, info.loop_mode);
    feed(digest, info.width);
    feed(digest, info.height);
    return "cdp";
}

/**
 * @brief Lit un fichier de réglages (fun_win.btz) avec les lecteurs du jeu et ajoute ce qui est lu à
 *        l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_settings(const uint8_t *bytes, size_t size, Digest *digest)
{
    FtSettings settings;
    uint8_t encoded[FT_SETTINGS_FILE_SIZE];

    memset(&settings, 0, sizeof(settings));
    ft_settings_decode(bytes, size, &settings);
    /* L'écriture parcourt les champs un par un : son résultat est la suite des valeurs lues. */
    ft_settings_encode(&settings, encoded);
    feed_bytes(digest, encoded, sizeof(encoded));
    return memcmp(encoded, bytes, size < sizeof(encoded) ? size : sizeof(encoded)) == 0 ? "réglages" :
                                                                                         "réglages différents";
}

/**
 * @brief Lit un fantôme .GST avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_ghost(const uint8_t *bytes, size_t size, Digest *digest)
{
    FtGhostFileHeader header;
    int16_t *frames;
    size_t index;

    if (size < FT_GHOST_FILE_SIZE) {
        return "fantôme court";
    }
    frames = (int16_t *)malloc((size_t)FT_GHOST_FILE_FRAME_COUNT * FT_GHOST_FILE_FRAME_VALUES * 2);
    ft_ghost_file_decode(bytes, &header, frames);
    feed(digest, header.car_index);
    feed(digest, header.track_index);
    feed(digest, header.time_cs);
    feed_bytes(digest, header.driver_name, strlen(header.driver_name));
    for (index = 0; index < (size_t)FT_GHOST_FILE_FRAME_COUNT * FT_GHOST_FILE_FRAME_VALUES; ++index) {
        feed(digest, frames[index]);
    }
    free(frames);
    return "fantôme";
}

/**
 * @brief Lit un fichier de blocs LI (séquences des menus) avec les lecteurs du jeu et ajoute ce qui est lu à
 *        l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_li_chunks(const uint8_t *bytes, size_t size, Digest *digest)
{
    const uint8_t *chunk = bytes;
    const uint8_t *end = bytes + size;

    while (chunk + FT_LI_CHUNK_HEADER_SIZE <= end && ft_li_chunk_tag(chunk) != 0x7878696Cu) {
        int32_t payload_size = ft_li_chunk_payload_size(chunk);
        const uint8_t *payload = ft_li_chunk_payload(chunk);
        int32_t offset;

        feed(digest, ft_li_chunk_tag(chunk));
        feed(digest, payload_size);
        if (payload_size < 0 || payload + payload_size > end) {
            return "script refusé";
        }
        /* Contenus : entiers de 16 bits (li01 à li03) ou octets de commande (li00). */
        if (ft_li_chunk_tag(chunk) == 0x3030696Cu) {
            feed_bytes(digest, payload, (size_t)payload_size);
        } else {
            for (offset = 0; offset + 2 <= payload_size; offset += 2) {
                feed(digest, ft_li_i16_at(payload + offset));
            }
        }
        chunk = ft_li_chunk_next(chunk);
    }
    return "script";
}

/**
 * @brief Lit un son GF1 (.PAT) avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_gf1(const uint8_t *bytes, size_t size, Digest *digest)
{
    FtSoundFileGf1 header;

    if (size < FT_SOUND_FILE_GF1_HEADER_SIZE) {
        return "pat court";
    }
    ft_sound_file_read_gf1(bytes, &header);
    feed_bytes(digest, header.signature, sizeof(header.signature));
    feed(digest, header.data_byte_count);
    feed(digest, header.loop_start_bytes);
    feed(digest, header.loop_end_bytes);
    feed(digest, header.sample_rate);
    feed(digest, header.modes);
    return "pat";
}

/**
 * @brief Lit un son XI avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_xi(const uint8_t *bytes, size_t size, Digest *digest)
{
    FtSoundFileXi header;

    if (size < FT_SOUND_FILE_XI_HEADER_OFFSET + FT_SOUND_FILE_XI_HEADER_SIZE) {
        return "xi court";
    }
    ft_sound_file_read_xi(bytes + FT_SOUND_FILE_XI_HEADER_OFFSET, &header);
    feed(digest, header.data_byte_count);
    feed(digest, header.loop_start_bytes);
    feed(digest, header.loop_length_bytes);
    feed(digest, header.sample_flags);
    return "xi";
}

/**
 * @brief Lit un son WAV avec les lecteurs du jeu et ajoute ce qui est lu à l'empreinte.
 * @param bytes Contenu du fichier.
 * @param size Taille du contenu.
 * @param digest Empreinte.
 * @return Le nom du format, ou la raison du refus.
 */
static const char *dump_wave(const uint8_t *bytes, size_t size, Digest *digest)
{
    size_t position = 12;

    if (size < 12 || ft_le_u32_at(bytes, 0) != FT_SOUND_FILE_RIFF_ID || ft_le_u32_at(bytes, 8) != FT_SOUND_FILE_WAVE_ID) {
        return "wav refusé";
    }
    while (position + 8 <= size) {
        uint32_t id = ft_le_u32_at(bytes, position);
        uint32_t chunk_size = ft_le_u32_at(bytes, position + 4);
        const uint8_t *payload = bytes + position + 8;
        size_t available = size - position - 8;

        feed(digest, id);
        feed(digest, chunk_size);
        if (id == FT_SOUND_FILE_FMT_ID && available >= FT_SOUND_FILE_WAVE_FORMAT_SIZE) {
            FtSoundFileWaveFormat format;

            ft_sound_file_read_wave_format(payload, &format);
            feed(digest, format.format_tag);
            feed(digest, format.channel_count);
            feed(digest, format.sample_rate);
            feed(digest, format.bits_per_sample);
        } else if (id == FT_SOUND_FILE_SMPL_ID) {
            FtSoundFileWaveLoop loop;
            size_t read = chunk_size < FT_SOUND_FILE_WAVE_SAMPLER_SIZE ? chunk_size : FT_SOUND_FILE_WAVE_SAMPLER_SIZE;

            ft_sound_file_read_wave_loop(payload, read < available ? read : available, &loop);
            feed(digest, loop.loop_count);
            feed(digest, loop.loop_start);
            feed(digest, loop.loop_end);
        }
        position += 8 + (size_t)chunk_size + (chunk_size & 1);
    }
    return "wav";
}

/**
 * @brief Lit chaque fichier de la liste donnée sur l'entrée et imprime son format et son empreinte.
 * @param argc Nombre d'arguments (2).
 * @param argv Arguments : le dossier du jeu.
 * @return 0, ou 2 pour un usage incorrect.
 */
int main(int argc, char **argv)
{
    char line[1024];
    char path[2048];

    if (argc != 2) {
        fprintf(stderr, "usage : ft_asset_dump <dossier du jeu> < liste des fichiers\n");
        return 2;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strcspn(line, "\r\n");
        uint8_t *bytes;
        size_t size = 0;
        Digest digest;
        const char *kind = NULL;

        line[length] = 0;
        /* Une console PowerShell réglée en UTF-8 préfixe la liste d'une marque d'ordre (BOM). */
        if (length >= 3 && memcmp(line, "\xEF\xBB\xBF", 3) == 0) {
            memmove(line, line + 3, length - 2);
            length -= 3;
        }
        if (length == 0) {
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", argv[1], line);
        bytes = load_file(path, &size);
        if (bytes == NULL) {
            printf("%s illisible\n", line);
            continue;
        }
        digest_init(&digest);
        if (has_extension(line, ".srf")) kind = dump_srf(bytes, size, &digest);
        else if (has_extension(line, ".msh") || has_extension(line, ".pos") || has_extension(line, ".plc") ||
                 has_extension(line, ".psq")) kind = dump_words(bytes, size, &digest);
        else if (has_extension(line, ".tri")) kind = dump_tri(bytes, size, &digest);
        else if (has_extension(line, ".lft")) kind = dump_lft(bytes, size, &digest);
        else if (has_extension(line, ".cdp")) kind = dump_cdp(bytes, size, &digest);
        else if (has_extension(line, ".btz")) kind = dump_settings(bytes, size, &digest);
        else if (has_extension(line, ".gst")) kind = dump_ghost(bytes, size, &digest);
        else if (has_extension(line, ".pfm")) kind = dump_li_chunks(bytes, size, &digest);
        else if (has_extension(line, ".pat")) kind = dump_gf1(bytes, size, &digest);
        else if (has_extension(line, ".xi")) kind = dump_xi(bytes, size, &digest);
        else if (has_extension(line, ".wav")) kind = dump_wave(bytes, size, &digest);
        if (kind != NULL) {
            printf("%s %s %llu valeurs %016llx\n", line, kind, (unsigned long long)digest.count,
                   (unsigned long long)digest.hash);
        }
        free(bytes);
    }
    return 0;
}

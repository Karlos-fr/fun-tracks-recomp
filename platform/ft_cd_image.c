/**
 * @file ft_cd_image.c
 * @brief Image du CD du jeu, lue seule (voir ft_cd_image.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/EDITIONS_PLAN.md, brique 1).
 *
 * Une image est un fichier de secteurs : 2048 octets utiles par secteur dans un `.iso` (Mode 1/2048),
 * ou des secteurs bruts de 2352 octets dans un `.bin` (Mode 1 : données à +16 ; Mode 2 forme 1 : à
 * +24). Une feuille `.cue` désigne le fichier et le mode de la piste de données ; sans feuille, le
 * mode se lit dans l'en-tête du premier secteur. Le volume ISO 9660 commence au secteur 16 (descripteur
 * principal) ; ses dossiers sont des suites d'entrées qui ne chevauchent pas deux secteurs.
 */
#include "platform/ft_cd_image.h"

#include <SDL3/SDL.h>

/** Octets utiles d'un secteur, et taille d'un secteur brut. */
#define DATA_BYTES 2048u
#define RAW_SECTOR_BYTES 2352u
/** Secteur du descripteur principal du volume. */
#define PRIMARY_DESCRIPTOR_SECTOR 16u
/** Longueur la plus grande d'un chemin. */
#define PATH_CAPACITY 1024

/** L'image ouverte. */
typedef struct CdImage {
    SDL_IOStream *stream;  /**< Fichier des secteurs (.iso ou .bin), NULL sans image. */
    uint32_t sector_bytes; /**< 2048 ou 2352. */
    uint32_t data_offset;  /**< Début des 2048 octets utiles dans un secteur : 0, 16 ou 24. */
    uint64_t track_start;  /**< Octet du premier secteur de la piste de données. */
    uint32_t root_extent;  /**< Premier secteur du dossier racine. */
    uint32_t root_size;    /**< Taille du dossier racine. */
} CdImage;

static CdImage s_image;

/** Plus grand numéro de piste noté dans une feuille. */
#define MAX_TRACKS 99
/** Pistes audio de la feuille ouverte, indice = numéro de piste. */
static FtCdAudioTrack s_audio_tracks[MAX_TRACKS + 1];
/** true : la piste de ce numéro est audio. */
static bool s_has_audio_track[MAX_TRACKS + 1];
/** Lectures de l'image : le fil des textures HD et le fil principal peuvent lire en même temps. */
static SDL_Mutex *s_lock;

/**
 * @brief Entier de 32 bits petit-boutiste.
 * @param bytes Octets.
 * @return La valeur.
 */
static uint32_t read_le32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) | ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

/**
 * @brief Lit les 2048 octets utiles d'un secteur.
 * @param sector Numéro du secteur dans la piste de données.
 * @param destination Reçoit 2048 octets.
 * @return true si le secteur est lu en entier.
 */
static bool read_sector(uint32_t sector, uint8_t *destination)
{
    Sint64 offset = (Sint64)(s_image.track_start + (uint64_t)sector * s_image.sector_bytes + s_image.data_offset);

    return SDL_SeekIO(s_image.stream, offset, SDL_IO_SEEK_SET) == offset &&
           SDL_ReadIO(s_image.stream, destination, DATA_BYTES) == DATA_BYTES;
}

/**
 * @brief Compare un nom ISO 9660 (« NOM.EXT;1 », ou « NOM.;1 » sans extension) à un nom cherché, sans
 *        la casse.
 * @param name Nom de l'entrée.
 * @param length Sa longueur.
 * @param wanted Nom cherché (terminé par zéro).
 * @return true si les noms désignent le même fichier.
 */
static bool same_name(const uint8_t *name, size_t length, const char *wanted)
{
    size_t index;

    for (index = 0; index < length; ++index) {
        if (name[index] == ';') {
            length = index;
            break;
        }
    }
    if (length > 0 && name[length - 1] == '.') {
        --length;
    }
    if (SDL_strlen(wanted) != length) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        if (SDL_tolower(name[index]) != SDL_tolower((unsigned char)wanted[index])) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Cherche une entrée dans un dossier du volume.
 * @param extent Premier secteur du dossier.
 * @param size Taille du dossier.
 * @param wanted Nom cherché.
 * @param entry_extent Reçoit le premier secteur de l'entrée.
 * @param entry_size Reçoit sa taille.
 * @param is_directory Reçoit true pour un dossier.
 * @return true si l'entrée existe.
 */
static bool find_entry(uint32_t extent, uint32_t size, const char *wanted, uint32_t *entry_extent,
                       uint32_t *entry_size, bool *is_directory)
{
    uint8_t sector[DATA_BYTES];
    uint32_t sector_index;
    uint32_t sector_count = (size + DATA_BYTES - 1) / DATA_BYTES;

    for (sector_index = 0; sector_index < sector_count; ++sector_index) {
        uint32_t offset = 0;

        if (!read_sector(extent + sector_index, sector)) {
            return false;
        }
        while (offset + 34 <= DATA_BYTES) {
            uint32_t record_length = sector[offset];
            uint32_t name_length;

            if (record_length < 34 || offset + record_length > DATA_BYTES) {
                break; /* Fin des entrées de ce secteur. */
            }
            name_length = sector[offset + 32];
            if (33 + name_length <= record_length && same_name(sector + offset + 33, name_length, wanted)) {
                *entry_extent = read_le32(sector + offset + 2);
                *entry_size = read_le32(sector + offset + 10);
                *is_directory = (sector[offset + 25] & 2u) != 0;
                return true;
            }
            offset += record_length;
        }
    }
    return false;
}

/**
 * @brief Cherche une entrée du volume (fichier ou dossier) par son chemin ; un chemin vide est le
 *        dossier racine.
 * @param game_path Chemin du jeu.
 * @param extent Reçoit son premier secteur.
 * @param size Reçoit sa taille.
 * @param is_directory_out Reçoit true pour un dossier.
 * @return true si l'entrée existe.
 */
static bool locate_entry(const char *game_path, uint32_t *extent, uint32_t *size, bool *is_directory_out)
{
    char element[256];
    uint32_t current_extent = s_image.root_extent;
    uint32_t current_size = s_image.root_size;
    bool is_directory = true;
    const char *cursor = game_path;

    if (s_image.stream == NULL) {
        return false;
    }
    while (*cursor != '\0') {
        size_t length = 0;

        while (*cursor == '\\' || *cursor == '/') {
            ++cursor;
        }
        while (cursor[length] != '\0' && cursor[length] != '\\' && cursor[length] != '/') {
            ++length;
        }
        if (length == 0) {
            break;
        }
        if (!is_directory || length >= sizeof(element)) {
            return false;
        }
        SDL_memcpy(element, cursor, length);
        element[length] = '\0';
        cursor += length;
        if (SDL_strcmp(element, ".") == 0) {
            continue;
        }
        if (!find_entry(current_extent, current_size, element, &current_extent, &current_size, &is_directory)) {
            return false;
        }
    }
    *extent = current_extent;
    *size = current_size;
    *is_directory_out = is_directory;
    return true;
}

/**
 * @brief Cherche un fichier du volume par son chemin.
 * @param game_path Chemin du jeu.
 * @param extent Reçoit son premier secteur.
 * @param size Reçoit sa taille.
 * @return true pour un fichier (pas un dossier) existant.
 */
static bool locate(const char *game_path, uint32_t *extent, uint32_t *size)
{
    bool is_directory;

    return locate_entry(game_path, extent, size, &is_directory) && !is_directory;
}

/**
 * @brief Ouvre le fichier des secteurs et vérifie le volume.
 * @param data_path Chemin réel du `.iso` ou du `.bin`.
 * @param sector_bytes 2048 ou 2352 ; 0 : à lire dans le premier secteur.
 * @param data_offset Début des octets utiles d'un secteur brut (16 ou 24).
 * @param track_start Octet du premier secteur de la piste de données.
 * @return true si le volume ISO 9660 est lisible.
 */
static bool open_data(const char *data_path, uint32_t sector_bytes, uint32_t data_offset, uint64_t track_start)
{
    static const uint8_t k_sync[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };
    uint8_t descriptor[DATA_BYTES];

    s_image.stream = SDL_IOFromFile(data_path, "rb");
    if (s_image.stream == NULL) {
        return false;
    }
    s_image.track_start = track_start;
    if (sector_bytes == 0) {
        uint8_t header[16];

        sector_bytes = DATA_BYTES;
        data_offset = 0;
        if (SDL_SeekIO(s_image.stream, (Sint64)track_start, SDL_IO_SEEK_SET) == (Sint64)track_start &&
            SDL_ReadIO(s_image.stream, header, sizeof(header)) == sizeof(header) &&
            SDL_memcmp(header, k_sync, sizeof(k_sync)) == 0) {
            sector_bytes = RAW_SECTOR_BYTES;
            data_offset = header[15] == 2 ? 24u : 16u;
        }
    }
    s_image.sector_bytes = sector_bytes;
    s_image.data_offset = sector_bytes == DATA_BYTES ? 0 : data_offset;
    if (!read_sector(PRIMARY_DESCRIPTOR_SECTOR, descriptor) || descriptor[0] != 1 ||
        SDL_memcmp(descriptor + 1, "CD001", 5) != 0) {
        ft_cd_image_close();
        return false;
    }
    s_image.root_extent = read_le32(descriptor + 156 + 2);
    s_image.root_size = read_le32(descriptor + 156 + 10);
    return true;
}

/**
 * @brief Ouvre l'image d'une feuille `.cue` : le fichier et le mode de sa première piste de données.
 * @param cue_path Chemin réel de la feuille.
 * @return true si la piste de données contient un volume ISO 9660.
 */
static bool open_cue(const char *cue_path)
{
    size_t size = 0;
    char *text = (char *)SDL_LoadFile(cue_path, &size);
    char directory[PATH_CAPACITY];
    char current_file[PATH_CAPACITY] = "";
    char data_file[PATH_CAPACITY] = "";
    uint32_t sector_bytes = 0;
    uint32_t data_offset = 16;
    uint64_t start_frames = 0;
    bool is_data_track = false;
    bool is_binary_file = true;
    int audio_number = 0;
    int previous_raw = 0;
    char *line;
    char *separator;
    bool result;

    if (text == NULL) {
        return false;
    }
    SDL_strlcpy(directory, cue_path, sizeof(directory));
    separator = SDL_strrchr(directory, '/');
    if (SDL_strrchr(directory, '\\') > separator) {
        separator = SDL_strrchr(directory, '\\');
    }
    if (separator != NULL) {
        separator[1] = '\0';
    } else {
        directory[0] = '\0';
    }
    SDL_zeroa(s_audio_tracks);
    SDL_zeroa(s_has_audio_track);
    for (line = text; line != NULL && *line != '\0';) {
        char *next = SDL_strchr(line, '\n');
        char *cursor = line;

        if (next != NULL) {
            *next++ = '\0';
        }
        while (*cursor == ' ' || *cursor == '\t') {
            ++cursor;
        }
        if (SDL_strncasecmp(cursor, "FILE", 4) == 0) {
            char *open_quote = SDL_strchr(cursor, '"');
            char *close_quote = open_quote != NULL ? SDL_strchr(open_quote + 1, '"') : NULL;

            if (open_quote != NULL && close_quote != NULL) {
                char *slash;

                *close_quote = '\0';
                SDL_snprintf(current_file, sizeof(current_file), "%s%s", directory, open_quote + 1);
                for (slash = current_file; *slash != '\0'; ++slash) {
                    if (*slash == '\\') {
                        *slash = '/';
                    }
                }
                /* « BINARY » : secteurs bruts ; « WAVE », « MP3 »... : fichier son à part. */
                is_binary_file = SDL_strstr(close_quote + 1, "BINARY") != NULL;
            }
            previous_raw = 0;
        } else if (SDL_strncasecmp(cursor, "TRACK", 5) == 0) {
            int number = SDL_atoi(cursor + 5);

            is_data_track = SDL_strstr(cursor, "MODE") != NULL;
            audio_number = !is_data_track && SDL_strstr(cursor, "AUDIO") != NULL && number > 0 && number <= MAX_TRACKS
                               ? number
                               : 0;
            if (is_data_track && data_file[0] == '\0') {
                sector_bytes = SDL_strstr(cursor, "/2048") != NULL ? DATA_BYTES : RAW_SECTOR_BYTES;
                data_offset = SDL_strstr(cursor, "MODE2") != NULL ? 24u : 16u;
                SDL_strlcpy(data_file, current_file, sizeof(data_file));
            } else {
                is_data_track = false;
            }
            if (audio_number > 0) {
                FtCdAudioTrack *track = &s_audio_tracks[audio_number];

                SDL_zerop(track);
                SDL_strlcpy(track->path, current_file, sizeof(track->path));
                track->is_raw = is_binary_file;
                s_has_audio_track[audio_number] = true;
            }
        } else if (SDL_strncasecmp(cursor, "INDEX 01", 8) == 0) {
            unsigned minutes = 0;
            unsigned seconds = 0;
            unsigned frames = 0;
            uint64_t position;

            if (SDL_sscanf(cursor + 8, " %u:%u:%u", &minutes, &seconds, &frames) == 3) {
                position = ((uint64_t)minutes * 60u + seconds) * 75u + frames;
                if (is_data_track) {
                    start_frames = position;
                }
                /* La piste audio précédente du même fichier s'arrête où celle-ci commence. */
                if (previous_raw > 0 && SDL_strcmp(s_audio_tracks[previous_raw].path, current_file) == 0) {
                    s_audio_tracks[previous_raw].bytes = position * RAW_SECTOR_BYTES - s_audio_tracks[previous_raw].offset;
                }
                previous_raw = 0;
                if (audio_number > 0) {
                    s_audio_tracks[audio_number].offset = position * RAW_SECTOR_BYTES;
                    previous_raw = s_audio_tracks[audio_number].is_raw ? audio_number : 0;
                }
            }
        }
        line = next;
    }
    SDL_free(text);
    if (data_file[0] == '\0') {
        return false;
    }
    result = open_data(data_file, sector_bytes, data_offset, start_frames * sector_bytes);
    return result;
}

/**
 * @brief Dit si un nom finit par une extension, sans la casse.
 * @param name Nom.
 * @param extension Extension, point compris.
 * @return true si le nom finit ainsi.
 */
static bool has_extension(const char *name, const char *extension)
{
    size_t name_length = SDL_strlen(name);
    size_t extension_length = SDL_strlen(extension);

    return name_length > extension_length && SDL_strcasecmp(name + name_length - extension_length, extension) == 0;
}

/** @brief Ouvre une image précise (voir ft_cd_image.h). */
bool ft_cd_image_open(const char *path)
{
    bool is_open;

    if (s_lock == NULL) {
        s_lock = SDL_CreateMutex();
    }
    ft_cd_image_close();
    SDL_LockMutex(s_lock);
    is_open = has_extension(path, ".cue") || has_extension(path, ".ins") ? open_cue(path) : open_data(path, 0, 16, 0);
    SDL_UnlockMutex(s_lock);
    if (is_open) {
        SDL_Log("image du CD : %s", path);
    }
    return is_open;
}

/** Images trouvées dans un dossier, par ordre de préférence (ft_cd_image_open_in). */
typedef struct ImageSearch {
    char ins[PATH_CAPACITY]; /**< game.ins (GOG, Steam). */
    char cue[PATH_CAPACITY]; /**< Première feuille .cue. */
    char iso[PATH_CAPACITY]; /**< Premier .iso. */
} ImageSearch;

/**
 * @brief Note une image candidate d'un dossier (rappel de SDL_EnumerateDirectory).
 * @param user_data Recherche (ImageSearch).
 * @param directory Dossier listé (finit par un séparateur).
 * @param name Nom de l'entrée.
 * @return SDL_ENUM_CONTINUE.
 */
static SDL_EnumerationResult SDLCALL note_image(void *user_data, const char *directory, const char *name)
{
    ImageSearch *search = (ImageSearch *)user_data;
    char *slot = NULL;

    if (SDL_strcasecmp(name, "game.ins") == 0) {
        slot = search->ins;
    } else if (has_extension(name, ".cue")) {
        slot = search->cue;
    } else if (has_extension(name, ".iso")) {
        slot = search->iso;
    }
    if (slot != NULL && slot[0] == '\0') {
        SDL_snprintf(slot, PATH_CAPACITY, "%s%s", directory, name);
    }
    return SDL_ENUM_CONTINUE;
}

/** @brief Cherche et ouvre l'image du CD d'un dossier (voir ft_cd_image.h). */
bool ft_cd_image_open_in(const char *directory)
{
    ImageSearch search;

    SDL_zero(search);
    if (!SDL_EnumerateDirectory(directory[0] != '\0' ? directory : ".", note_image, &search)) {
        return false;
    }
    return (search.ins[0] != '\0' && ft_cd_image_open(search.ins)) ||
           (search.cue[0] != '\0' && ft_cd_image_open(search.cue)) ||
           (search.iso[0] != '\0' && ft_cd_image_open(search.iso));
}

/** @brief Ferme l'image ouverte (voir ft_cd_image.h). */
void ft_cd_image_close(void)
{
    if (s_image.stream != NULL) {
        SDL_CloseIO(s_image.stream);
    }
    SDL_zero(s_image);
    SDL_zeroa(s_has_audio_track);
}

/** @brief Piste audio de la feuille de l'image (voir ft_cd_image.h). */
bool ft_cd_image_audio_track(int number, FtCdAudioTrack *track)
{
    if (s_image.stream == NULL || number < 1 || number > MAX_TRACKS || !s_has_audio_track[number]) {
        return false;
    }
    *track = s_audio_tracks[number];
    return true;
}

/** @brief Dit si une image est ouverte (voir ft_cd_image.h). */
bool ft_cd_image_is_open(void)
{
    return s_image.stream != NULL;
}

/** @brief Cherche un fichier dans l'image (voir ft_cd_image.h). */
bool ft_cd_image_find(const char *game_path, uint32_t *size)
{
    uint32_t extent;
    uint32_t file_size;
    bool is_found;

    if (s_lock == NULL || s_image.stream == NULL) {
        return false;
    }
    SDL_LockMutex(s_lock);
    is_found = locate(game_path, &extent, &file_size);
    SDL_UnlockMutex(s_lock);
    if (is_found && size != NULL) {
        *size = file_size;
    }
    return is_found;
}

/** @brief Lit un fichier entier de l'image (voir ft_cd_image.h). */
void *ft_cd_image_load(const char *game_path, size_t *size)
{
    uint8_t sector[DATA_BYTES];
    uint32_t extent;
    uint32_t file_size;
    uint32_t copied = 0;
    uint8_t *contents = NULL;

    if (s_lock == NULL || s_image.stream == NULL) {
        return NULL;
    }
    SDL_LockMutex(s_lock);
    if (locate(game_path, &extent, &file_size)) {
        contents = (uint8_t *)SDL_malloc(file_size > 0 ? file_size : 1);
        while (contents != NULL && copied < file_size) {
            uint32_t part = file_size - copied < DATA_BYTES ? file_size - copied : DATA_BYTES;

            if (!read_sector(extent + copied / DATA_BYTES, sector)) {
                SDL_free(contents);
                contents = NULL;
                break;
            }
            SDL_memcpy(contents + copied, sector, part);
            copied += part;
        }
    }
    SDL_UnlockMutex(s_lock);
    if (contents != NULL && size != NULL) {
        *size = file_size;
    }
    return contents;
}

/** @brief Liste les fichiers ou les sous-dossiers d'un dossier de l'image (voir ft_cd_image.h). */
bool ft_cd_image_list(const char *game_directory, bool directories, FtCdImageListFn callback, void *context)
{
    uint8_t sector[DATA_BYTES];
    uint32_t extent;
    uint32_t size;
    uint32_t sector_index;
    uint32_t sector_count;
    bool is_directory = false;
    bool is_continuing = true;
    bool is_read = true;

    if (s_lock == NULL || s_image.stream == NULL) {
        return false;
    }
    SDL_LockMutex(s_lock);
    if (!locate_entry(game_directory, &extent, &size, &is_directory) || !is_directory) {
        SDL_UnlockMutex(s_lock);
        return false;
    }
    sector_count = (size + DATA_BYTES - 1) / DATA_BYTES;
    for (sector_index = 0; sector_index < sector_count && is_continuing; ++sector_index) {
        uint32_t offset = 0;

        if (!read_sector(extent + sector_index, sector)) {
            is_read = false;
            break;
        }
        while (offset + 34 <= DATA_BYTES && is_continuing) {
            uint32_t record_length = sector[offset];
            uint32_t name_length;
            char name[256];
            size_t length;

            if (record_length < 34 || offset + record_length > DATA_BYTES) {
                break; /* Fin des entrées de ce secteur. */
            }
            name_length = sector[offset + 32];
            /* Entrées « . » et « .. » du dossier : un seul octet, 0 ou 1. */
            if (33 + name_length <= record_length &&
                !(name_length == 1 && sector[offset + 33] <= 1u) &&
                ((sector[offset + 25] & 2u) != 0) == directories) {
                for (length = 0; length < name_length && sector[offset + 33 + length] != ';'; ++length) {
                    name[length] = (char)sector[offset + 33 + length];
                }
                if (length > 0 && name[length - 1] == '.') {
                    --length;
                }
                name[length] = '\0';
                if (length > 0) {
                    is_continuing = callback(name, context);
                }
            }
            offset += record_length;
        }
    }
    SDL_UnlockMutex(s_lock);
    return is_read;
}

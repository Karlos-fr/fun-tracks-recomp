/**
 * @file ft_harness.c
 * @brief Harnais de comparaison intégré au jeu (voir ft_harness.h et tests/harness/README.md).
 *
 * Le format du scénario, la table des touches, la durée du tick et le format des lignes de trace
 * sont ceux de tests/harness/harness_script.py : les deux doivent rester égaux.
 */
#include "tests/harness/ft_harness.h"
#include "platform/ft_input.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** Durée d'un tick : 28 ms donnent 1,008 unité d'horloge du jeu (1/36 s), une avance par image. */
#define FT_HARNESS_TICK_MILLISECONDS 28
#define FT_HARNESS_KEY_EVENT_COUNT_MAX 4096
#define FT_HARNESS_IMAGE_TICK_COUNT_MAX 1024
#define FT_HARNESS_PAD_EVENT_COUNT_MAX 4096
#define FT_HARNESS_PATH_LENGTH_MAX 1024
#define FT_HARNESS_PALETTE_SIZE 768
#define FT_HARNESS_FRAME_WIDTH_MAX 2048
#define FT_HARNESS_TRACE_HEADER "# fun-tracks-harness 1"

/** Touche du scénario. */
typedef struct FtHarnessKeyEvent {
    long tick;
    uint8_t key_code;
    bool is_pressed;
} FtHarnessKeyEvent;

/** Nom d'une touche du scénario et son code (FtKey, codes DirectInput DIK_*). */
typedef struct FtHarnessKeyName {
    const char *name;
    uint8_t key_code;
} FtHarnessKeyName;

static const FtHarnessKeyName s_key_names[] = {
    {"ESCAPE", FT_KEY_ESCAPE}, {"1", FT_KEY_1}, {"2", FT_KEY_2}, {"3", FT_KEY_3}, {"4", FT_KEY_4},
    {"5", FT_KEY_5}, {"6", FT_KEY_6}, {"7", FT_KEY_7}, {"8", FT_KEY_8}, {"9", FT_KEY_9},
    {"0", FT_KEY_0}, {"BACKSPACE", FT_KEY_BACKSPACE}, {"TAB", FT_KEY_TAB}, {"Q", FT_KEY_Q},
    {"W", FT_KEY_W}, {"E", FT_KEY_E}, {"R", FT_KEY_R}, {"T", FT_KEY_T}, {"Y", FT_KEY_Y},
    {"U", FT_KEY_U}, {"I", FT_KEY_I}, {"O", FT_KEY_O}, {"P", FT_KEY_P}, {"RETURN", FT_KEY_RETURN},
    {"LCONTROL", FT_KEY_LCTRL}, {"A", FT_KEY_A}, {"S", FT_KEY_S}, {"D", FT_KEY_D}, {"F", FT_KEY_F},
    {"G", FT_KEY_G}, {"H", FT_KEY_H}, {"J", FT_KEY_J}, {"K", FT_KEY_K}, {"L", FT_KEY_L},
    {"LSHIFT", FT_KEY_LSHIFT}, {"Z", FT_KEY_Z}, {"X", FT_KEY_X}, {"C", FT_KEY_C}, {"V", FT_KEY_V},
    {"B", FT_KEY_B}, {"N", FT_KEY_N}, {"M", FT_KEY_M}, {"RSHIFT", FT_KEY_RSHIFT},
    {"SPACE", FT_KEY_SPACE}, {"F1", FT_KEY_F1}, {"F2", FT_KEY_F2}, {"F3", FT_KEY_F3},
    {"F4", FT_KEY_F4}, {"F5", FT_KEY_F5}, {"F6", FT_KEY_F6}, {"F7", FT_KEY_F7}, {"F8", FT_KEY_F8},
    {"F9", FT_KEY_F9}, {"F10", FT_KEY_F10}, {"UP", FT_KEY_UP}, {"LEFT", FT_KEY_LEFT},
    {"RIGHT", FT_KEY_RIGHT}, {"DOWN", FT_KEY_DOWN}, {"KP_PLUS", FT_KEY_KP_PLUS},
};

static bool s_is_initialized;
static bool s_is_active;
/** Commande « autopilot » du scénario : la voiture du joueur conduite par l'IA du jeu. */
static bool s_is_autopilot;
/** Commande « unlock » du scénario : circuits et voitures bonus ouverts, comme après les victoires. */
static bool s_is_unlocked;
/** Nombre de joueurs du poste (commande « players »), 0 : non imposé. */
static int s_player_count;
/** Commande « language » du scénario : langue imposée au jeu ; « fr » par défaut, langue de la
 *  version dont les références ont été faites. */
static char s_language_code[8] = "fr";
/** Commandes « option » du scénario : réglages du rendu (clé, valeur), appliqués au démarrage. */
static char s_option_keys[FT_HARNESS_OPTION_COUNT_MAX][32];
static char s_option_values[FT_HARNESS_OPTION_COUNT_MAX][32];
static int s_option_count;
/** Commandes « host » et « join » du scénario : session réseau à ouvrir (FtHarnessNetSession), adresse
 *  de l'hôte et nom du joueur. */
static FtHarnessNetSession s_net_session;
/** Commandes « net_delay » et « net_loss » : simulateur de liaison (retard en ms, pertes en %). */
static int s_net_delay_ms;
static int s_net_loss_percent;
static char s_net_address[128];
static char s_net_name[32];
static char s_output_directory[FT_HARNESS_PATH_LENGTH_MAX];
static FtHarnessKeyEvent s_key_events[FT_HARNESS_KEY_EVENT_COUNT_MAX];
static size_t s_key_event_count;
static size_t s_next_key_event;
/** Commande de manette simulée du scénario (« pad »). */
typedef struct FtHarnessPadEvent {
    long tick;        /**< Tick où elle s'applique. */
    int gamepad;      /**< Rang de la manette simulée. */
    char control[24]; /**< Commande (« button:A », « axis:LEFTX- »). */
    float value;      /**< Valeur, de 0 à 1. */
} FtHarnessPadEvent;
static FtHarnessPadEvent s_pad_events[FT_HARNESS_PAD_EVENT_COUNT_MAX];
static size_t s_pad_event_count;
static size_t s_next_pad_event;
static long s_image_ticks[FT_HARNESS_IMAGE_TICK_COUNT_MAX];
static size_t s_image_tick_count;
static size_t s_next_image_tick;
/** Vrai si l'image copiée en dernier est une image demandée par le scénario (commande « image »). */
static bool s_is_image_frame;
static long s_end_tick;
static long s_tick = -1;
static long s_frame;
static uint32_t s_key_sequence;
static uint8_t s_palette[FT_HARNESS_PALETTE_SIZE];
static FILE *s_trace;
static uint32_t s_crc_table[256];
static uint8_t s_color_row[FT_HARNESS_FRAME_WIDTH_MAX];

/**
 * @brief Arrêt sur une erreur du harnais : le message va sur la sortie d'erreur et dans la trace.
 * @param message Message.
 * @param detail Précision ajoutée au message.
 */
static void fail(const char *message, const char *detail)
{
    fprintf(stderr, "harnais : %s %s\n", message, detail);
    if (s_trace != NULL) {
        fprintf(s_trace, "# erreur : %s %s\n", message, detail);
        fclose(s_trace);
    }
    _Exit(2);
}

/**
 * @brief Prépare la table du CRC-32 (polynôme de zlib).
 */
static void build_crc_table(void)
{
    for (uint32_t index = 0; index < 256; ++index) {
        uint32_t crc = index;
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc & 1u) != 0 ? (crc >> 1) ^ 0xEDB88320u : crc >> 1;
        }
        s_crc_table[index] = crc;
    }
}

/**
 * @brief CRC-32 (polynôme de zlib), comme zlib.crc32 côté Python.
 * @param crc CRC précédent.
 * @param bytes Octets.
 * @param size Nombre d'octets.
 * @return Le CRC.
 */
static uint32_t update_crc(uint32_t crc, const uint8_t *bytes, size_t size)
{
    crc = ~crc;
    for (size_t index = 0; index < size; ++index) {
        crc = s_crc_table[(crc ^ bytes[index]) & 0xFFu] ^ (crc >> 8);
    }
    return ~crc;
}

/**
 * @brief Code d'une touche du scénario d'après son nom.
 * @param name Nom de la touche (« ESCAPE », « UP »...).
 * @param key_code Reçoit son code (FtKey).
 * @return true si le nom est connu.
 */
static bool find_key_code(const char *name, uint8_t *key_code)
{
    for (size_t index = 0; index < sizeof(s_key_names) / sizeof(s_key_names[0]); ++index) {
        if (strcmp(s_key_names[index].name, name) == 0) {
            *key_code = s_key_names[index].key_code;
            return true;
        }
    }
    return false;
}

/**
 * @brief Insère une touche en gardant l'ordre des ticks (ordre du fichier à tick égal).
 * @param tick Tick de l'événement.
 * @param key_code Touche (FtKey).
 * @param is_pressed true pour un appui.
 */
static void add_key_event(long tick, uint8_t key_code, bool is_pressed)
{
    size_t position = s_key_event_count;
    if (s_key_event_count == FT_HARNESS_KEY_EVENT_COUNT_MAX) {
        fail("trop de touches dans le scénario", "");
    }
    while (position > 0 && s_key_events[position - 1].tick > tick) {
        s_key_events[position] = s_key_events[position - 1];
        --position;
    }
    s_key_events[position] = (FtHarnessKeyEvent){tick, key_code, is_pressed};
    ++s_key_event_count;
}

/**
 * @brief Insère une commande de manette en gardant l'ordre des ticks (ordre du fichier à tick égal).
 * @param tick Tick de l'événement.
 * @param gamepad Rang de la manette simulée.
 * @param control Commande (« button:A », « axis:LEFTX- »).
 * @param value Valeur, de 0 à 1.
 */
static void add_pad_event(long tick, int gamepad, const char *control, float value)
{
    size_t position = s_pad_event_count;

    if (s_pad_event_count == FT_HARNESS_PAD_EVENT_COUNT_MAX) {
        fail("trop de commandes de manette dans le scénario", "");
    }
    while (position > 0 && s_pad_events[position - 1].tick > tick) {
        s_pad_events[position] = s_pad_events[position - 1];
        --position;
    }
    s_pad_events[position].tick = tick;
    s_pad_events[position].gamepad = gamepad;
    snprintf(s_pad_events[position].control, sizeof(s_pad_events[position].control), "%s", control);
    s_pad_events[position].value = value;
    ++s_pad_event_count;
}

/**
 * @brief Ordre de deux ticks (rappel de qsort).
 * @param left Premier tick (long *).
 * @param right Second tick (long *).
 * @return Négatif, nul ou positif selon l'ordre.
 */
static int compare_ticks(const void *left, const void *right)
{
    long a = *(const long *)left;
    long b = *(const long *)right;
    return (a > b) - (a < b);
}

/**
 * @brief Lit le scénario : réglages, touches, commandes de manette, images à capturer et fin.
 * @param path Chemin du fichier du scénario.
 */
static void load_scenario(const char *path)
{
    FILE *file = fopen(path, "r");
    char line[256];
    bool has_end = false;

    if (file == NULL) {
        fail("scénario illisible :", path);
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        char command[32] = "";
        char key_name[32] = "";
        char value[32] = "";
        long tick;
        int word_count;
        char *comment = strchr(line, '#');

        if (comment != NULL) {
            *comment = '\0';
        }
        word_count = sscanf(line, "%ld %31s %31s %31s", &tick, command, key_name, value);
        if (word_count <= 0) {
            continue;
        }
        if (word_count == 3 && (strcmp(command, "press") == 0 || strcmp(command, "release") == 0)) {
            uint8_t key_code;
            if (!find_key_code(key_name, &key_code)) {
                fail("touche inconnue :", key_name);
            }
            add_key_event(tick, key_code, strcmp(command, "press") == 0);
        } else if (word_count == 4 && strcmp(command, "pad") == 0) {
            /* « pad <manette> <commande>=<valeur> » : manette simulée (recomp). */
            char *equal = strchr(value, '=');
            int gamepad = atoi(key_name);

            if (equal == NULL || gamepad < 0 || gamepad > 7) {
                fail("commande de manette illisible :", line);
            }
            *equal = '\0';
            add_pad_event(tick, gamepad, value, (float)atof(equal + 1));
        } else if (word_count == 2 && strcmp(command, "image") == 0) {
            if (s_image_tick_count == FT_HARNESS_IMAGE_TICK_COUNT_MAX) {
                fail("trop d'images dans le scénario", "");
            }
            s_image_ticks[s_image_tick_count++] = tick;
        } else if (word_count == 2 && strcmp(command, "autopilot") == 0) {
            s_is_autopilot = true;
        } else if ((word_count == 2 || word_count == 3) && strcmp(command, "host") == 0) {
            s_net_session = FT_HARNESS_NET_HOST;
            snprintf(s_net_name, sizeof(s_net_name), "%s", word_count == 3 ? key_name : "");
        } else if ((word_count == 3 || word_count == 4) && strcmp(command, "join") == 0) {
            s_net_session = FT_HARNESS_NET_JOIN;
            snprintf(s_net_address, sizeof(s_net_address), "%s", key_name);
            snprintf(s_net_name, sizeof(s_net_name), "%s", word_count == 4 ? value : "");
        } else if (word_count == 3 && strcmp(command, "net_delay") == 0) {
            s_net_delay_ms = atoi(key_name);
        } else if (word_count == 3 && strcmp(command, "net_loss") == 0) {
            s_net_loss_percent = atoi(key_name);
        } else if (word_count == 2 && strcmp(command, "unlock") == 0) {
            s_is_unlocked = true;
        } else if (word_count == 3 && strcmp(command, "players") == 0) {
            s_player_count = atoi(key_name);
            if (s_player_count < 1 || s_player_count > 6) {
                fail("nombre de joueurs hors de 1 à 6 :", key_name);
            }
        } else if (word_count == 3 && strcmp(command, "language") == 0) {
            snprintf(s_language_code, sizeof(s_language_code), "%s", key_name);
        } else if (word_count == 4 && strcmp(command, "option") == 0) {
            if (s_option_count == FT_HARNESS_OPTION_COUNT_MAX) {
                fail("trop de réglages dans le scénario", "");
            }
            snprintf(s_option_keys[s_option_count], sizeof(s_option_keys[0]), "%s", key_name);
            snprintf(s_option_values[s_option_count], sizeof(s_option_values[0]), "%s", value);
            ++s_option_count;
        } else if (word_count == 2 && strcmp(command, "end") == 0) {
            s_end_tick = tick;
            has_end = true;
        } else {
            fail("commande inconnue :", line);
        }
    }
    fclose(file);
    if (!has_end) {
        fail("commande « end » absente :", path);
    }
    qsort(s_image_ticks, s_image_tick_count, sizeof(s_image_ticks[0]), compare_ticks);
}

/**
 * @brief Chemin d'un fichier du dossier de sortie du harnais.
 * @param path Reçoit le chemin.
 * @param size Taille de path.
 * @param name Nom du fichier.
 */
static void build_output_path(char *path, size_t size, const char *name)
{
    snprintf(path, size, "%s/%s", s_output_directory, name);
}

/** @brief Dit si le harnais est actif (FT_HARNESS_SCRIPT défini) (voir ft_harness.h). */
bool ft_harness_is_active(void)
{
    if (!s_is_initialized) {
        const char *script = getenv("FT_HARNESS_SCRIPT");
        const char *output = getenv("FT_HARNESS_OUTPUT");
        char trace_path[FT_HARNESS_PATH_LENGTH_MAX];

        s_is_initialized = true;
        if (script == NULL || script[0] == '\0') {
            return false;
        }
        snprintf(s_output_directory, sizeof(s_output_directory), "%s",
                 output != NULL && output[0] != '\0' ? output : ".");
        build_crc_table();
        load_scenario(script);
        build_output_path(trace_path, sizeof(trace_path), "trace.txt");
        s_trace = fopen(trace_path, "w");
        if (s_trace == NULL) {
            fail("trace impossible à écrire :", trace_path);
        }
        fprintf(s_trace, "%s\n", FT_HARNESS_TRACE_HEADER);
        s_is_active = true;
    }
    return s_is_active;
}

/**
 * @brief Dit si le scénario confie la voiture du joueur à l'IA du jeu (commande « autopilot ») :
 *        elle suit la piste comme les adversaires ; caméra et interface restent celles du joueur.
 * @return false hors harnais.
 */
bool ft_harness_is_autopilot(void)
{
    return ft_harness_is_active() && s_is_autopilot;
}

/**
 * @brief Dit si le scénario ouvre les circuits et voitures bonus (commande « unlock ») : une partie
 *        sans sauvegarde peut alors choisir Cape Thor et Tokyo Bullet.
 * @return false hors harnais.
 */
int ft_harness_player_count(void)
{
    return ft_harness_is_active() ? s_player_count : 0;
}

/** @brief Commande « unlock » du scénario (voir ft_harness.h). */
bool ft_harness_is_unlocked(void)
{
    return ft_harness_is_active() && s_is_unlocked;
}

/**
 * @brief Dit si l'image copiée en dernier est une image demandée par le scénario (commande « image ») :
 *        le moteur WebGPU capture alors aussi l'écran (banc d'essai du rendu 3D, tests/render).
 * @return false hors harnais.
 */
bool ft_harness_is_image_frame(void)
{
    return ft_harness_is_active() && s_is_image_frame;
}

/**
 * @brief Nombre de réglages du rendu donnés par le scénario (voir ft_harness.h).
 * @return 0 hors harnais.
 */
int ft_harness_option_count(void)
{
    return ft_harness_is_active() ? s_option_count : 0;
}

/**
 * @brief Réglage du rendu de rang index donné par le scénario (voir ft_harness.h).
 * @param index De 0 à ft_harness_option_count() - 1.
 * @param key Reçoit la clé.
 * @param value Reçoit la valeur.
 */
void ft_harness_option_at(int index, const char **key, const char **value)
{
    *key = s_option_keys[index];
    *value = s_option_values[index];
}

/**
 * @brief Langue imposée au jeu par le scénario (commande « language », « fr » sinon) : les
 *        parties du harnais ne dépendent pas de la langue du système.
 * @return Code de la langue (« en », « de », « it », « es », « sv », « fr »), NULL hors harnais.
 */
const char *ft_harness_language_code(void)
{
    return ft_harness_is_active() ? s_language_code : NULL;
}

/**
 * @brief Session réseau demandée par le scénario (commandes « host » et « join »).
 * @param address Reçoit l'adresse de l'hôte (FT_HARNESS_NET_JOIN), vide sinon.
 * @param name Reçoit le nom du joueur, vide s'il n'est pas donné.
 * @return FT_HARNESS_NET_NONE hors harnais ou sans commande.
 */
FtHarnessNetSession ft_harness_net_session(const char **address, const char **name)
{
    *address = s_net_address;
    *name = s_net_name;
    return ft_harness_is_active() ? s_net_session : FT_HARNESS_NET_NONE;
}

/**
 * @brief Simulateur de liaison demandé par le scénario (commandes « net_delay » et « net_loss »).
 * @param delay_ms Reçoit le retard en millisecondes (0 : aucun).
 * @param loss_percent Reçoit les pertes en pour cent (0 : aucune).
 */
void ft_harness_net_link(int *delay_ms, int *loss_percent)
{
    *delay_ms = ft_harness_is_active() ? s_net_delay_ms : 0;
    *loss_percent = ft_harness_is_active() ? s_net_loss_percent : 0;
}

/** @brief Horloge virtuelle : avance d'un tick à chaque lecture (voir ft_harness.h). */
long ft_harness_read_clock_ms(void)
{
    ++s_tick;
    if (s_tick >= s_end_tick) {
        fclose(s_trace);
        printf("%ld images, %ld ticks\n", s_frame, s_tick);
        fflush(stdout);
        /* Arrêt immédiat, sans fermer DirectDraw ni le son : le pilote de l'oracle fait de même. */
        _Exit(0);
    }
    return s_tick * FT_HARNESS_TICK_MILLISECONDS;
}

/** @brief Horloge virtuelle, sans l'avancer (voir ft_harness.h). */
long ft_harness_peek_clock_ms(void)
{
    return s_tick < 0 ? 0 : s_tick * FT_HARNESS_TICK_MILLISECONDS;
}

/** @brief Prochaine commande de manette due (voir ft_harness.h). */
bool ft_harness_pop_pad_event(int *gamepad, char *control, size_t control_size, float *value)
{
    const FtHarnessPadEvent *event;

    if (s_next_pad_event == s_pad_event_count || s_pad_events[s_next_pad_event].tick > s_tick) {
        return false;
    }
    event = &s_pad_events[s_next_pad_event++];
    *gamepad = event->gamepad;
    snprintf(control, control_size, "%s", event->control);
    *value = event->value;
    return true;
}

/** @brief Prochaine touche du scénario due à l'heure de l'horloge virtuelle (voir ft_harness.h). */
bool ft_harness_pop_key_event(int *key_code, bool *is_pressed, unsigned int *timestamp_ms,
                              unsigned int *sequence)
{
    const FtHarnessKeyEvent *event;

    if (s_next_key_event == s_key_event_count || s_key_events[s_next_key_event].tick > s_tick) {
        return false;
    }
    event = &s_key_events[s_next_key_event++];
    *key_code = event->key_code;
    *is_pressed = event->is_pressed;
    *timestamp_ms = (unsigned int)(s_tick * FT_HARNESS_TICK_MILLISECONDS);
    *sequence = ++s_key_sequence;
    return true;
}

/** @brief Retient la palette affichée, pour la trace et les images (voir ft_harness.h). */
void ft_harness_record_palette(const unsigned char *rgb)
{
    memcpy(s_palette, rgb, sizeof(s_palette));
}

/**
 * @brief Les 8 octets d'un double en hexadécimal, pour une comparaison exacte.
 * @param file Trace.
 * @param value Valeur.
 */
static void print_double_bits(FILE *file, double value)
{
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    fprintf(file, " %016llx", (unsigned long long)bits);
}

/**
 * @brief Écrit un entier de 32 bits en petit-boutiste.
 * @param file Fichier.
 * @param value Entier.
 */
static void write_le32(FILE *file, uint32_t value)
{
    const uint8_t bytes[4] = {(uint8_t)value, (uint8_t)(value >> 8), (uint8_t)(value >> 16),
                              (uint8_t)(value >> 24)};
    fwrite(bytes, 1, sizeof(bytes), file);
}

/**
 * @brief Écrit un entier de 16 bits en petit-boutiste.
 * @param file Fichier.
 * @param value Entier.
 */
static void write_le16(FILE *file, uint16_t value)
{
    const uint8_t bytes[2] = {(uint8_t)value, (uint8_t)(value >> 8)};
    fwrite(bytes, 1, sizeof(bytes), file);
}

/**
 * @brief Image BMP 8 bits avec palette, lignes de haut en bas (hauteur négative).
 * @param pixels Pixels.
 * @param pitch Longueur d'une ligne, en octets.
 * @param width Largeur.
 * @param height Hauteur.
 */
static void write_bmp(const uint8_t *pixels, int pitch, int width, int height)
{
    char name[64];
    char path[FT_HARNESS_PATH_LENGTH_MAX];
    const uint32_t row_size = ((uint32_t)width + 3u) & ~3u;
    const uint32_t header_size = 14u + 40u + 1024u;
    const uint8_t padding[3] = {0, 0, 0};
    FILE *file;

    snprintf(name, sizeof(name), "frame_%06ld.bmp", s_frame);
    build_output_path(path, sizeof(path), name);
    file = fopen(path, "wb");
    if (file == NULL) {
        fail("image impossible à écrire :", path);
    }
    fwrite("BM", 1, 2, file);
    write_le32(file, header_size + row_size * (uint32_t)height);
    write_le32(file, 0);
    write_le32(file, header_size);
    write_le32(file, 40);
    write_le32(file, (uint32_t)width);
    write_le32(file, (uint32_t)-height);
    write_le16(file, 1);
    write_le16(file, 8);
    write_le32(file, 0);
    write_le32(file, row_size * (uint32_t)height);
    write_le32(file, 0);
    write_le32(file, 0);
    write_le32(file, 256);
    write_le32(file, 0);
    for (int index = 0; index < 256; ++index) {
        const uint8_t entry[4] = {s_palette[index * 3 + 2], s_palette[index * 3 + 1],
                                  s_palette[index * 3], 0};
        fwrite(entry, 1, sizeof(entry), file);
    }
    for (int y = 0; y < height; ++y) {
        fwrite(pixels + (size_t)y * (size_t)pitch, 1, (size_t)width, file);
        fwrite(padding, 1, row_size - (uint32_t)width, file);
    }
    fclose(file);
}

/**
 * @brief Image présentée : son CRC dans la trace, et une image BMP si le scénario la demande
 *        (voir ft_harness.h).
 */
void ft_harness_capture_frame(const unsigned char *pixels, int pitch, int width, int height)
{
    FtHarnessRaceState state;
    uint32_t image_crc = 0;

    /* Somme de l'image visible : plan rouge, puis vert, puis bleu (voir harness_script.py). */
    if (width > FT_HARNESS_FRAME_WIDTH_MAX) {
        fail("image trop large pour le harnais", "");
    }
    for (int channel = 0; channel < 3; ++channel) {
        for (int y = 0; y < height; ++y) {
            const uint8_t *row = pixels + (size_t)y * (size_t)pitch;
            for (int x = 0; x < width; ++x) {
                s_color_row[x] = s_palette[row[x] * 3 + channel];
            }
            image_crc = update_crc(image_crc, s_color_row, (size_t)width);
        }
    }
    ft_harness_probe_read_race_state(&state);
    fprintf(s_trace, "frame %ld tick %ld image %08lx palette %08lx size %dx%d race", s_frame,
            s_tick, (unsigned long)image_crc,
            (unsigned long)update_crc(0, s_palette, sizeof(s_palette)), width, height);
    print_double_bits(s_trace, state.race_seconds);
    fprintf(s_trace, " cars %d", state.car_count);
    for (int index = 0; index < state.car_count; ++index) {
        print_double_bits(s_trace, state.cars[index].x);
        print_double_bits(s_trace, state.cars[index].y);
        print_double_bits(s_trace, state.cars[index].z);
    }
    fputc('\n', s_trace);
    /* Ligne écrite tout de suite : la trace reste lisible si le jeu s'arrête brutalement. */
    fflush(s_trace);
    s_is_image_frame = false;
    if (s_next_image_tick < s_image_tick_count && s_tick >= s_image_ticks[s_next_image_tick]) {
        ++s_next_image_tick;
        write_bmp(pixels, pitch, width, height);
        s_is_image_frame = true;
    }
    ++s_frame;
}

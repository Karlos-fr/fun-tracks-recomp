#ifndef FUNTRACKS_CD_AUDIO_H
#define FUNTRACKS_CD_AUDIO_H

#include "base_types.h"


long ft_audio_is_cd_audio_playing(void);
long ft_audio_update_cd_audio_status(void);
long ft_audio_set_cd_audio_output_for_level(long level);
long ft_audio_seek_cd_audio_to_track(long track_number);
long ft_audio_seek_cd_audio_to_frame_position(long frame_position);
long ft_audio_read_cd_audio_disc_track_information(void);
long ft_audio_play_entire_cd_audio_disc(void);
long ft_audio_play_cd_audio_track(long track_number);
long ft_audio_play_cd_audio_track_range(long first_track, long last_track);
long ft_audio_play_cd_audio_range(long start_position, long length);
long ft_audio_stop_cd_audio_playback(void);
long ft_audio_play_cd_audio_to_stored_end_frame(void);
long ft_audio_return_success(void);
long ft_audio_initialize_cd_audio_device(void);
long ft_audio_close_cd_audio_device(void);
long ft_audio_open_cd_audio_door(void);
long ft_audio_parse_cd_audio_frame_position(const char *text);
long ft_audio_parse_cd_audio_msf_position(const char *text);
long ft_audio_format_cd_audio_frame_position(long frame_position, char *text);

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif

typedef unsigned long (FT_STDCALL *FtMciSendStringAProc)(
    const char *command,
    char *response,
    unsigned long response_size,
    FtAddress32 callback_window);

#if defined(_MSC_VER)
__declspec(dllimport)
#endif
unsigned long FT_STDCALL mciSendStringA(
    const char *, char *, unsigned long, FtAddress32);


/**
 * Commandes MCI de l'audio CD et les deux mots qui les précèdent (enregistrement d'origine de
 * 0x204 octets, alignements compris). Les gabarits contiennent des « XX:XX:XX » ou « XXX » que les
 * routines réécrivent sur place avant l'envoi.
 */
#pragma pack(push, 4)
typedef struct FtAudioCdCommands {
    long range_end_frame;                     /**< Dernière trame de la plage jouée (en 1/75 s). */
    long last_disc_length_minutes;            /**< atoi de la longueur du disque au dernier état : détecte un changement de disque. */
    char current_track_position_command[38];  /**< +0x08 « status cdaudio position track XXX », piste courante en +30. */
    unsigned char current_track_position_padding[2];
    char seek_command[26];                    /**< +0x30 « seek cdaudio to 00:00:00 », position en +16. */
    unsigned char seek_padding[6];
    char track_position_query_command[38];    /**< +0x50 même gabarit, pour la table des pistes. */
    unsigned char track_position_query_padding[2];
    char play_range_command[39];              /**< +0x78 « play cdaudio from XX:XX:XX to XX:XX:XX ». */
    unsigned char play_range_padding[1];
    const char playing_mode_text[8];          /**< +0xA0 « playing », cherché dans la réponse du mode. */
    const char mode_status_command[20];
    const char current_track_command[32];
    const char position_command[24];
    const char length_command[24];
    const char media_present_command[32];
    const char audio_all_on_command[25];
    unsigned char audio_all_on_padding[3];
    const char audio_all_off_command[26];
    unsigned char audio_all_off_padding[2];
    const char track_count_command[32];
    const char stop_command[13];
    unsigned char stop_padding[3];
    const char play_to_end_command_template[25]; /**< +0x194 « play cdaudio to XX:XX:XX », copié puis complété. */
    unsigned char play_to_end_padding[3];
    const char time_format_msf_command[28];
    const char open_command[13];
    unsigned char open_padding[3];
    const char close_command[14];
    unsigned char close_padding[2];
    const char open_door_command[22];
    unsigned char open_door_padding[2];
} FtAudioCdCommands;
#pragma pack(pop)

typedef char FtCdAudioCommandSizeCheck[sizeof(FtAudioCdCommands) == 0x204 ? 1 : -1];
typedef char FtCdAudioPlayToEndOffsetCheck[offsetof(FtAudioCdCommands, play_to_end_command_template) == 0x194 ? 1 : -1];

/** Commandes MCI de l'audio CD. Origine : 0x004BA7A8. */
extern FtAudioCdCommands g_audio_cd_commands;

/**
 * État du lecteur CD relu par MCI et table des pistes du disque (bloc d'origine de 0x5DC octets,
 * mis à zéro au chargement). Positions en trames de 1/75 s.
 */
#pragma pack(push, 4)
typedef struct FtAudioCdState {
    long is_media_present;          /**< 1 si « status cdaudio media present » a réussi. */
    long is_disc_changed;           /**< 1 si la longueur du disque diffère de la précédente. */
    long position_frames;           /**< Position absolue sur le disque. */
    long track_position_frames;     /**< Position dans la piste courante. */
    long current_track;             /**< Piste courante (à partir de 1). */
    long is_playing;                /**< 1 si le mode MCI est « playing ». */
    unsigned char track_minute;     /**< track_position_frames en minutes, secondes, trames. */
    unsigned char track_second;
    unsigned char track_frame;
    unsigned char position_minute;  /**< position_frames en minutes, secondes, trames (MSF). */
    unsigned char position_second;
    unsigned char position_frame;
    unsigned char padding[6];
    char mci_response[256];         /**< +0x24 réponse texte de la dernière commande MCI. */
    volatile long track_count;      /**< +0x124 nombre de pistes du disque. */
    /**
     * +0x128 début de chaque piste, indice 1 à track_count ; l'indice track_count + 1 reçoit la fin
     * du disque, l'indice 0 reçoit enfin le début de la piste 1.
     */
    long track_start_frames[150];
    /** +0x380 longueur de chaque piste, indice 1 à track_count ; l'indice 0 est la longueur du disque. */
    long track_lengths_frames[151];
} FtAudioCdState;
#pragma pack(pop)

typedef char FtCdAudioTrackCountOffsetCheck[offsetof(FtAudioCdState, track_count) == 0x124 ? 1 : -1];
typedef char FtCdAudioStateSizeCheck[sizeof(FtAudioCdState) == 0x5DC ? 1 : -1];

/** État du lecteur CD et table des pistes. Origine : 0x0050EF4C. */
extern FtAudioCdState g_audio_cd_state;

#endif /* FUNTRACKS_CD_AUDIO_H */

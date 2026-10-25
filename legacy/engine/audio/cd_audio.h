#ifndef FUNTRACKS_CD_AUDIO_H
#define FUNTRACKS_CD_AUDIO_H

/*
 * Musique du CD vue par le jeu : mêmes routines et même état qu'en 1997, servis par
 * platform/ft_music (fichiers Music/trackNN.ogg) à la place des commandes MCI de winmm.
 */

#include "base_types.h"

long ft_audio_is_cd_audio_playing(void);
long ft_audio_update_cd_audio_status(void);
long ft_audio_set_cd_audio_output_for_level(long level);
long ft_audio_read_cd_audio_disc_track_information(void);
long ft_audio_play_cd_audio_track(long track_number);
long ft_audio_stop_cd_audio_playback(void);
long ft_audio_initialize_cd_audio_device(void);
long ft_audio_close_cd_audio_device(void);

/** Cases de la table des débuts de piste (pistes 1 à 99, fin du disque, place d'origine). */
#define FT_AUDIO_CD_TRACK_SLOT_COUNT 150

/**
 * État du lecteur CD et table des pistes du disque (bloc d'origine de 0x5DC octets, mis à zéro au
 * chargement, où suivait aussi la réponse texte de MCI). Positions en trames de 1/75 s.
 */
typedef struct FtAudioCdState {
    long is_media_present;          /**< 1 si le lecteur répond à « media present ». */
    long is_disc_changed;           /**< 1 si la longueur du disque diffère de la précédente. */
    long position_frames;           /**< Position absolue sur le disque. */
    long track_position_frames;     /**< Position dans la piste courante. */
    long current_track;             /**< Piste courante (à partir de 1). */
    long is_playing;                /**< 1 si une piste joue. */
    unsigned char track_minute;     /**< track_position_frames en minutes, secondes, trames. */
    unsigned char track_second;
    unsigned char track_frame;
    unsigned char position_minute;  /**< position_frames en minutes, secondes, trames (MSF). */
    unsigned char position_second;
    unsigned char position_frame;
    volatile long track_count;      /**< Nombre de pistes du disque. */
    /**
     * Début de chaque piste, indice 1 à track_count ; l'indice track_count + 1 reçoit la fin du
     * disque, l'indice 0 le début de la piste 1.
     */
    long track_start_frames[FT_AUDIO_CD_TRACK_SLOT_COUNT];
    /** Longueur de chaque piste, indice 1 à track_count ; l'indice 0 est la longueur du disque. */
    long track_lengths_frames[FT_AUDIO_CD_TRACK_SLOT_COUNT + 1];
} FtAudioCdState;

/** État du lecteur CD et table des pistes. Origine : 0x0050EF4C. */
extern FtAudioCdState g_audio_cd_state;

#endif /* FUNTRACKS_CD_AUDIO_H */

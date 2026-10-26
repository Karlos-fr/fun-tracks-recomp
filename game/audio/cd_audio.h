/**
 * @file cd_audio.h
 * @brief Musique du CD vue par le jeu, servie par platform/ft_music.
 */
#ifndef FUNTRACKS_CD_AUDIO_H
#define FUNTRACKS_CD_AUDIO_H

/*
 * Musique du CD vue par le jeu : mêmes routines et même état qu'en 1997, servis par
 * platform/ft_music (fichiers Music/trackNN.ogg) à la place des commandes MCI de winmm.
 */

#include "game/base_types.h"

/** 1 si une piste du CD joue. */
int32_t ft_audio_is_cd_audio_playing(void);
/** Relit l'état du lecteur dans g_audio_cd_state ; renvoie 1 si tout a pu être lu. */
int32_t ft_audio_update_cd_audio_status(void);
/** Règle le volume de la musique, level de 0 (muet) à 255. Renvoie 1 si le lecteur répond.
 * Bizarrerie d'origine : MCI n'avait que « audio all on » et « audio all off », tout ou rien ; le
 * jeu n'appelle cette routine qu'avec 255. */
int32_t ft_audio_set_cd_audio_output_for_level(int32_t level);
/** Relit le nombre de pistes, leurs débuts et leurs longueurs ; renvoie 1 si le disque est lu. */
int32_t ft_audio_read_cd_audio_disc_track_information(void);
/** Joue une piste une fois, du début à la fin (le jeu la relance quand il la trouve arrêtée).
 * Renvoie 0 pour une piste hors du disque, 1 sinon, même si la piste est muette (piste 1). */
int32_t ft_audio_play_cd_audio_track(int32_t track_number);
/** Arrête la musique du CD. */
int32_t ft_audio_stop_cd_audio_playback(void);
/** Ouvre le lecteur de CD audio ; rend 0 s'il manque. */
int32_t ft_audio_initialize_cd_audio_device(void);
/** Ferme le lecteur de CD audio ; rend 1 s'il était ouvert. */
int32_t ft_audio_close_cd_audio_device(void);

/** Cases de la table des débuts de piste (pistes 1 à 99, fin du disque, place d'origine). */
#define FT_AUDIO_CD_TRACK_SLOT_COUNT 150

/**
 * État du lecteur CD et table des pistes du disque (bloc d'origine de 0x5DC octets, mis à zéro au
 * chargement, où suivait aussi la réponse texte de MCI). Positions en trames de 1/75 s.
 */
typedef struct FtAudioCdState {
    int32_t is_media_present;          /**< 1 si le lecteur répond à « media present ». */
    int32_t is_disc_changed;           /**< 1 si la longueur du disque diffère de la précédente. */
    int32_t position_frames;           /**< Position absolue sur le disque. */
    int32_t track_position_frames;     /**< Position dans la piste courante. */
    int32_t current_track;             /**< Piste courante (à partir de 1). */
    int32_t is_playing;                /**< 1 si une piste joue. */
    unsigned char track_minute;     /**< track_position_frames en minutes, secondes, trames. */
    unsigned char track_second;
    unsigned char track_frame;
    unsigned char position_minute;  /**< position_frames en minutes, secondes, trames (MSF). */
    unsigned char position_second;
    unsigned char position_frame;
    volatile int32_t track_count;      /**< Nombre de pistes du disque. */
    /**
     * Début de chaque piste, indice 1 à track_count ; l'indice track_count + 1 reçoit la fin du
     * disque, l'indice 0 le début de la piste 1.
     */
    int32_t track_start_frames[FT_AUDIO_CD_TRACK_SLOT_COUNT];
    /** Longueur de chaque piste, indice 1 à track_count ; l'indice 0 est la longueur du disque. */
    int32_t track_lengths_frames[FT_AUDIO_CD_TRACK_SLOT_COUNT + 1];
} FtAudioCdState;

/** État du lecteur CD et table des pistes. Origine : 0x0050EF4C. */
extern FtAudioCdState g_audio_cd_state;

#endif /* FUNTRACKS_CD_AUDIO_H */

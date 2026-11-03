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

/**
 * @brief Dit si une piste du CD joue.
 * @return 1 si une piste joue, 0 sinon.
 */
int32_t ft_audio_is_cd_audio_playing(void);
/**
 * @brief Relit l'état du lecteur dans g_audio_cd_state.
 * @return 1 si tout a pu être lu, 0 sinon.
 */
int32_t ft_audio_update_cd_audio_status(void);
/**
 * @brief Coupe ou rétablit la musique à plein volume, comme « audio all off » et « audio all on » de MCI en
 *        1997. Bizarrerie d'origine : le niveau n'est pas un volume ; le jeu appelle la routine avec 255 au
 *        démarrage et avec 25 (réglage « musique » à 1, fois 25,5) dans les menus.
 * @param level 0 pour couper, 1 à 255 pour rétablir.
 * @return 1 si le lecteur répond, 0 sinon (niveau hors limites compris).
 */
int32_t ft_audio_set_cd_audio_output_for_level(int32_t level);
/**
 * @brief Relit le nombre de pistes, leurs débuts et leurs longueurs.
 * @return 1 si le disque est lu, 0 sinon.
 */
int32_t ft_audio_read_cd_audio_disc_track_information(void);
/**
 * @brief Joue une piste une fois, du début à la fin (le jeu la relance quand il la trouve arrêtée).
 * @param track_number Numéro de la piste.
 * @return 0 pour une piste hors du disque, 1 sinon, même si la piste est muette (piste 1).
 */
int32_t ft_audio_play_cd_audio_track(int32_t track_number);
/**
 * @brief Arrête la musique du CD.
 * @return 1, ou 0 sans disque.
 */
int32_t ft_audio_stop_cd_audio_playback(void);
/**
 * @brief Ouvre le lecteur de CD audio.
 * @return Non nul si un lecteur est présent, 0 s'il manque.
 */
int32_t ft_audio_initialize_cd_audio_device(void);
/**
 * @brief Ferme le lecteur de CD audio.
 * @return 1 s'il était ouvert, 0 sinon.
 */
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

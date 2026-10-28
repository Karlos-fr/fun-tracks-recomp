/**
 * @file ft_music.h
 * @brief Musique du jeu : les pistes audio du CD, lues dans les fichiers Music/trackNN.ogg.
 *
 * Remplace le lecteur de CD piloté par MCI (winmm) de la couche Windows de 1997
 * (game/audio/cd_audio.c, FUN_WIN.EXE 0x00457C40-0x00458365). Les fichiers gardent la
 * numérotation du disque : la piste 1, celle des données, n'a pas de fichier ; les musiques sont
 * les pistes 2 à 8. Décodage par stb_vorbis, sortie par le flux de musique de ft_audio.
 *
 * Avec le harnais (FT_HARNESS_SCRIPT), aucun fichier n'est lu : le lecteur répond comme celui du
 * poste où les références ont été enregistrées, un lecteur de CD vide (voir FtMusicDriveState).
 */
#ifndef FT_MUSIC_H
#define FT_MUSIC_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grand numéro de piste d'un CD audio. */
#define FT_MUSIC_TRACK_NUMBER_MAX 99

/** Ce que le jeu voit du lecteur de CD. */
typedef enum FtMusicDriveState {
    /** Aucun lecteur : aucun fichier Music/trackNN.ogg trouvé. */
    FT_MUSIC_DRIVE_ABSENT,
    /**
     * Lecteur sans disque (mode harnais). Bizarrerie d'origine : MCI répond alors sans erreur à
     * « status cdaudio media present » (réponse « false », que le jeu ne lit pas) ; le jeu croit le
     * disque présent mais ne lit ni sa longueur ni ses pistes.
     */
    FT_MUSIC_DRIVE_EMPTY,
    /** Disque présent : au moins une piste a son fichier. */
    FT_MUSIC_DISC_PRESENT
} FtMusicDriveState;

/**
 * @brief Ouvre le « lecteur » : relève les fichiers Music/track01.ogg à track99.ogg du dossier
 *        courant (le dossier du jeu) et la durée de chacun.
 * @return true si au moins une piste est trouvée, ou avec le harnais (lecteur vide).
 * @note Déjà ouvert : ne fait rien et rend le même résultat.
 */
bool ft_music_open(void);

/** @brief Lecteur vide (pas de disque) à la prochaine ouverture : déterminisme du harnais. */
void ft_music_set_drive_empty(void);

/** @brief Arrête la lecture et ferme le lecteur ; ft_music_open() le rouvre. */
void ft_music_close(void);

/**
 * @brief État du lecteur vu par le jeu.
 * @return FT_MUSIC_DRIVE_ABSENT tant que ft_music_open() n'a rien trouvé.
 */
FtMusicDriveState ft_music_get_drive_state(void);

/**
 * @brief Nombre de pistes du disque : plus grand numéro de piste qui a son fichier.
 * @return 0 sans disque. Les pistes sans fichier (la 1, celle des données) comptent mais sont
 *         muettes.
 */
int ft_music_get_track_count(void);

/**
 * @brief Durée d'une piste.
 * @param track_number Numéro de piste, de 1 à ft_music_get_track_count().
 * @return Durée en millisecondes ; 0 pour une piste sans fichier ou hors du disque.
 */
long ft_music_get_track_length_ms(int track_number);

/**
 * @brief Joue une piste depuis son début, à la place de la piste en cours.
 * @param track_number Numéro de piste, de 1 à ft_music_get_track_count().
 * @param is_looping true pour reprendre au début à la fin ; le jeu de 1997 ne boucle pas lui-même
 *        la musique : il relance la piste quand il la trouve arrêtée.
 * @return false si la piste n'a pas de fichier, est illisible ou s'il n'y a pas de sortie son
 *         (la lecture en cours est alors arrêtée).
 */
bool ft_music_play_track(int track_number, bool is_looping);

/** @brief Arrête la lecture. */
void ft_music_stop(void);

/**
 * @brief Dit si une piste est en train de jouer.
 * @return false avant toute lecture, après ft_music_stop() ou à la fin d'une piste sans boucle.
 */
bool ft_music_is_playing(void);

/**
 * @brief Piste en cours ou dernière piste jouée.
 * @return Numéro de piste ; 1 avant toute lecture, comme MCI sur un disque arrêté.
 */
int ft_music_get_current_track(void);

/**
 * @brief Position dans la piste en cours.
 * @return Millisecondes décodées depuis le début de la piste (le flux en tient quelques dizaines
 *         d'avance sur ce qu'on entend) ; 0 sans lecture.
 */
long ft_music_get_position_ms(void);

/**
 * @brief Règle le volume de la musique.
 * @param gain 0 (muet) à 1 (volume des fichiers).
 */
void ft_music_set_volume(float gain);

#ifdef __cplusplus
}
#endif

#endif /* FT_MUSIC_H */

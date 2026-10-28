/**
 * @file ft_audio.h
 * @brief Sortie son du jeu : le mixage des effets et la musique, portés par des flux SDL3.
 *
 * Remplace DirectSound de la couche Windows de 1997 (InitializeDirectSound, 0x00467A50, et le
 * tampon circulaire verrouillé par LockSoundOutputRegions, 0x00467640). Le jeu mélange toujours
 * ses voix lui-même (game/audio/sound_backend.c) dans un bloc de 10 ms, puis le confie à
 * ft_audio au lieu de l'écrire dans le tampon DirectSound. La musique (ft_music) a son propre flux,
 * mélangé par SDL avec celui des effets sur le même périphérique de sortie.
 *
 * Avec le harnais (FT_HARNESS_SCRIPT), aucun périphérique n'est ouvert : la sortie des effets est
 * virtuelle et se vide au rythme de l'horloge déterministe du harnais, la musique est ignorée. Le son
 * ne bloque donc jamais et ne dépend pas du temps réel.
 */
#ifndef FT_AUDIO_H
#define FT_AUDIO_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Ouvre la sortie des effets au format que le mélangeur du jeu produit.
 * @param sample_rate Fréquence en Hz (22 050 ou 44 100 dans la table du jeu).
 * @param channel_count 1 (mono) ou 2 (stéréo, gauche puis droite).
 * @param sample_bits 16 (entiers signés) ou 8 (octets non signés, centrés sur 128).
 * @return true si la sortie est prête ; false si le format est refusé ou s'il n'y a pas de
 *         périphérique de son (le jeu se passe alors de son, comme sans carte en 1997).
 * @note Initialise le sous-système audio de SDL au premier appel. Ferme d'abord une sortie déjà
 *       ouverte.
 */
bool ft_audio_open_output(int sample_rate, int channel_count, int sample_bits);

/** @brief Ferme la sortie des effets ; les échantillons en attente sont perdus. */
void ft_audio_close_output(void);

/**
 * @brief Trames confiées à la sortie des effets et pas encore jouées.
 * @return Nombre de trames en attente (0 si la sortie est fermée). Le jeu mélange un nouveau bloc
 *         tant que ce nombre reste sous son avance de lecture.
 */
int ft_audio_get_queued_output_frames(void);

/**
 * @brief Confie des trames mélangées à la sortie des effets.
 * @param samples Trames au format donné à ft_audio_open_output(), canaux entrelacés.
 * @param frame_count Nombre de trames.
 * @return false si la sortie est fermée ou si SDL refuse les données.
 */
bool ft_audio_queue_output(const void *samples, int frame_count);

/** @brief Vide la sortie des effets (trames en attente abandonnées), sans la fermer. */
void ft_audio_clear_output(void);

/**
 * @brief Source de la musique : remplit un tampon de trames 16 bits signées, canaux entrelacés.
 * @param user_data Donnée passée à ft_audio_start_music().
 * @param samples Tampon à remplir.
 * @param frame_capacity Trames que le tampon peut recevoir.
 * @return Trames écrites ; 0 quand la source est finie.
 * @note Appelée depuis le fil audio de SDL.
 */
typedef int (*FtAudioMusicFillFn)(void *user_data, short *samples, int frame_capacity);

/**
 * @brief Démarre (ou redémarre) le flux de la musique, tiré à la demande depuis une source.
 * @param sample_rate Fréquence de la source en Hz.
 * @param channel_count Canaux de la source (1 ou 2).
 * @param fill Fonction qui produit les trames, appelée depuis le fil audio de SDL.
 * @param user_data Donnée rendue à fill.
 * @return false sans périphérique de son, ou sortie virtuelle (musique ignorée).
 * @note Les trames de la source précédente encore en attente sont abandonnées.
 */
bool ft_audio_start_music(int sample_rate, int channel_count, FtAudioMusicFillFn fill,
                          void *user_data);

/**
 * @brief Rend la sortie des effets virtuelle (rien n'est joué ; elle se vide au rythme d'une horloge)
 *        et coupe la musique : déterminisme du harnais. À appeler avant d'ouvrir la sortie.
 * @param clock_ms Horloge de la sortie virtuelle, en millisecondes, ou NULL pour la sortie réelle.
 */
void ft_audio_set_virtual_output(long (*clock_ms)(void));

/**
 * @brief Arrête le flux de la musique.
 * @note Au retour, la source n'est plus jamais appelée : son état peut être libéré.
 */
void ft_audio_stop_music(void);

/**
 * @brief Règle le volume de la musique.
 * @param gain 0 (muet) à 1 (volume de la source).
 * @note Retenu pour les flux démarrés ensuite.
 */
void ft_audio_set_music_gain(float gain);

#ifdef __cplusplus
}
#endif

#endif /* FT_AUDIO_H */

/**
 * @file sound_runtime.h
 * @brief Système de son : démarrage, file des sons, voix et volume.
 */
#ifndef FUNTRACKS_SOUND_RUNTIME_H
#define FUNTRACKS_SOUND_RUNTIME_H

#include "game/audio/audio.h"
#include "game/audio/active_sound_voice_pool.h"
#include "game/audio/sound_resource_bank.h"

/** État du système de son (-1 : arrêté). */
extern int32_t g_sound_system_state;
/** 1 quand le son est coupé. */
extern int32_t g_sound_disabled;
/** Table des banques de sons. */
extern FtSoundResourceBank **g_sound_resource_bank_table_address;
/** Génération de chaque voix, pour valider les poignées. */
extern short g_sound_voice_generations[256];
/**
 * Avance d'écriture sur la lecture, en blocs de 10 ms (premier mot de la configuration : 5 au
 * menu, 10 en course) ; ft_audio_initialize_sound_output y ajoute deux blocs. Origine : 0x005C5408.
 */
extern uint32_t g_sound_lead_block_count;
/** Deuxième mot de la configuration du son (100 au menu et en course) ; jamais relu. Origine : 0x005C540C. */
extern uint32_t g_sound_config_unread_value;
/**
 * Paramètres remis au mélangeur par ft_audio_initialize_sound_system (0x005C5440 à 0x005C5454) :
 * nombre de lignes de la table d'échelle (troisième mot de la configuration, 2 à 256), copie
 * jamais relue du deuxième mot, puis le format de sortie négocié.
 */
extern short g_sound_mixer_request_scale_rows;
/** Valeur demandée au mélangeur, lue par aucun code. */
extern short g_sound_mixer_request_unread_value;
/** Fréquence demandée au mélangeur. */
extern uint32_t g_sound_mixer_request_sample_rate;
/** Bits par échantillon demandés au mélangeur. */
extern uint32_t g_sound_mixer_request_sample_bits;
/** Stéréo demandée au mélangeur. */
extern uint32_t g_sound_mixer_request_is_stereo;
/** Trames par bloc demandées au mélangeur. */
extern uint32_t g_sound_mixer_request_block_frames;
/** 16 bits demandés au mélangeur. */
extern uint32_t g_sound_mixer_request_is_16_bit;
/** Voix actives et réserve des voix libres. */
extern FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;


/**
 * @brief Démarre le système de son avec la configuration donnée.
 * @param config Configuration (fréquence, taille des blocs...).
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_audio_initialize_sound_system(
    const FtAudioSystemConfig *config);
/**
 * @brief Mélange et envoie les blocs de son en attente.
 * @return 1, ou 0 si le son n'est pas démarré.
 */
int32_t ft_audio_process_sound_queue(void);
/**
 * @brief Arrête le système de son et libère les banques.
 * @return 1, ou 0 si le son n'était pas démarré.
 */
int32_t ft_audio_shutdown_sound_system(void);
/**
 * @brief Vide le tampon de sortie du son.
 * @return 0.
 */
int32_t ft_audio_clear_sound_output_buffer_forwarder(void);
/**
 * @brief Remplit une demande de son avec les valeurs par défaut.
 * @param request Demande remplie.
 * @return 1.
 */
int32_t ft_audio_initialize_default_sound_request(FtAudioSoundRequest *request);
/**
 * @brief Lance une voix selon la demande.
 * @param request Demande de son.
 * @return La poignée de la voix (indice et génération), ou 0.
 */
int32_t ft_audio_start_sound_voice(const FtAudioSoundRequest *request);
/**
 * @brief Voix d'une poignée.
 * @param handle Poignée de voix.
 * @return La voix, ou NULL si la poignée n'est plus valide.
 */
FtAudioVoice *ft_audio_resolve_sound_voice_handle(int32_t handle);
/**
 * @brief Règle le volume de sortie du son.
 * @param level Volume, de 0 à 65536.
 * @return 1, ou 0 hors limites ou son coupé.
 */
int32_t ft_audio_set_sound_output_level(int32_t level);

#endif /* FUNTRACKS_SOUND_RUNTIME_H */

#ifndef FUNTRACKS_SOUND_RUNTIME_H
#define FUNTRACKS_SOUND_RUNTIME_H

#include "game/audio/audio.h"
#include "game/audio/active_sound_voice_pool.h"
#include "game/audio/sound_resource_bank.h"

extern int32_t g_sound_system_state;
extern int32_t g_sound_disabled;
extern FtSoundResourceBank **g_sound_resource_bank_table_address;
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
extern short g_sound_mixer_request_unread_value;
extern uint32_t g_sound_mixer_request_sample_rate;
extern uint32_t g_sound_mixer_request_sample_bits;
extern uint32_t g_sound_mixer_request_is_stereo;
extern uint32_t g_sound_mixer_request_block_frames;
extern uint32_t g_sound_mixer_request_is_16_bit;
extern FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;


int32_t ft_audio_initialize_sound_system(
    const FtAudioSystemConfig *config);
int32_t ft_audio_process_sound_queue(void);
int32_t ft_audio_shutdown_sound_system(void);
int32_t ft_audio_clear_sound_output_buffer_forwarder(void);
int32_t ft_audio_initialize_default_sound_request(FtAudioSoundRequest *request);
int32_t ft_audio_start_sound_voice(const FtAudioSoundRequest *request);
FtAudioVoice *ft_audio_resolve_sound_voice_handle(int32_t handle);
int32_t ft_audio_set_sound_output_level(int32_t level);

#endif /* FUNTRACKS_SOUND_RUNTIME_H */

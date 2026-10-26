#ifndef FUNTRACKS_SOUND_RESOURCE_BANK_H
#define FUNTRACKS_SOUND_RESOURCE_BANK_H

#include "game/base_types.h"

#define FT_SOUND_BANK_COUNT 8
#define FT_SOUND_RESOURCE_BLOCK_COUNT 128
#define FT_FIND_ATTRIBUTE_DIRECTORY 0x10
/* Sons d'un bloc (allocation de 64 octets en 32 bits). */
#define FT_SOUND_BLOCK_RESOURCE_COUNT 16

typedef struct FtSoundSampleBuffer {
    void *samples;
    int32_t sample_count; /* +0x04 */
    int32_t loop_start; /* +0x08 */
    int32_t loop_length; /* +0x0C */
    unsigned char delta_magnitudes[64]; /* +0x10 */
    int32_t bits_per_sample; /* +0x50 */
    uint32_t sample_rate; /* +0x54 */
    uint32_t block_size_q32_reciprocal; /* +0x58 */
    int32_t delta_magnitude_bits; /* +0x5C */
} FtSoundSampleBuffer;

/* Banques de sons : huit banques de 128 blocs de 16 sons. */
typedef struct FtSoundResourceBlock {
    FtSoundSampleBuffer *resources[FT_SOUND_BLOCK_RESOURCE_COUNT];
} FtSoundResourceBlock;

typedef struct FtSoundResourceBank {
    FtSoundResourceBlock *blocks[FT_SOUND_RESOURCE_BLOCK_COUNT];
} FtSoundResourceBank;

/* En-têtes des fichiers de sons : game/audio/sound_file.h. */


uint32_t ft_audio_compute_unsigned_q32_reciprocal(uint32_t divisor);

FtSoundResourceBank **ft_audio_initialize_sound_resource_bank_table(void);

int32_t ft_audio_release_all_sound_resource_banks(void);

int32_t ft_audio_load_gf1_patch_sound_resource(
    const char *file_name, int32_t bank_index,
    int32_t block_index, int32_t allocation_index);

int32_t ft_audio_load_xi_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

int32_t ft_audio_load_raw8_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

int32_t ft_audio_load_wave_sound_resource(const char *file_name,
    int32_t bank_index, int32_t block_index, int32_t allocation_index);

int32_t ft_audio_release_sound_resource_bank(int32_t bank_index);

int32_t ft_audio_release_sound_resource_block_by_index(
    int32_t bank_index,
    int32_t block_index);

int32_t ft_audio_release_sound_resource_allocation_by_index(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

int32_t ft_audio_load_sound_resource_directory_slot(
    const char *directory_path,
    int32_t bank_index,
    int32_t resource_index);

int32_t ft_audio_load_sound_resource_bank_directory(
    const char *base_path,
    int32_t bank_index);

FtSoundSampleBuffer *ft_audio_resolve_sound_resource(
    uint32_t bank_index,
    uint32_t block_index,
    uint32_t resource_index);

FtSoundSampleBuffer *ft_audio_allocate_sound_sample_buffer(uint32_t data_size);

int32_t ft_audio_store_sound_resource_allocation(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index,
    FtSoundSampleBuffer *allocation);

int32_t ft_audio_reset_sound_resource_bank(int32_t bank_index);

int32_t ft_audio_reset_sound_resource_block(int32_t first_index, int32_t second_index);

int32_t ft_audio_release_sound_resource_block(FtSoundResourceBlock *block);

int32_t ft_audio_free_memory_and_return_success(void *allocation);

int32_t ft_audio_toggle_pcm_sample_sign_bits(FtSoundSampleBuffer *buffer);

int32_t ft_audio_build_pcm_delta_magnitude_table(FtSoundSampleBuffer *sample);

/* Storage stays with the existing contiguous global_data_links owner. */
extern FtSoundResourceBank *g_sound_resource_bank_table_anchor[FT_SOUND_BANK_COUNT];


#endif

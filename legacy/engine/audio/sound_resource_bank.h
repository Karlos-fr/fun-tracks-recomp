#ifndef FUNTRACKS_SOUND_RESOURCE_BANK_H
#define FUNTRACKS_SOUND_RESOURCE_BANK_H

#include "base_types.h"

#define FT_SOUND_BANK_COUNT 8
#define FT_SOUND_RESOURCE_COUNT 128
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

#pragma pack(push, 1)
/**
 * Début d'un fichier d'instrument Gravis Ultrasound (.PAT, « GF1PATCH110 ») jusqu'à la fin de
 * l'en-tête de son premier échantillon : en-tête de fichier (129 octets), d'instrument (63), de
 * couche (47), puis de l'échantillon (96). Seuls les tailles, bornes de boucle, fréquence et modes
 * sont lus.
 */
typedef struct FtGf1PatchSampleHeader {
    char signature[12];
    char gravis_id[10];
    char description[60];
    unsigned char instrument_count;
    unsigned char voice_count;
    unsigned char channel_count;
    unsigned short waveform_count;
    unsigned short master_volume;
    int32_t patch_data_size;
    unsigned char patch_reserved[36];
    unsigned char instrument_header[63];  /**< Identifiant, nom, taille, nombre de couches. */
    unsigned char layer_header[47];       /**< Doublon, couche, taille, nombre d'échantillons. */
    char wave_name[7];
    unsigned char fractions;
    int32_t data_byte_count;                 /**< +0xF7 */
    int32_t loop_start_bytes;
    int32_t loop_end_bytes;
    unsigned short sample_rate;
    int32_t low_frequency;                   /**< +0x105 */
    int32_t high_frequency;
    int32_t root_frequency;
    short tune;
    unsigned char balance;
    unsigned char envelope_rates[6];
    unsigned char envelope_offsets[6];
    unsigned char tremolo_sweep;
    unsigned char tremolo_rate;
    unsigned char tremolo_depth;
    unsigned char vibrato_sweep;
    unsigned char vibrato_rate;
    unsigned char vibrato_depth;
    unsigned char modes;                  /**< +0x126 : 16 bits, non signé, boucle... */
    short scale_frequency;
    short scale_factor;
    unsigned char sample_reserved[36];
} FtGf1PatchSampleHeader;
#pragma pack(pop)
typedef char FtGf1PatchSampleHeaderSizeCheck[sizeof(FtGf1PatchSampleHeader) == 335 ? 1 : -1];

/** En-tête d'un échantillon d'instrument FastTracker 2 (.XI), 40 octets. */
typedef struct FtXiSampleHeader {
    int32_t data_byte_count;
    int32_t loop_start_bytes;
    int32_t loop_length_bytes;
    unsigned char volume;
    signed char finetune;
    char sample_flags;                    /**< +0x0E : type de boucle, 16 bits. */
    unsigned char panning;
    signed char relative_note;
    unsigned char reserved;
    char name[22];
} FtXiSampleHeader;
typedef char FtXiSampleHeaderSizeCheck[sizeof(FtXiSampleHeader) == 40 ? 1 : -1];

typedef struct FtWaveRiffHeader {
    uint32_t riff_id;
    int32_t riff_size;
    uint32_t wave_id;
} FtWaveRiffHeader;

typedef struct FtWaveChunkHeader {
    uint32_t id;
    int32_t size;
} FtWaveChunkHeader;

typedef struct FtWavePcmFormat {
    unsigned short format_tag;
    unsigned short channel_count;
    uint32_t sample_rate;
    uint32_t average_bytes_per_second;
    unsigned short block_alignment;
    unsigned short bits_per_sample;
} FtWavePcmFormat;

typedef struct FtWaveSamplerChunkPrefix {
    uint32_t manufacturer;
    uint32_t product;
    uint32_t sample_period;
    uint32_t unity_note;
    uint32_t pitch_fraction;
    uint32_t smpte_format;
    uint32_t smpte_offset;
    uint32_t loop_count;
    uint32_t sampler_data_size;
    uint32_t loop_identifier;
    uint32_t loop_type;
    uint32_t loop_start;
    uint32_t loop_end;
    uint32_t loop_fraction;
    uint32_t loop_play_count;
    unsigned char remaining_prefix[24];
} FtWaveSamplerChunkPrefix;

typedef struct FtMsvcFindData32 {
    uint32_t attributes_00;
    int32_t creation_time_04;
    int32_t access_time_08;
    int32_t write_time_0c;
    uint32_t size_10;
    char name_14[260];
} FtMsvcFindData32;

typedef struct FtWaveFormatChunk {
    FtWaveChunkHeader header;
    FtWavePcmFormat payload;
} FtWaveFormatChunk;
typedef struct FtWaveFactChunk {
    FtWaveChunkHeader header;
    int32_t sample_count;
} FtWaveFactChunk;
typedef struct FtWaveSamplerChunk {
    FtWaveChunkHeader header;
    FtWaveSamplerChunkPrefix payload;
} FtWaveSamplerChunk;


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

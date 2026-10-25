#ifndef FUNTRACKS_SOUND_RESOURCE_BANK_H
#define FUNTRACKS_SOUND_RESOURCE_BANK_H

#include "base_types.h"

#define FT_SOUND_BANK_COUNT 8
#define FT_SOUND_RESOURCE_COUNT 128
#define FT_SOUND_RESOURCE_BLOCK_COUNT 128
#define FT_FIND_ATTRIBUTE_DIRECTORY 0x10

typedef struct FtSoundSampleBuffer {
    void *samples;
    long sample_count; /* +0x04 */
    long loop_start; /* +0x08 */
    long loop_length; /* +0x0C */
    unsigned char delta_magnitudes[64]; /* +0x10 */
    long bits_per_sample; /* +0x50 */
    unsigned long sample_rate; /* +0x54 */
    unsigned long block_size_q32_reciprocal; /* +0x58 */
    long delta_magnitude_bits; /* +0x5C */
} FtSoundSampleBuffer;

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
    long patch_data_size;
    unsigned char patch_reserved[36];
    unsigned char instrument_header[63];  /**< Identifiant, nom, taille, nombre de couches. */
    unsigned char layer_header[47];       /**< Doublon, couche, taille, nombre d'échantillons. */
    char wave_name[7];
    unsigned char fractions;
    long data_byte_count;                 /**< +0xF7 */
    long loop_start_bytes;
    long loop_end_bytes;
    unsigned short sample_rate;
    long low_frequency;                   /**< +0x105 */
    long high_frequency;
    long root_frequency;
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
    long data_byte_count;
    long loop_start_bytes;
    long loop_length_bytes;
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
    unsigned long riff_id;
    long riff_size;
    unsigned long wave_id;
} FtWaveRiffHeader;

typedef struct FtWaveChunkHeader {
    unsigned long id;
    long size;
} FtWaveChunkHeader;

typedef struct FtWavePcmFormat {
    unsigned short format_tag;
    unsigned short channel_count;
    unsigned long sample_rate;
    unsigned long average_bytes_per_second;
    unsigned short block_alignment;
    unsigned short bits_per_sample;
} FtWavePcmFormat;

typedef struct FtWaveSamplerChunkPrefix {
    unsigned long manufacturer;
    unsigned long product;
    unsigned long sample_period;
    unsigned long unity_note;
    unsigned long pitch_fraction;
    unsigned long smpte_format;
    unsigned long smpte_offset;
    unsigned long loop_count;
    unsigned long sampler_data_size;
    unsigned long loop_identifier;
    unsigned long loop_type;
    unsigned long loop_start;
    unsigned long loop_end;
    unsigned long loop_fraction;
    unsigned long loop_play_count;
    unsigned char remaining_prefix[24];
} FtWaveSamplerChunkPrefix;

typedef struct FtMsvcFindData32 {
    unsigned long attributes_00;
    long creation_time_04;
    long access_time_08;
    long write_time_0c;
    unsigned long size_10;
    char name_14[260];
} FtMsvcFindData32;

typedef struct FtWaveFormatChunk {
    FtWaveChunkHeader header;
    FtWavePcmFormat payload;
} FtWaveFormatChunk;
typedef struct FtWaveFactChunk {
    FtWaveChunkHeader header;
    long sample_count;
} FtWaveFactChunk;
typedef struct FtWaveSamplerChunk {
    FtWaveChunkHeader header;
    FtWaveSamplerChunkPrefix payload;
} FtWaveSamplerChunk;


unsigned long ft_audio_compute_unsigned_q32_reciprocal(unsigned long divisor);

FtAddress32 ft_audio_initialize_sound_resource_bank_table(void);

long ft_audio_release_all_sound_resource_banks(void);

long ft_audio_load_gf1_patch_sound_resource(
    const char *file_name, long bank_index,
    long block_index, long allocation_index);

long ft_audio_load_xi_sound_resource(
    const char *file_name,
    long bank_index,
    long block_index,
    long allocation_index);

long ft_audio_load_raw8_sound_resource(
    const char *file_name,
    long bank_index,
    long block_index,
    long allocation_index);

long ft_audio_load_wave_sound_resource(const char *file_name,
    long bank_index, long block_index, long allocation_index);

long ft_audio_release_sound_resource_bank(long bank_index);

long ft_audio_release_sound_resource_block_by_index(
    long bank_index,
    long block_index);

long ft_audio_release_sound_resource_allocation_by_index(
    long bank_index,
    long block_index,
    long allocation_index);

long ft_audio_load_sound_resource_directory_slot(
    const char *directory_path,
    long bank_index,
    long resource_index);

long ft_audio_load_sound_resource_bank_directory(
    const char *base_path,
    long bank_index);

FtAddress32 ft_audio_resolve_sound_resource(
    unsigned long bank_index,
    unsigned long block_index,
    unsigned long resource_index);

FtSoundSampleBuffer *ft_audio_allocate_sound_sample_buffer(unsigned long data_size);

long ft_audio_store_sound_resource_allocation(
    long bank_index,
    long block_index,
    long allocation_index,
    FtAddress32 allocation);

long ft_audio_reset_sound_resource_bank(long bank_index);

long ft_audio_reset_sound_resource_block(long first_index, long second_index);

long ft_audio_release_sound_resource_block(FtAddress32 block);

long ft_audio_free_memory_and_return_success(FtAddress32 allocation);

long ft_audio_toggle_pcm_sample_sign_bits(FtSoundSampleBuffer *buffer);

long ft_audio_build_pcm_delta_magnitude_table(FtSoundSampleBuffer *sample);

/* Storage stays with the existing contiguous global_data_links owner. */
extern FtAddress32 g_sound_resource_bank_table_anchor[8];


#endif

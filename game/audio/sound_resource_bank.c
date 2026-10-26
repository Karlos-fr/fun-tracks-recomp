/* Audit 2026-10-17: reconstructed bodies 0x00458370-0x004597CF inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Sound bank tables, file loaders and PCM sample preparation.
 *
 * Probable original compilation unit: 0x00458370-0x004597CF
 * The original object boundary and complete linkage remain unproven.
 */
#include "game/audio/sound_resource_bank.h"
#include "game/math/fixed_point.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>

#include "game/audio/sound_file.h"
#include "game/io/le_reader.h"



/* Origine : 0x0050F528 g_FtSoundResourceBankTableAnchor. */
FtSoundResourceBank *g_sound_resource_bank_table_anchor[FT_SOUND_BANK_COUNT];

/* Origine : 0x00458370 ComputeUnsignedQ32Reciprocal. */
/*
 * Computes the low Q32 reciprocal word with the original two DIV operations.
 *
 * Parameters: divisor: unsigned divisor; zero traps in the original, one returns zero.
 * Returns: low 32 bits of the quotient.
 */
uint32_t ft_audio_compute_unsigned_q32_reciprocal(uint32_t divisor)
{
    /* Recomp (étape 8.1) : calcul en C (game/math/fixed_point.c). */
    return ft_math_q32_reciprocal(divisor);
}

/* Origine : 0x00458390 InitializeSoundResourceBankTable. */
/* Vide les huit banques. Rend la table des banques. */
FtSoundResourceBank **ft_audio_initialize_sound_resource_bank_table(void)
{
    int32_t index;

    for (index = 0; index < FT_SOUND_BANK_COUNT; ++index) {
        g_sound_resource_bank_table_anchor[index] = 0;
    }
    return g_sound_resource_bank_table_anchor;
}

/* Origine : 0x004583B0 ReleaseAllSoundResourceBanks. */
/*
 * Releases every populated sound bank.
 *
 * Parameters: none.
 * Returns: one.
 */
int32_t ft_audio_release_all_sound_resource_banks(void)
{
    int32_t bank_index;

    for (bank_index = 0; bank_index < 8; ++bank_index) {
        if (g_sound_resource_bank_table_anchor[bank_index] != 0) {
            (void)ft_audio_release_sound_resource_bank(bank_index);
        }
    }
    return 1;
}

/* Origine : 0x004583E0 LoadGf1PatchSoundResource. */
/*
 * Loads a GF1PATCH110 sample and publishes its loop and PCM metadata.
 *
 * Parameters: file_name: input path; bank_index, block_index, allocation_index: destination slot.
 * Returns: one on success, zero on an observed failure path.
 */
int32_t ft_audio_load_gf1_patch_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index)
{
    char expected_signature[12];
    uint8_t header_bytes[FT_SOUND_FILE_GF1_HEADER_SIZE];
    FtSoundFileGf1 header;
    FtSoundSampleBuffer *sample;
    FILE *stream;
    int32_t data_byte_count;

    memcpy(expected_signature, "GF1PATCH110", sizeof(expected_signature));
    stream = fopen(file_name, "rb");
    if (stream == 0) {
        return 0;
    }

    /* Recomp (étape 8.4) : en-tête lu en octets puis champ par champ (game/audio/sound_file.c). */
    if (fread(header_bytes, sizeof(header_bytes), 1, stream) == 0) {
        (void)fclose(stream);
        return 0;
    }
    ft_sound_file_read_gf1(header_bytes, &header);
    /* « GF1PATCH110 » suivi d'un zéro (l'original comparait par strcmp). */
    if (memcmp(expected_signature, header.signature, sizeof(expected_signature)) != 0) {
        (void)fclose(stream);
        return 0;
    }
    data_byte_count = header.data_byte_count;
    sample = ft_audio_allocate_sound_sample_buffer((uint32_t)data_byte_count);
    if (sample == 0) {
        (void)fclose(stream);
        return 0;
    }

    if (data_byte_count != (int32_t)fread(sample->samples, 1, (uint32_t)data_byte_count, stream)) {
        (void)ft_audio_free_memory_and_return_success(sample);
        (void)fclose(stream);
        return 0;
    }
    if (fclose(stream) != 0) {
        (void)ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    sample->sample_count = data_byte_count;
    sample->loop_start = header.loop_start_bytes;
    sample->loop_length = header.loop_end_bytes - sample->loop_start;
    /* Mode bit 0: 16-bit samples. */
    sample->bits_per_sample = 8 + (header.modes & 1) * 8;
    sample->sample_rate = header.sample_rate;
    if (sample->bits_per_sample == 16) {
        sample->sample_count /= 2;
        sample->loop_start /= 2;
        sample->loop_length /= 2;
    }
    if ((header.modes & 2) != 0) {
        (void)ft_audio_toggle_pcm_sample_sign_bits(sample);
    }
    (void)ft_audio_build_pcm_delta_magnitude_table(sample);
    if (sample->loop_length == 0) {
        sample->loop_length = sample->sample_count - sample->loop_start;
    }
    if (ft_audio_store_sound_resource_allocation(
            bank_index, block_index, allocation_index, sample) == 0) {
        (void)ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    return 1;
}

/* Origine : 0x00458600 LoadXiSoundResource. */
/*
 * Loads and delta-decodes the first XI sample.
 *
 * Parameters: file_name: input path; bank_index, block_index, allocation_index: destination slot.
 * Returns: one on success, zero on an observed failure path.
 */
int32_t ft_audio_load_xi_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index)
{
    uint8_t header_bytes[FT_SOUND_FILE_XI_HEADER_SIZE];
    FtSoundFileXi header;
    FtSoundSampleBuffer *sample;
    FILE *stream;
    int32_t data_byte_count;
    int32_t bytes_read;
    int32_t index;

    stream = fopen(file_name, "rb");
    if (stream == 0) {
        return 0;
    }

    if (fseek(stream, FT_SOUND_FILE_XI_HEADER_OFFSET, 0) != 0) {
        (void)fclose(stream);
        return 0;
    }

    if (fread(header_bytes, sizeof(header_bytes), 1, stream) == 0) {
        (void)fclose(stream);
        return 0;
    }
    ft_sound_file_read_xi(header_bytes, &header);

    data_byte_count = header.data_byte_count;
    sample = ft_audio_allocate_sound_sample_buffer((uint32_t)data_byte_count);
    if (sample == 0) {
        (void)fclose(stream);
        return 0;
    }

    bytes_read = fread(
        sample->samples,
        1,
        (uint32_t)data_byte_count,
        stream);
    if (data_byte_count != bytes_read) {
        (void)ft_audio_free_memory_and_return_success(sample);
        (void)fclose(stream);
        return 0;
    }

    if (fclose(stream) != 0) {
        (void)ft_audio_free_memory_and_return_success(sample);
        return 0;
    }

    sample->sample_count = data_byte_count;
    sample->loop_start = header.loop_start_bytes;
    sample->loop_length = header.loop_length_bytes;
    sample->bits_per_sample = ((header.sample_flags & 0x10) >> 1) + 8;
    sample->sample_rate = 22050;

    if (sample->bits_per_sample == 16) {
        sample->sample_count /= 2;
        sample->loop_start /= 2;
        sample->loop_length /= 2;
    }

    /* XI samples are stored as deltas. */
    if (sample->bits_per_sample == 8) {
        unsigned char accumulated_sample;
        unsigned char *samples;

        accumulated_sample = 0;
        samples = sample->samples;
        for (index = 0; index < sample->sample_count; ++index) {
            accumulated_sample = (unsigned char)(accumulated_sample + samples[index]);
            samples[index] = accumulated_sample;
        }
    } else if (sample->bits_per_sample == 16) {
        unsigned short accumulated_sample;
        unsigned short *samples;

        accumulated_sample = 0;
        samples = (unsigned short *)sample->samples;
        for (index = 0; index < sample->sample_count; ++index) {
            accumulated_sample = (unsigned short)(accumulated_sample + *samples);
            *samples = accumulated_sample;
            ++samples;
        }
    }

    (void)ft_audio_build_pcm_delta_magnitude_table(sample);
    if (sample->loop_length == 0) {
        sample->loop_length = sample->sample_count - sample->loop_start;
    }

    if (ft_audio_store_sound_resource_allocation(
            bank_index,
            block_index,
            allocation_index,
            sample) == 0) {
        (void)ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    return 1;
}

/* Origine : 0x004587D0 LoadRaw8SoundResource. */
/*
 * Loads raw 8-bit PCM into a sound slot at 22050 Hz.
 *
 * Parameters: file_name: input path; bank_index, block_index, allocation_index: destination slot.
 * Returns: one on success, zero on an observed failure path.
 */
int32_t ft_audio_load_raw8_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index)
{
    FtSoundSampleBuffer *sample;
    FILE *stream;
    int32_t file_handle;
    int32_t data_byte_count;
    int32_t bytes_read;

    file_handle = open(file_name, 0x8000);
    if (file_handle == -1) {
        return 0;
    }

    data_byte_count = filelength(file_handle);
    (void)close(file_handle);
    if (file_handle == 0) {
        return 0;
    }

    sample = ft_audio_allocate_sound_sample_buffer((uint32_t)data_byte_count);
    if (sample == 0) {
        return 0;
    }

    stream = fopen(file_name, "rb");
    if (stream == 0) {
        (void)ft_audio_free_memory_and_return_success(sample);
        return 0;
    }

    bytes_read = (int32_t)fread(sample->samples, 1, (uint32_t)data_byte_count, stream);
    if (data_byte_count != bytes_read) {
        (void)ft_audio_free_memory_and_return_success(sample);
        (void)fclose(stream);
        return 0;
    }

    if (fclose(stream) != 0) {
        (void)ft_audio_free_memory_and_return_success(sample);
        return 0;
    }

    sample->sample_count = data_byte_count;
    sample->loop_start = 0;
    sample->loop_length = data_byte_count;
    sample->bits_per_sample = 8;
    sample->sample_rate = 22050;

    (void)ft_audio_build_pcm_delta_magnitude_table(sample);
    if (sample->loop_length == 0) {
        sample->loop_length = sample->sample_count - sample->loop_start;
    }

    if (ft_audio_store_sound_resource_allocation(
            bank_index,
            block_index,
            allocation_index,
            sample) == 0) {
        (void)ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    return 1;
}

/* Failure checks of the chunk loop: close the file (and free the sample). */
#define FT_WAVE_CLOSE_IF(failed) \
    do { if (failed) { fclose(stream); return 0; } } while (0)
#define FT_WAVE_FREE_CLOSE_IF(failed) \
    do { if (failed) { ft_audio_free_memory_and_return_success(sample); fclose(stream); return 0; } } while (0)

/* Origine : 0x00458900 LoadWaveSoundResource. */
/* Read RIFF chunks and publish mono PCM sample metadata.
 * Parameters: file_name and bank/block/allocation slot indices.
 * Returns: 1 on successful publication, 0 on the observed failure paths.
 */
int32_t ft_audio_load_wave_sound_resource(const char *file_name,
    int32_t bank_index, int32_t block_index, int32_t allocation_index)
{
    uint8_t riff_bytes[12];
    uint8_t chunk_bytes[8];
    uint8_t format_bytes[FT_SOUND_FILE_WAVE_FORMAT_SIZE];
    uint8_t sampler_bytes[FT_SOUND_FILE_WAVE_SAMPLER_SIZE];
    uint8_t fact_bytes[4];
    uint32_t riff_id, wave_id, chunk_id;
    int32_t riff_size, chunk_size;
    uint32_t format_id, sampler_id;
    FtSoundFileWaveFormat format;
    FtSoundFileWaveLoop sampler;
    int32_t consumed;
    FtSoundSampleBuffer *sample;
    int32_t data_size;
    FILE *stream;
    int32_t retained_size;
    int32_t rounded_bits;
    int32_t *loop_start;
    int32_t *loop_length;

    /* data_size is only assigned by the data chunk (no sample without it). */
    consumed = 0;
    sample = 0;
    /* Recomp (étape 8.4) : blocs lus en octets puis champ par champ (game/audio/sound_file.c).
     * L'original n'initialisait que l'octet bas de l'identifiant du bloc « fmt ». */
    format_id = 0;
    sampler_id = 0;
    memset(&format, 0, sizeof(format));
    memset(&sampler, 0, sizeof(sampler));
    stream = fopen(file_name, "rb");
    if (!stream) return 0;
    if (fread(riff_bytes, 1, 12, stream) != 12) {
        fclose(stream);
        return 0;
    }
    riff_id = ft_le_u32_at(riff_bytes, 0);
    riff_size = (int32_t)ft_le_u32_at(riff_bytes, 4);
    wave_id = ft_le_u32_at(riff_bytes, 8);
    if (riff_id != FT_SOUND_FILE_RIFF_ID || wave_id != FT_SOUND_FILE_WAVE_ID) {
        goto invalid_riff;
    }
    while (riff_size - 4 > consumed) {
        FT_WAVE_CLOSE_IF(fread(chunk_bytes, 8, 1, stream) != 1);
        chunk_id = ft_le_u32_at(chunk_bytes, 0);
        chunk_size = (int32_t)ft_le_u32_at(chunk_bytes, 4);
        consumed += 8;
        switch (chunk_id) {
        default:
            FT_WAVE_CLOSE_IF(fseek(stream, chunk_size, 1));
            break;
        case FT_SOUND_FILE_FMT_ID:
            format_id = chunk_id;
            FT_WAVE_CLOSE_IF(fread(format_bytes, 16, 1, stream) != 1);
            ft_sound_file_read_wave_format(format_bytes, &format);
            FT_WAVE_CLOSE_IF(chunk_size > 16 && fseek(stream, chunk_size - 16, 1) != 0);
            break;
        case FT_SOUND_FILE_DATA_ID:
            data_size = chunk_size;
            sample = ft_audio_allocate_sound_sample_buffer(data_size);
            /* Allocation failure has no fclose in the original. */
            if (!sample) return 0;
            FT_WAVE_FREE_CLOSE_IF(fread(sample->samples, 1, data_size, stream) !=
                                  (uint32_t)data_size);
            break;
        case FT_SOUND_FILE_SMPL_ID:
            sampler_id = chunk_id;
            retained_size = chunk_size;
            if (retained_size > FT_SOUND_FILE_WAVE_SAMPLER_SIZE) retained_size = FT_SOUND_FILE_WAVE_SAMPLER_SIZE;
            FT_WAVE_CLOSE_IF(fread(sampler_bytes, retained_size, 1, stream) != 1);
            /* Un bloc court laisse à 0 les champs qu'il ne contient pas (l'original y gardait
             * le contenu précédent de la pile). */
            ft_sound_file_read_wave_loop(sampler_bytes, retained_size > 0 ? (size_t)retained_size : 0, &sampler);
            FT_WAVE_CLOSE_IF(chunk_size > FT_SOUND_FILE_WAVE_SAMPLER_SIZE &&
                             fseek(stream, chunk_size - FT_SOUND_FILE_WAVE_SAMPLER_SIZE, 1) != 0);
            break;
        case FT_SOUND_FILE_FACT_ID:
            /* Nombre d'échantillons, jamais utilisé. */
            FT_WAVE_CLOSE_IF(fread(fact_bytes, 4, 1, stream) != 1);
            FT_WAVE_CLOSE_IF(chunk_size > 4 && fseek(stream, chunk_size - 4, 1) != 0);
            break;
        }
        consumed += chunk_size;
        /* Signed remainder is intentional; negative odd values do not pad. */
        if (consumed % 2 == 1) {
            FT_WAVE_CLOSE_IF(fseek(stream, 1, 1));
            ++consumed;
        }
    }
    if (fclose(stream)) return 0;
    if (!sample) return 0;
    if (format_id != FT_SOUND_FILE_FMT_ID) {
        ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    if (format.format_tag != 1) {
        ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    if (format.channel_count != 1) {
        ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    sample->sample_rate = format.sample_rate;
    rounded_bits = ((short)format.bits_per_sample + 7) & 248;
    sample->bits_per_sample = rounded_bits;
    sample->sample_count = (data_size * 8) / rounded_bits;
    if (sampler_id == FT_SOUND_FILE_SMPL_ID && sampler.loop_count != 0) {
        loop_start = &sample->loop_start;
        *loop_start = (int32_t)sampler.loop_start;
        loop_length = &sample->loop_length;
        *loop_length = (int32_t)(sampler.loop_end - sampler.loop_start);
    } else {
        loop_start = &sample->loop_start;
        loop_length = &sample->loop_length;
        *loop_start = 0;
        *loop_length = sample->sample_count;
    }
    if (sample->bits_per_sample == 8) ft_audio_toggle_pcm_sample_sign_bits(sample);
    ft_audio_build_pcm_delta_magnitude_table(sample);
    if (*loop_length == 0) *loop_length = sample->sample_count - *loop_start;
    if (!ft_audio_store_sound_resource_allocation(bank_index, block_index, allocation_index, sample)) {
        ft_audio_free_memory_and_return_success(sample);
        return 0;
    }
    return 1;
invalid_riff:
    fclose(stream);
    return 0;
}

/* Origine : 0x00458DE0 ReleaseSoundResourceBank. */
/* Libère les blocs d'une banque (0 à 7), puis la banque. Rend 1, ou 0 sans banque. */
int32_t ft_audio_release_sound_resource_bank(int32_t bank_index)
{
    FtSoundResourceBank *bank;
    int32_t block_index;

    if (bank_index < 0 || bank_index > 7) {
        return 0;
    }
    bank = g_sound_resource_bank_table_anchor[bank_index];
    if (bank == 0) {
        return 0;
    }
    for (block_index = 0; block_index < FT_SOUND_RESOURCE_BLOCK_COUNT; ++block_index) {
        if (bank->blocks[block_index] != 0) {
            (void)ft_audio_release_sound_resource_block(bank->blocks[block_index]);
        }
    }
    free(bank);
    g_sound_resource_bank_table_anchor[bank_index] = 0;
    return 1;
}

/* Origine : 0x00458E50 ReleaseSoundResourceBlockByIndex. */
/* Libère un bloc (banque 0 à 7, bloc 0 à 127) et vide sa place. Rend 1, ou 0 sans bloc. */
int32_t ft_audio_release_sound_resource_block_by_index(
    int32_t bank_index,
    int32_t block_index)
{
    FtSoundResourceBank *bank;

    if (bank_index < 0 || bank_index > 7 ||
        block_index < 0 || block_index > 127) {
        return 0;
    }
    bank = g_sound_resource_bank_table_anchor[bank_index];
    if (bank == 0 || bank->blocks[block_index] == 0) {
        return 0;
    }
    if (ft_audio_release_sound_resource_block(bank->blocks[block_index]) == 0) {
        return 0;
    }
    bank->blocks[block_index] = 0;
    return 1;
}

/* Origine : 0x00458EB0 ReleaseSoundResourceAllocationByIndex. */
/* Libère un son (banque 0 à 7, bloc 0 à 127, son 0 à 15) et vide sa place. Rend 1, ou 0 sans son. */
int32_t ft_audio_release_sound_resource_allocation_by_index(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index)
{
    FtSoundResourceBank *bank;
    FtSoundResourceBlock *block;

    if (bank_index < 0 || bank_index > 7 ||
        block_index < 0 || block_index > 127 ||
        allocation_index < 0 || allocation_index > 15) {
        return 0;
    }
    bank = g_sound_resource_bank_table_anchor[bank_index];
    if (bank == 0) {
        return 0;
    }
    block = bank->blocks[block_index];
    if (block == 0 || block->resources[allocation_index] == 0) {
        return 0;
    }
    if (ft_audio_free_memory_and_return_success(block->resources[allocation_index]) == 0) {
        return 0;
    }
    block->resources[allocation_index] = 0;
    return 1;
}

/* Origine : 0x00458F30 LoadSoundResourceDirectorySlot. */
/* Loads numbered sound files from a directory into one bank/resource slot.
 * Parameters: directory path, bank 0..7 and resource 0..127.
 * Returns: zero for invalid indices or a failed loader; otherwise one, including an
 * empty/failed directory search. Loader failure returns without closing.
 */
int32_t ft_audio_load_sound_resource_directory_slot(
    const char *directory_path,
    int32_t bank_index,
    int32_t resource_index)
{
    char wildcard_suffix[5];
    char extension[20];
    char path[256];
    struct _finddata_t find_data;
    int32_t search_handle;
    int32_t find_status;
    int32_t allocation_index;
    int32_t name_index;
    int32_t dot_index;
    int32_t bank;
    int32_t path_length;


    memcpy(wildcard_suffix, "\\*.*", 5);
    bank = bank_index;
    if (bank < 0 || bank > 7 ||
        resource_index < 0 || resource_index > 127)
        return 0;

    (void)ft_audio_release_sound_resource_block_by_index(bank, resource_index);

    strcpy(path, directory_path);
    path_length = 0;
    while (path[path_length] != 0)
        ++path_length;
    if (path[path_length - 1] == '\\')
        --path_length;
    /* "\\*.*": four characters, then the terminating NUL. */
    memcpy(path + path_length, wildcard_suffix, 4);
    path[path_length + 4] = 0;

    /* find_status follows the _findnext convention: 0 while a file is found, -1 at the end. */
    search_handle = _findfirst(path, &find_data);
    if (search_handle == -1)
        find_status = -1;
    else
        find_status = 0;

    while (find_status == 0) {
        if ((find_data.attrib & 0x16) == 0 &&
            find_data.name[0] >= '0' &&
            find_data.name[0] <= '9') {
            allocation_index = 0;
            name_index = 0;
            while (find_data.name[name_index] >= '0' &&
                   find_data.name[name_index] <= '9') {
                allocation_index = allocation_index * 10 +
                    (find_data.name[name_index] - '0');
                ++name_index;
            }

            strcpy(path, directory_path);
            path_length = 0;
            while (path[path_length] != 0)
                ++path_length;
            if (path[path_length - 1] != '\\') {
                path[path_length] = '\\';
                path[path_length + 1] = 0;
            }
            strcat(path, find_data.name);

            dot_index = 0;
            while (find_data.name[dot_index] != '.') {
                if (find_data.name[dot_index] == 0)
                    break;
                ++dot_index;
            }
            strcpy(extension, find_data.name + dot_index);
            (void)strupr(extension);

            /* Original fixed CMPSB counts include each extension's NUL. */
            if (memcmp(extension, ".WAV", 5) == 0) {
                if (ft_audio_load_wave_sound_resource(path, bank,
                        resource_index, allocation_index) != 1)
                    return 0;
            } else if (memcmp(extension, ".PAT", 5) == 0) {
                if (ft_audio_load_gf1_patch_sound_resource(path, bank,
                        resource_index, allocation_index) != 1)
                    return 0;
            } else if (memcmp(extension, ".RW8", 5) == 0) {
                if (ft_audio_load_raw8_sound_resource(path, bank,
                        resource_index, allocation_index) != 1)
                    return 0;
            } else if (memcmp(extension, ".XI", 4) == 0) {
                if (ft_audio_load_xi_sound_resource(path, bank,
                        resource_index, allocation_index) != 1)
                    return 0;
            }
        }
        find_status = _findnext(search_handle, &find_data);
    }

    (void)_findclose(search_handle);
    return 1;
}

/* Origine : 0x00459270 LoadSoundResourceBankDirectory. */
/* Loads sound resource subdirectories for bank 0..7.
 * Parameters: base_path and bank index.
 * Returns: zero for an invalid bank, otherwise one, including failed/empty searches.
 * Individual directory loader return values are ignored, as in the original.
 */
int32_t ft_audio_load_sound_resource_bank_directory(
    const char *base_path,
    int32_t bank_index)
{
    char wildcard_suffix[5];
    char path[256];
    struct _finddata_t find_data;
    int32_t search_handle;
    int32_t find_status;
    int32_t name_index;
    int32_t resource_index;
    int32_t path_length;

    memcpy(wildcard_suffix, "\\*.*", 5);
    if (bank_index < 0 || bank_index > 7)
        return 0;

    (void)ft_audio_release_sound_resource_bank(bank_index);

    strcpy(path, base_path);
    path_length = 0;
    while (path[path_length] != 0)
        ++path_length;
    if (path[path_length - 1] == '\\')
        --path_length;
    memcpy(path + path_length, wildcard_suffix, 4);
    path[path_length + 4] = 0;

    /* find_status follows the _findnext convention: 0 while a file is found, -1 at the end. */
    search_handle = _findfirst(path, &find_data);
    if (search_handle == -1)
        find_status = -1;
    else
        find_status = 0;

    while (find_status == 0) {
        if ((find_data.attrib & FT_FIND_ATTRIBUTE_DIRECTORY) != 0 &&
            find_data.name[0] != '.') {
            resource_index = 0;
            name_index = 0;
            while (find_data.name[name_index] >= '0' &&
                   find_data.name[name_index] <= '9') {
                resource_index = resource_index * 10 +
                    (find_data.name[name_index] - '0');
                ++name_index;
            }

            strcpy(path, base_path);
            path_length = 0;
            while (path[path_length] != 0)
                ++path_length;
            if (path[path_length - 1] != '\\') {
                path[path_length] = '\\';
                path[path_length + 1] = 0;
            }
            strcat(path, find_data.name);
            (void)ft_audio_load_sound_resource_directory_slot(
                path, bank_index, resource_index);
        }
        find_status = _findnext(search_handle, &find_data);
    }

    (void)_findclose(search_handle);
    return 1;
}

/* Origine : 0x00459460 ResolveSoundResource. */
/* Son d'une banque, d'un bloc et d'un rang (indices non vérifiés), ou 0. */
FtSoundSampleBuffer *ft_audio_resolve_sound_resource(
    uint32_t bank_index,
    uint32_t block_index,
    uint32_t resource_index)
{
    FtSoundResourceBank *bank = g_sound_resource_bank_table_anchor[bank_index];

    if (bank == 0 || bank->blocks[block_index] == 0) {
        return 0;
    }
    return bank->blocks[block_index]->resources[resource_index];
}

/* Origine : 0x00459490 AllocateSoundSampleBuffer. */
/*
 * Allocates a 96-byte sample descriptor followed by PCM storage.
 *
 * Parameters: data_size: requested PCM byte count.
 * Returns: descriptor; original immediately dereferences the allocation result.
 */
FtSoundSampleBuffer *ft_audio_allocate_sound_sample_buffer(uint32_t data_size)
{
    FtSoundSampleBuffer *sample;

    sample = (FtSoundSampleBuffer *)
        malloc(data_size + sizeof(FtSoundSampleBuffer));
    sample->samples = sample + 1;
    sample->loop_start = 0;
    return sample;
}

/* Origine : 0x004594B0 StoreSoundResourceAllocation. */
/* Range un son à sa place (la banque et le bloc sont créés au besoin), en libérant le précédent.
 * Rend 1, ou 0 si une table n'a pu être allouée. */
int32_t ft_audio_store_sound_resource_allocation(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index,
    FtSoundSampleBuffer *allocation)
{
    FtSoundSampleBuffer **slot;

    if (g_sound_resource_bank_table_anchor[bank_index] == 0) {
        if (ft_audio_reset_sound_resource_bank(bank_index) == 0) {
            return 0;
        }
    }
    if (g_sound_resource_bank_table_anchor[bank_index]->blocks[block_index] == 0) {
        if (ft_audio_reset_sound_resource_block(bank_index, block_index) == 0) {
            return 0;
        }
    }
    slot = &g_sound_resource_bank_table_anchor[bank_index]->blocks[block_index]->resources[allocation_index];
    if (*slot != 0) {
        (void)ft_audio_free_memory_and_return_success(*slot);
    }
    *slot = allocation;
    return 1;
}

/* Origine : 0x00459520 ResetSoundResourceBank. */
/* Crée une banque vide, ou vide la banque existante. Rend 1, ou 0 si l'allocation échoue. */
int32_t ft_audio_reset_sound_resource_bank(int32_t bank_index)
{
    FtSoundResourceBank *bank = g_sound_resource_bank_table_anchor[bank_index];
    int32_t block_index;

    if (bank == 0) {
        bank = (FtSoundResourceBank *)malloc(sizeof(FtSoundResourceBank));
        if (bank == 0) {
            return 0;
        }
        g_sound_resource_bank_table_anchor[bank_index] = bank;
    } else {
        for (block_index = 0; block_index < FT_SOUND_RESOURCE_BLOCK_COUNT; ++block_index) {
            if (bank->blocks[block_index] != 0) {
                (void)ft_audio_release_sound_resource_block(bank->blocks[block_index]);
            }
        }
    }
    memset(bank, 0, sizeof(FtSoundResourceBank));
    return 1;
}

/* Origine : 0x00459580 ResetSoundResourceBlock. */
/* Crée un bloc vide (et sa banque au besoin), ou vide le bloc existant. Rend 1, ou 0 si l'allocation
 * échoue. Bizarrerie d'origine : vider un bloc existant y lisait 128 sons au lieu de 16 (au-delà de
 * son allocation) ; le recomp en lit 16. */
int32_t ft_audio_reset_sound_resource_block(int32_t first_index, int32_t second_index)
{
    FtSoundResourceBank *bank;
    FtSoundResourceBlock *block;
    int32_t index;

    if (g_sound_resource_bank_table_anchor[first_index] == 0) {
        ft_audio_reset_sound_resource_bank(first_index);
    }
    bank = g_sound_resource_bank_table_anchor[first_index];
    block = bank->blocks[second_index];
    if (block == 0) {
        block = (FtSoundResourceBlock *)malloc(sizeof(FtSoundResourceBlock));
        if (block == 0) {
            return 0;
        }
        bank->blocks[second_index] = block;
    } else {
        for (index = 0; index < FT_SOUND_BLOCK_RESOURCE_COUNT; ++index) {
            if (block->resources[index] != 0) {
                ft_audio_free_memory_and_return_success(block->resources[index]);
            }
        }
    }
    for (index = 0; index < FT_SOUND_BLOCK_RESOURCE_COUNT; ++index) {
        block->resources[index] = 0;
    }
    return 1;
}

/* Origine : 0x00459600 ReleaseSoundResourceBlock. */
/* Libère les seize sons d'un bloc, puis le bloc. Rend 1. */
int32_t ft_audio_release_sound_resource_block(FtSoundResourceBlock *block)
{
    int32_t index;

    for (index = 0; index < FT_SOUND_BLOCK_RESOURCE_COUNT; ++index) {
        if (block->resources[index] != 0) {
            (void)ft_audio_free_memory_and_return_success(block->resources[index]);
        }
    }
    free(block);
    return 1;
}

/* Origine : 0x00459640 FreeMemoryAndReturnSuccess. */
/* Libère une allocation. Rend 1. */
int32_t ft_audio_free_memory_and_return_success(void *allocation)
{
    free(allocation);
    return 1;
}

/* Origine : 0x00459660 TogglePcmSampleSignBits. */
/*
 * Toggles sign bits of 8-bit or 16-bit PCM samples.
 *
 * Parameters: buffer: descriptor and writable PCM storage.
 * Returns: one for supported bit depth, otherwise zero.
 */
int32_t ft_audio_toggle_pcm_sample_sign_bits(FtSoundSampleBuffer *buffer)
{
    switch (buffer->bits_per_sample) {
    case 8:
    {
        unsigned char *samples;
        int32_t index;

        samples = (unsigned char *)buffer->samples;
        index = 0;
        if (buffer->sample_count <= 0) {
            goto success;
        }
        do {
            samples[index] ^= 0x80;
            ++index;
        } while (index < buffer->sample_count);
        return 1;
    }
    case 16:
    {
        short *sample;
        int32_t index;

        sample = (short *)buffer->samples;
        index = 0;
        if (buffer->sample_count > 0) {
            do {
                *sample ^= (short)0x8000;
                ++sample;
                ++index;
            } while (index < buffer->sample_count);
        }
        goto success;
    }
    default:
        return 0;
    }

success:
    return 1;
}

/* Origine : 0x004596B0 BuildPcmDeltaMagnitudeTable. */
/*
 * Builds 64 normalized magnitudes from adjacent signed PCM sample deltas.
 * Parameters: sample descriptor with 8-bit bytes or 16-bit words.
 * Returns: one; writes reciprocal, magnitude bit count and 64-byte table.
 * Original divides by block_size; preserve its caller constraint (nonzero).
 */
int32_t ft_audio_build_pcm_delta_magnitude_table(FtSoundSampleBuffer *sample)
{
    int32_t block_magnitudes[64];
    int32_t block_size;
    int32_t block_index;
    int32_t sample_index;
    int32_t difference;
    int32_t magnitude_sum;
    int32_t maximum_magnitude;
    int32_t magnitude_shift;

    block_size = (sample->sample_count - 1) / 64;
    sample->block_size_q32_reciprocal =
        ft_audio_compute_unsigned_q32_reciprocal((uint32_t)block_size);

    if (sample->bits_per_sample == 8) {
        const char *samples;
        int32_t *output;

        samples = (const char *)sample->samples;
        output = block_magnitudes;
        do {
            magnitude_sum = 0;
            if (block_size > 0) {
                sample_index = block_size;
                do {
                    difference = (int32_t)samples[0];
                    difference -= (int32_t)samples[1];
                ++samples;
                    magnitude_sum += difference < 0 ? -difference : difference;
                } while (--sample_index != 0);
            }
            *output =
                (magnitude_sum << 8) / block_size;
            ++output;
        } while (output < block_magnitudes + 64);
    } else {
        const short *samples;
        int32_t *output;

        samples = (const short *)sample->samples;
        output = block_magnitudes;
        do {
            magnitude_sum = 0;
            sample_index = 0;
            while (sample_index < block_size) {
                difference = samples[0];
                difference -= samples[1];
            ++samples;
                magnitude_sum += difference < 0 ? -difference : difference;
                ++sample_index;
            }
            *output = magnitude_sum / block_size;
            ++output;
        } while (output < block_magnitudes + 64);
    }

    maximum_magnitude = 0;
    block_index = 0;
    do {
        if (maximum_magnitude < block_magnitudes[block_index]) {
            maximum_magnitude = block_magnitudes[block_index];
        }
        ++block_index;
    } while (block_index < 64);

    magnitude_shift = 0;
    while (maximum_magnitude > 255) {
        maximum_magnitude >>= 1;
        ++magnitude_shift;
    }
    sample->delta_magnitude_bits = 8 - magnitude_shift;

    block_index = 0;
    do {
        sample->delta_magnitudes[block_index] =
            (unsigned char)(block_magnitudes[block_index] >> magnitude_shift);
        ++block_index;
    } while (block_index < 64);
    return 1;
}


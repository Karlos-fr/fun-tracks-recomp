/**
 * @file le_reader.c
 * @brief Lecture des entiers petit-boutistes des fichiers du jeu, octet par octet.
 */
#include "game/io/le_reader.h"

#include <string.h>

void ft_le_reader_init(FtLeReader *reader, const void *data, size_t size)
{
    reader->data = (const uint8_t *)data;
    reader->size = size;
    reader->position = 0;
    reader->failed = 0;
}

void ft_le_reader_seek(FtLeReader *reader, size_t position)
{
    if (position > reader->size) {
        reader->failed = 1;
        reader->position = reader->size;
        return;
    }
    reader->position = position;
}

/** @brief Rend le début des count octets suivants, ou 0 (échec) s'il n'en reste pas assez. */
static const uint8_t *take(FtLeReader *reader, size_t count)
{
    const uint8_t *bytes;

    if (reader->failed || reader->size - reader->position < count) {
        reader->failed = 1;
        return 0;
    }
    bytes = reader->data + reader->position;
    reader->position += count;
    return bytes;
}

uint16_t ft_le_u16_at(const void *data, size_t offset)
{
    const uint8_t *bytes = (const uint8_t *)data + offset;

    return (uint16_t)(bytes[0] | (bytes[1] << 8));
}

uint32_t ft_le_u32_at(const void *data, size_t offset)
{
    const uint8_t *bytes = (const uint8_t *)data + offset;

    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) | ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[3] << 24);
}

uint8_t ft_le_read_u8(FtLeReader *reader)
{
    const uint8_t *bytes = take(reader, 1);

    return bytes ? bytes[0] : 0;
}

uint16_t ft_le_read_u16(FtLeReader *reader)
{
    const uint8_t *bytes = take(reader, 2);

    return bytes ? ft_le_u16_at(bytes, 0) : 0;
}

int16_t ft_le_read_i16(FtLeReader *reader)
{
    return (int16_t)ft_le_read_u16(reader);
}

uint32_t ft_le_read_u32(FtLeReader *reader)
{
    const uint8_t *bytes = take(reader, 4);

    return bytes ? ft_le_u32_at(bytes, 0) : 0;
}

int32_t ft_le_read_i32(FtLeReader *reader)
{
    return (int32_t)ft_le_read_u32(reader);
}

float ft_le_read_f32(FtLeReader *reader)
{
    uint32_t bits = ft_le_read_u32(reader);
    float value;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

void ft_le_read_bytes(FtLeReader *reader, void *out, size_t count)
{
    const uint8_t *bytes = take(reader, count);

    if (bytes) {
        memcpy(out, bytes, count);
    } else {
        memset(out, 0, count);
    }
}

void ft_le_decode_words(void *words, size_t byte_count)
{
    uint8_t *bytes = (uint8_t *)words;
    size_t offset;

    for (offset = 0; offset + 4 <= byte_count; offset += 4) {
        int32_t value = (int32_t)ft_le_u32_at(bytes, offset);

        memcpy(bytes + offset, &value, sizeof(value));
    }
}

/**
 * @file li_chunk.h
 * @brief Blocs « LI » du script du menu animé (baltazar\\data\\test.pfm).
 *
 * Le fichier est une suite de blocs : un identifiant de 4 lettres (« li00 » à « li03 », « lixx » à
 * la fin), la taille du contenu en octets (32 bits), puis le contenu. Les nombres sont
 * petit-boutistes ; ces fonctions les lisent octet par octet, sans poser de structure sur le
 * fichier chargé.
 */
#ifndef FT_LI_CHUNK_H
#define FT_LI_CHUNK_H

#include <stdint.h>

#include "game/io/le_reader.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Taille de l'en-tête d'un bloc (identifiant et taille). */
#define FT_LI_CHUNK_HEADER_SIZE 8

/**
 * @brief Identifiant d'un bloc (quatre lettres lues en entier petit-boutiste).
 * @param chunk Bloc.
 * @return L'identifiant.
 */
static inline uint32_t ft_li_chunk_tag(const void *chunk)
{
    return ft_le_u32_at(chunk, 0);
}

/**
 * @brief Taille du contenu d'un bloc.
 * @param chunk Bloc.
 * @return La taille, en octets.
 */
static inline int32_t ft_li_chunk_payload_size(const void *chunk)
{
    return (int32_t)ft_le_u32_at(chunk, 4);
}

/**
 * @brief Premier octet du contenu d'un bloc.
 * @param chunk Bloc.
 * @return Le début du contenu.
 */
static inline const uint8_t *ft_li_chunk_payload(const void *chunk)
{
    return (const uint8_t *)chunk + FT_LI_CHUNK_HEADER_SIZE;
}

/**
 * @brief Bloc suivant.
 * @param chunk Bloc.
 * @return Le bloc suivant.
 */
static inline const uint8_t *ft_li_chunk_next(const void *chunk)
{
    return ft_li_chunk_payload(chunk) + ft_li_chunk_payload_size(chunk);
}

/**
 * @brief Entier de 16 bits signé à un octet donné du contenu.
 * @param bytes Premier octet.
 * @return L'entier.
 */
static inline int16_t ft_li_i16_at(const uint8_t *bytes)
{
    return (int16_t)ft_le_u16_at(bytes, 0);
}

#ifdef __cplusplus
}
#endif

#endif /* FT_LI_CHUNK_H */

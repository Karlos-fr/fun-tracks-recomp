/**
 * @file le_reader.h
 * @brief Lecture des fichiers du jeu : entiers petit-boutistes lus octet par octet.
 *
 * Les fichiers de 1997 rangent leurs nombres dans l'ordre du x86 (octet de poids faible d'abord).
 * Ces fonctions les lisent sans poser de structure sur les octets chargés : le résultat ne dépend
 * ni de l'ordre des octets de la machine, ni de la taille des pointeurs, ni de l'alignement. Un
 * lecteur suit sa position ; une lecture qui dépasserait la fin rend 0 et marque le lecteur en
 * échec, ce que l'appelant vérifie une fois à la fin.
 */
#ifndef FT_LE_READER_H
#define FT_LE_READER_H

#include <stddef.h>
#include <stdint.h>

/* Le code du jeu lit encore l'octet bas de certains mots décodés (genre d'une face de maillage) :
 * il suppose une machine petit-boutiste, comme toutes les cibles (x86, x64, ARM, WebAssembly). */
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error "Fun Tracks suppose une machine petit-boutiste"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Position de lecture dans un bloc d'octets chargé. */
typedef struct FtLeReader {
    const uint8_t *data; /**< Premier octet du bloc. */
    size_t size;         /**< Taille du bloc en octets. */
    size_t position;     /**< Prochain octet lu. */
    int failed;          /**< 1 dès qu'une lecture a dépassé la fin. */
} FtLeReader;

/**
 * @brief Prépare un lecteur au début d'un bloc.
 * @param reader Lecteur.
 * @param data Bloc lu.
 * @param size Taille du bloc, en octets.
 */
void ft_le_reader_init(FtLeReader *reader, const void *data, size_t size);

/**
 * @brief Place le lecteur à une position absolue (échec si elle dépasse la fin).
 * @param reader Lecteur.
 * @param position Position, en octets depuis le début du bloc.
 */
void ft_le_reader_seek(FtLeReader *reader, size_t position);


/**
 * @brief Lit un entier de 16 bits sans signe.
 * @param reader Lecteur.
 * @return L'entier, ou 0 après un échec.
 */
uint16_t ft_le_read_u16(FtLeReader *reader);

/**
 * @brief Lit un entier de 16 bits signé.
 * @param reader Lecteur.
 * @return L'entier, ou 0 après un échec.
 */
int16_t ft_le_read_i16(FtLeReader *reader);

/**
 * @brief Lit un entier de 32 bits sans signe.
 * @param reader Lecteur.
 * @return L'entier, ou 0 après un échec.
 */
uint32_t ft_le_read_u32(FtLeReader *reader);

/**
 * @brief Lit un entier de 32 bits signé.
 * @param reader Lecteur.
 * @return L'entier, ou 0 après un échec.
 */
int32_t ft_le_read_i32(FtLeReader *reader);


/**
 * @brief Copie des octets tels quels (texte, pixels) ; des zéros après un échec.
 * @param reader Lecteur.
 * @param out Reçoit les octets.
 * @param count Nombre d'octets.
 */
void ft_le_read_bytes(FtLeReader *reader, void *out, size_t count);

/**
 * @brief Entier de 16 bits sans signe à un décalage d'un bloc (sans contrôle de taille).
 * @param data Bloc.
 * @param offset Décalage, en octets.
 * @return L'entier.
 */
uint16_t ft_le_u16_at(const void *data, size_t offset);

/**
 * @brief Entier de 32 bits sans signe à un décalage d'un bloc (sans contrôle de taille).
 * @param data Bloc.
 * @param offset Décalage, en octets.
 * @return L'entier.
 */
uint32_t ft_le_u32_at(const void *data, size_t offset);

/**
 * @brief Décode en place une suite de mots de 32 bits petit-boutistes (maillages, animations,
 * placements) : chaque mot devient un int32_t de la machine. Sur une machine petit-boutiste, les
 * octets ne changent pas.
 * @param words Bloc chargé, aligné sur 4 octets.
 * @param byte_count Taille du bloc ; un reste de moins de 4 octets n'est pas touché.
 */
void ft_le_decode_words(void *words, size_t byte_count);

#ifdef __cplusplus
}
#endif

#endif /* FT_LE_READER_H */

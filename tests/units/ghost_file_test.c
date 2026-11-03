/**
 * @file ghost_file_test.c
 * @brief Banc des fichiers fantômes (game/race/ghost_file).
 *
 * Référence : l'ancien code, qui posait des entiers de 16 bits sur les octets et copiait le nom
 * avec sprintf (exact en 32 bits sur x86). Pour des en-têtes, des noms et des images tirés au
 * hasard : l'écriture donne les mêmes octets, la lecture les mêmes valeurs et le même nom.
 */
#include "tests/units/unit_test.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/race/ghost_file.h"

/**
 * @brief Ancienne écriture d'un fantôme : 16 bits posés, nom par sprintf, images à partir de +10.
 * @param car Voiture.
 * @param track Circuit.
 * @param time_cs Temps, en centièmes de seconde.
 * @param name Nom du pilote.
 * @param frames Images du fantôme.
 * @param file Reçoit le fichier.
 */
static void reference_encode(int16_t car, int16_t track, int16_t time_cs, const char *name, const int16_t *frames,
                             uint8_t *file)
{
    memset(file, 0, FT_GHOST_FILE_SIZE);
    *(int16_t *)(void *)(file + 0) = car;
    *(int16_t *)(void *)(file + 2) = track;
    *(int16_t *)(void *)(file + 4) = time_cs;
    sprintf((char *)(file + 6), "%s", name);
    memcpy(file + 10, frames, (size_t)FT_GHOST_FILE_FRAME_COUNT * FT_GHOST_FILE_FRAME_VALUES * 2);
}

/** @brief Banc du fichier de fantôme (voir unit_test.h). */
int ft_unit_test_ghost_file(void)
{
    static const char *const name = "fichiers fantômes";
    const size_t value_count = (size_t)FT_GHOST_FILE_FRAME_COUNT * FT_GHOST_FILE_FRAME_VALUES;
    uint8_t *expected = (uint8_t *)malloc(FT_GHOST_FILE_SIZE);
    uint8_t *written = (uint8_t *)malloc(FT_GHOST_FILE_SIZE);
    int16_t *frames = (int16_t *)malloc(value_count * 2);
    int16_t *decoded = (int16_t *)malloc(value_count * 2);
    int trial;
    int failures = 0;

    for (trial = 0; trial < 200; ++trial) {
        FtGhostFileHeader header;
        FtGhostFileHeader read;
        char reference_name[64];
        size_t length = ft_unit_random() % 15;
        size_t index;

        for (index = 0; index < value_count; ++index) {
            /* Souvent de petites valeurs, pour que des octets nuls suivent le nom. */
            frames[index] = (int16_t)(trial % 2 ? ft_unit_random() : ft_unit_random() % 64);
        }
        memset(&header, 0, sizeof(header));
        header.car_index = (int16_t)ft_unit_random();
        header.track_index = (int16_t)ft_unit_random();
        header.time_cs = (int16_t)ft_unit_random();
        for (index = 0; index < length; ++index) {
            header.driver_name[index] = (char)('A' + ft_unit_random() % 26);
        }

        reference_encode(header.car_index, header.track_index, header.time_cs, header.driver_name, frames,
                         expected);
        ft_ghost_file_encode(&header, frames, written);
        if (memcmp(expected, written, FT_GHOST_FILE_SIZE) != 0) {
            ft_unit_report(name, trial, "écriture différente (nom de %u lettres)", (unsigned)length);
            ++failures;
            continue;
        }

        /* Ancienne lecture du nom : sprintf jusqu'au premier octet nul, ici coupée à 15. */
        snprintf(reference_name, 16, "%.15s", (const char *)(expected + 6));
        ft_ghost_file_decode(expected, &read, decoded);
        if (read.car_index != *(int16_t *)(void *)expected || read.track_index != *(int16_t *)(void *)(expected + 2) ||
            read.time_cs != *(int16_t *)(void *)(expected + 4) || strcmp(read.driver_name, reference_name) != 0 ||
            memcmp(decoded, expected + 10, value_count * 2) != 0) {
            ft_unit_report(name, trial, "lecture différente");
            ++failures;
        }
    }
    free(expected);
    free(written);
    free(frames);
    free(decoded);
    return ft_unit_summary(name, trial, failures);
}

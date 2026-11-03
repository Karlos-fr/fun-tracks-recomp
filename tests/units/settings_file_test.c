/**
 * @file settings_file_test.c
 * @brief Banc de la lecture de fun_win.btz champ par champ (game/settings/settings_file).
 *
 * Référence : l'ancienne lecture, une copie brute des octets sur la structure compactée (exacte
 * en 32 bits sur x86). Pour des octets tirés au hasard : la lecture champ par champ donne la
 * même structure, la réécriture redonne les mêmes octets, et un fichier court ne remplace que
 * ses premiers octets.
 */
#include "tests/units/unit_test.h"

#include <string.h>

#include "game/settings/settings_file.h"

/** @brief Banc du fichier de réglages (voir unit_test.h). */
int ft_unit_test_settings_file(void)
{
    static const char *const name = "réglages fun_win.btz";
    int trial;
    int failures = 0;

    for (trial = 0; trial < 10000; ++trial) {
        uint8_t file[FT_SETTINGS_FILE_SIZE];
        uint8_t written[FT_SETTINGS_FILE_SIZE];
        FtSettings expected;
        FtSettings decoded;
        size_t size = FT_SETTINGS_FILE_SIZE;
        size_t index;

        for (index = 0; index < sizeof(file); ++index) {
            file[index] = (uint8_t)ft_unit_random();
        }
        /* Un essai sur quatre : fichier court, sur une structure déjà remplie. */
        for (index = 0; index < sizeof(expected); ++index) {
            ((uint8_t *)&expected)[index] = (uint8_t)ft_unit_random();
        }
        if (trial % 4 == 3) {
            size = ft_unit_random() % FT_SETTINGS_FILE_SIZE;
        }
        decoded = expected;
        memcpy(&expected, file, size);
        ft_settings_decode(file, size, &decoded);
        if (memcmp(&expected, &decoded, sizeof(expected)) != 0) {
            ft_unit_report(name, trial, "lecture différente de la copie brute (taille %u)", (unsigned)size);
            ++failures;
            continue;
        }
        ft_settings_encode(&decoded, written);
        if (memcmp(written, &expected, sizeof(written)) != 0) {
            ft_unit_report(name, trial, "écriture différente des octets lus");
            ++failures;
        }
    }
    return ft_unit_summary(name, trial, failures);
}

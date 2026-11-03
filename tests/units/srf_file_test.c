/**
 * @file srf_file_test.c
 * @brief Banc du lecteur de surfaces (game/world/srf_file) : en-têtes incohérents refusés.
 *
 * Origine : aucune ; ajout de la recomp (docs/CODE_AUDIT_2026-10-29.md, B2). Un en-tête de 36 octets
 * annonçant 65 536 × 65 536 cellules était accepté en 32 bits : le produit des dimensions débordait
 * avant d'être comparé à la taille du fichier.
 */
#include "tests/units/unit_test.h"

#include <stdint.h>
#include <string.h>

#include "game/world/srf_file.h"

/**
 * @brief Pose un entier de 32 bits petit-boutiste.
 * @param bytes Octets.
 * @param value Valeur.
 */
static void put_u32(uint8_t *bytes, uint32_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
    bytes[2] = (uint8_t)(value >> 16);
    bytes[3] = (uint8_t)(value >> 24);
}

/** @brief Banc du lecteur de surfaces (voir unit_test.h). */
int ft_unit_test_srf_file(void)
{
    static const char *const name = "surfaces SRF";
    static const uint32_t dimensions[][2] = {
        { 65536u, 65536u }, /* produit nul sur 32 bits */
        { 65537u, 65535u }, /* produit tout juste au-dessus de 2^32 */
        { 2u, 3u },         /* six cellules, fichier trop court */
    };
    uint8_t header[36];
    int failures = 0;
    size_t trial;

    for (trial = 0; trial < sizeof(dimensions) / sizeof(dimensions[0]); ++trial) {
        FtSrfLevel level;

        memset(header, 0, sizeof(header));
        put_u32(header + 16, dimensions[trial][0]);
        put_u32(header + 20, dimensions[trial][1]);
        memset(&level, 0, sizeof(level));
        if (ft_srf_parse(header, sizeof(header), &level)) {
            ft_unit_report(name, (int)trial, "en-tête de %u × %u cellules accepté pour 36 octets",
                           (unsigned)dimensions[trial][0], (unsigned)dimensions[trial][1]);
            ++failures;
            ft_srf_release(&level);
        }
    }
    return ft_unit_summary(name, (int)trial, failures);
}

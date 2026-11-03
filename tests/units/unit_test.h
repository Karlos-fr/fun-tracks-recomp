/**
 * @file unit_test.h
 * @brief Outils communs des bancs d'essai (tests/units) : tirage reproductible, messages.
 *
 * Chaque banc compare une routine réécrite en C à la routine d'origine (assembleur gardé du
 * decomp) sur des entrées tirées au hasard, avec une graine fixe pour que tout échec se rejoue.
 */
#ifndef FT_UNIT_TEST_H
#define FT_UNIT_TEST_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Nombre pseudo-aléatoire sur 32 bits (xorshift, graine fixe au départ du programme).
 * @return Le nombre suivant de la suite.
 */
uint32_t ft_unit_random(void);

/**
 * @brief Signale un essai en échec.
 * @param test Nom du banc.
 * @param trial Numéro de l'essai.
 * @param format Description des entrées, à la manière de printf.
 */
void ft_unit_report(const char *test, int trial, const char *format, ...);

/**
 * @brief Écrit le bilan d'un banc.
 * @param test Nom du banc.
 * @param trial_count Nombre d'essais faits.
 * @param failure_count Nombre d'essais en échec.
 * @return 0 si aucun échec, 1 sinon.
 */
int ft_unit_summary(const char *test, int trial_count, int failure_count);

/** @brief Banc du mélange d'une voix (game/audio/sound_voice_mixer). @return 0 si réussi. */
int ft_unit_test_sound_voice_mixer(void);

/** @brief Banc du décodage des images CDP (game/video/cdp_frame_decoder). @return 0 si réussi. */
int ft_unit_test_cdp_frame_decoder(void);

/** @brief Banc de la recherche par bornes (game/simulation/spatial_bounds). @return 0 si réussi. */
int ft_unit_test_spatial_bounds(void);

/** @brief Banc des calculs en virgule fixe (game/math/fixed_point). @return 0 si réussi. */
int ft_unit_test_fixed_point(void);

/** @brief Banc de la copie de sprites (render/software/ft_render_sprite). @return 0 si réussi. */
int ft_unit_test_sprite_blit(void);

/** @brief Banc des sprites tournés (render/software/ft_render_rotated_sprite). @return 0 si réussi. */
int ft_unit_test_rotated_sprite(void);

/** @brief Banc des tracés d'une couleur (render/software/ft_render_flat). @return 0 si réussi. */
int ft_unit_test_flat(void);

/** @brief Banc de la lecture de fun_win.btz (game/settings/settings_file). @return 0 si réussi. */
int ft_unit_test_settings_file(void);

/** @brief Banc des fichiers fantômes (game/race/ghost_file). @return 0 si réussi. */
int ft_unit_test_ghost_file(void);

/** @brief Banc du lecteur de surfaces (game/world/srf_file). @return 0 si réussi. */
int ft_unit_test_srf_file(void);

/** @brief Banc des fonctions trigonométriques (platform/ft_math). @return 0 si réussi. */
int ft_unit_test_math(void);
/**
 * @brief Banc d'essai : réécriture d'un réglage de fun_tracks_recomp.ini.
 * @return 0 si réussi.
 */
int ft_unit_test_recomp_settings(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_UNIT_TEST_H */

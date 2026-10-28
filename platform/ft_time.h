/**
 * @file ft_time.h
 * @brief Horloge du jeu : millisecondes écoulées pendant que la fenêtre est active.
 *
 * Remplace QueryPerformanceCounter et timeGetTime de la couche Windows de 1997
 * (ReadApplicationClockMilliseconds, 0x004123A0). Le harnais de comparaison y branche son
 * horloge déterministe.
 */
#ifndef FT_TIME_H
#define FT_TIME_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Prépare l'horloge ; à appeler une fois au démarrage, avant ft_time_read_milliseconds().
 * @note Prend l'instant présent comme origine.
 */
void ft_time_initialize(void);

/**
 * @brief Millisecondes écoulées depuis le démarrage, comptées seulement fenêtre active.
 * @param is_window_active Non nul si la fenêtre du jeu est active : le temps passé fenêtre
 *        inactive (jeu en pause dans une autre application) n'est pas compté, comme en 1997.
 * @return Millisecondes actives ; avec le harnais, son horloge déterministe (un pas par appel).
 */
long ft_time_read_milliseconds(int is_window_active);

/**
 * @brief Remplace l'horloge du système (harnais : horloge déterministe).
 * @param read_clock_ms Horloge lue par ft_time_read_milliseconds, ou NULL pour celle du système.
 */
void ft_time_set_clock(long (*read_clock_ms)(void));

#ifdef __cplusplus
}
#endif

#endif /* FT_TIME_H */

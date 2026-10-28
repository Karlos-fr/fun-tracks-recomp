/**
 * @file ft_time.c
 * @brief Horloge du jeu sur le compteur haute résolution de SDL.
 *
 * Origine : FUN_WIN.EXE 0x004123A0 (ReadApplicationClockMilliseconds) et le choix de la minuterie
 * dans WinMain (0x00411FE0).
 */
#include "platform/ft_time.h"

#include <SDL3/SDL_timer.h>


/** Instant de démarrage, en nanosecondes de SDL. */
static Uint64 s_origin_ns;
/** Dernier échantillon lu, en millisecondes depuis le démarrage (0 : aucun encore). */
static Uint64 s_previous_sample_ms;
/** Millisecondes cumulées fenêtre active. */
static Uint64 s_active_ms;

/**
 * @brief Prépare l'horloge ; à appeler une fois au démarrage, avant ft_time_read_milliseconds().
 * @note Prend l'instant présent comme origine.
 */
void ft_time_initialize(void)
{
    s_origin_ns = SDL_GetTicksNS();
    s_previous_sample_ms = 0;
    s_active_ms = 0;
}

/** Horloge qui remplace celle du système, ou NULL. */
static long (*s_clock)(void);

/** @brief Remplace l'horloge (voir ft_time.h). */
void ft_time_set_clock(long (*read_clock_ms)(void))
{
    s_clock = read_clock_ms;
}

/**
 * @brief Millisecondes écoulées depuis le démarrage, comptées seulement fenêtre active.
 * @param is_window_active Non nul si la fenêtre du jeu est active : le temps passé fenêtre
 *        inactive (jeu en pause dans une autre application) n'est pas compté, comme en 1997.
 * @return Millisecondes actives ; avec une horloge remplacée (ft_time_set_clock), la sienne (un pas par appel).
 */
long ft_time_read_milliseconds(int is_window_active)
{
    Uint64 sample_ms;

    /* Horloge remplacée (harnais : déterministe, un pas par lecture). */
    if (s_clock != NULL) {
        return s_clock();
    }

    sample_ms = (SDL_GetTicksNS() - s_origin_ns) / SDL_NS_PER_MS;
    /* Comme en 1997 : la première lecture sert d'origine, sans compter de temps. */
    if (s_previous_sample_ms == 0) {
        s_previous_sample_ms = sample_ms;
    }
    if (is_window_active) {
        s_active_ms += sample_ms - s_previous_sample_ms;
    }
    s_previous_sample_ms = sample_ms;
    return (long)s_active_ms;
}

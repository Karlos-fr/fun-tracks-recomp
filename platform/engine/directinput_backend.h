/**
 * @file directinput_backend.h
 * @brief Clavier : états des touches, répétition, texte tapé et codes secrets.
 */
#ifndef FUNTRACKS_DIRECTINPUT_BACKEND_H
#define FUNTRACKS_DIRECTINPUT_BACKEND_H

#include "game/base_types.h"

#ifndef FT_STDCALL
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif
#endif

/** Rappel facultatif appelé à chaque touche (pressée, code). */
typedef void (*FtKeyboardEventHook)(uint32_t pressed, uint32_t key_code);
/** Rappel des touches ; remis à zéro, jamais posé par le jeu. Origine : 0x0050DE14. */
extern FtKeyboardEventHook g_keyboard_event_hook;
/** Délai avant la première répétition d'une touche tenue (ms). Origine : 0x0050DF64. */
extern uint32_t g_keyboard_repeat_delay_ms;
/** Intervalle entre deux répétitions d'une touche tenue (ms). Origine : 0x0050E274. */
extern uint32_t g_keyboard_repeat_interval_ms;

/**
 * @brief Remet à zéro l'état du clavier.
 * @return 0.
 */
int ft_platform_reset_direct_input_state(void);
/**
 * @brief Recomp (étape 5) : le clavier vient de ft_input (SDL3) ; l'état du jeu est remis à zéro comme en
 *        1997. La variante à minuterie multimédia (0x00455D90), jamais appelée, est retirée.
 * @param repeat_delay Délai de répétition des touches (valeur de 1997, gardée).
 * @param repeat_interval Cadence de répétition des touches (valeur de 1997, gardée).
 * @return 1, ou 0 si le clavier ne démarre pas.
 */
int32_t ft_platform_initialize_direct_input(uint32_t repeat_delay, uint32_t repeat_interval);
/**
 * @brief Libère le clavier.
 * @return 1.
 */
int32_t ft_platform_release_direct_input(void);
/** Lit les événements du clavier : états, répétition, rappel et texte tapé. */
void ft_platform_poll_direct_input_events(void);
/**
 * @brief État d'une touche.
 * @param key_code Touche (FtKey).
 * @return 1 si elle est enfoncée, 0 sinon.
 */
uint32_t ft_platform_get_keyboard_key_state(unsigned char key_code);
/**
 * @brief Appelle le rappel du clavier pour une touche, s'il y en a un.
 * @param pressed Non nul pour un appui, nul pour un relâchement.
 * @param key_code Touche (FtKey).
 */
void ft_platform_dispatch_keyboard_event_hook(uint32_t pressed, uint32_t key_code);
/**
 * @brief Ajoute le caractère d'une touche à l'anneau de 32 octets (recopié 32 octets plus loin).
 * @param unused Ignoré (appui ou relâchement, comme pour les autres rappels).
 * @param key_code Touche (FtKey).
 */
void ft_platform_append_keyboard_text_code(uint32_t unused, uint32_t key_code);
/**
 * @brief Cherche un code secret dans le texte tapé ; s'il y est, le retire.
 * @param cheat_code Code cherché, en majuscules.
 * @return Sa position dans le texte tapé, ou NULL.
 */
char *ft_platform_find_and_consume_keyboard_cheat_code(const char *cheat_code);


/** État de chaque touche lu par les menus. */
extern unsigned char g_direct_input_state_bytes[256];
/** État de répétition de chaque touche. */
extern unsigned char g_input_repeat_state_bytes[256];
/** Text for DirectInput key codes 0x00..0x53; 0xFF marks a key without text. */
extern uint8_t g_keyboard_code_to_text[84];
/** État de chaque touche (1 enfoncée). */
extern uint8_t g_keyboard_key_states[256];
/** Anneau du texte tapé (32 octets, recopiés). */
extern uint8_t g_keyboard_text_ring[65];
/** Prochaine place de l'anneau du texte tapé. */
extern uint8_t *g_keyboard_text_ring_cursor;

#endif /* FUNTRACKS_DIRECTINPUT_BACKEND_H */

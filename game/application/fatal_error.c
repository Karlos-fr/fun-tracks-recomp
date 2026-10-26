/**
 * @file fatal_error.c
 * @brief Manque de mémoire fatal : écrit le message d'origine et quitte avec le code 1
 * (0x00446690-0x004466A7).
 */
#include "game/application/fatal_error.h"

/* Origine : 0x00446690 FatalOutOfMemory. */
/** Écrit le message de manque de mémoire et quitte avec le code 1. */
void ft_app_fatal_out_of_memory(void)
{
    ft_diag_debug_log("Out of memory, please refer to the manual!\n");
    exit(1);
}

/**
 * @file fatal_error.h
 * @brief Manque de mémoire fatal.
 */
#ifndef FUNTRACKS_FATAL_ERROR_H
#define FUNTRACKS_FATAL_ERROR_H

#include "game/base_types.h"
#include "platform/engine/application_diagnostics.h"
#include <stdlib.h>
/** Écrit le message de manque de mémoire et quitte avec le code 1. */
void ft_app_fatal_out_of_memory(void);

#endif /* FUNTRACKS_FATAL_ERROR_H */

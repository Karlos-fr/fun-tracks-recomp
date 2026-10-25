#ifndef FUNTRACKS_RECORD_BANK_INITIALIZATION_H
#define FUNTRACKS_RECORD_BANK_INITIALIZATION_H

#include "base_types.h"



/* Initializes six track-label record banks and applies their configuration.
 * No parameters. Returns the address of the default menu object in the original ABI.
 * Adresse d'origine : 0x00404A40.
 */
extern int ft_app_initialize_track_label_record_banks(void);

#endif /* FUNTRACKS_RECORD_BANK_INITIALIZATION_H */

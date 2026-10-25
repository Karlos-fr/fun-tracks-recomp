#ifndef FUNTRACKS_RECORD_BANK_INITIALIZATION_H
#define FUNTRACKS_RECORD_BANK_INITIALIZATION_H

#include "base_types.h"

#pragma pack(push, 1)
typedef struct FtInitRecord {
    const char *track_label;
    /* Byte offsets are proven; the remaining field meanings are unresolved. */
    short field_04;
    short field_06;
    short field_08;
    long field_10;
    short field_14;
    short field_16;
    short field_18;
    short field_20;
    short field_22;
} FtInitRecord;
#pragma pack(pop)

typedef char FtInitRecord_size_must_be_24[(sizeof(FtInitRecord) == 24) ? 1 : -1];


/* Initializes six track-label record banks and applies their configuration.
 * No parameters. Returns the address of the default menu object in the original ABI.
 * FUNCTION: FUNWIN 0x00404A40
 */
extern int ft_app_initialize_track_label_record_banks(void);

#endif /* FUNTRACKS_RECORD_BANK_INITIALIZATION_H */

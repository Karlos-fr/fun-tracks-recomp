#ifndef FUNTRACKS_MENU_OBJECT_RECORDS_H
#define FUNTRACKS_MENU_OBJECT_RECORDS_H
#include "base_types.h"

/* Main menu objects (six language banks, built by 0x00404A40).
 *
 * Every bank is laid out as: caption elements, the menu item arrays with
 * their caption elements and value fields, 24 menu object records, the
 * 128-entry object pointer table (25 entries named by the existing bank
 * storage, then the rest of the table), as in the original .data.
 * The structures below follow the original base relocations (pointer
 * positions) and the readers 0x0040B6F0 (ft_app_render_main_menu_screen),
 * 0x004095F0 (ft_app_process_main_menu_input_and_state) and 0x00409F90:
 * - text element (24 bytes): text at +0x0E, x/y at +0x12/+0x14 and the
 *   system font index at +0x16; the item caption and option captions use it;
 * - value field (24 bytes): pointer at +0x04 into the serialized input
 *   configuration (text, or a key scan code byte when kind == 3), x/y at
 *   +0x08/+0x0A, font index at +0x0C, kind at +0x14;
 * - menu item (28 bytes): selected-index pointer at +0x00, minimum and
 *   maximum at +0x04/+0x08, captions at +0x0C, value field at +0x16.
 * Pointers at +0x0E and +0x16 are 2-byte aligned: the original packing
 * is 2. Item arrays with an odd item count are followed in the original
 * by 4 zero bytes (8-byte alignment of the next object). */
#pragma pack(push, 2)
typedef struct FtMenuTextElement {
    int32_t field_00;                                   /* +0x00 */
    int16_t field_04;                                   /* +0x04 */
    int16_t field_06;                                   /* +0x06 */
    int16_t field_08;                                   /* +0x08 */
    int16_t field_0A;                                   /* +0x0A */
    int16_t field_0C;                                   /* +0x0C */
    const char *text;                                   /* +0x0E */
    int16_t x;                                          /* +0x12 */
    int16_t y;                                          /* +0x14 */
    int16_t font_index;                                 /* +0x16 */
} FtMenuTextElement;

typedef struct FtMenuValueField {
    int32_t field_00;                                   /* +0x00 */
    unsigned char *value;                               /* +0x04 */
    int16_t x;                                          /* +0x08 */
    int16_t y;                                          /* +0x0A */
    int16_t font_index;                                 /* +0x0C */
    int16_t field_0E;                                   /* +0x0E */
    int16_t field_10;                                   /* +0x10 */
    int16_t field_12;                                   /* +0x12 */
    int16_t kind;                                       /* +0x14 */
    int16_t field_16;                                   /* +0x16 */
} FtMenuValueField;

typedef struct FtMenuItem {
    int32_t *value;                                     /* +0x00 selected index */
    int32_t minimum;                                    /* +0x04 */
    int32_t maximum;                                    /* +0x08 */
    FtMenuTextElement *captions;                        /* +0x0C */
    int32_t field_10;                                   /* +0x10 */
    int16_t field_14;                                   /* +0x14 */
    FtMenuValueField *value_field;                      /* +0x16 */
    uint16_t field_1A;                                  /* +0x1A written by the menu toggles */
} FtMenuItem;
#pragma pack(pop)

typedef char FtMenuTextElement_size_must_be_24[(sizeof(FtMenuTextElement) == 24) ? 1 : -1];
typedef char FtMenuValueField_size_must_be_24[(sizeof(FtMenuValueField) == 24) ? 1 : -1];
typedef char FtMenuItem_size_must_be_28[(sizeof(FtMenuItem) == 28) ? 1 : -1];

/* 24-byte menu object record: update routine (0x00409F90), input routine
 * (0x004095F0), byte lookup 0x0047DD68, item count, items, a word. */
typedef struct FtMenuObjectRecord {
    void (__cdecl *update)(void);                      /* +0x00 */
    int (__cdecl *process_input)(unsigned char input_code, signed char command); /* +0x04 */
    uint8_t *byte_lookup;                               /* +0x08 */
    int32_t item_count;                                 /* +0x0C */
    FtMenuItem *items;                                  /* +0x10 */
    int32_t value_14;                                   /* +0x14 */
} FtMenuObjectRecord;

#endif

#ifndef FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H
#define FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H

#include "base_types.h"

/* Menu texts by language: 6 rows of 50 text pointers (200 bytes), from
 * 0x0047DFE0, then the credits names. The code indexes rows across the six
 * historical names, so they are members of one object. */
typedef struct FtMenuTextsByLanguage {
    FtAddress32 g_FtObservedPointerTable_0047DFE0[5]; /* 0x0047DFE0 */
    FtAddress32 g_FtObservedPointerTable_0047DFF4[5]; /* 0x0047DFF4 */
    FtAddress32 g_FtObservedPointerTable_0047E008[20]; /* 0x0047E008 */
    FtAddress32 g_FtObservedPointer_0047E058[10]; /* 0x0047E058 */
    FtAddress32 g_FtObservedPointer_0047E080[6]; /* 0x0047E080 */
    FtAddress32 g_FtObservedPointerTable_0047E098[272]; /* 0x0047E098 */
} FtMenuTextsByLanguage;

extern FtMenuTextsByLanguage g_menu_texts_by_language;

#endif /* FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H */

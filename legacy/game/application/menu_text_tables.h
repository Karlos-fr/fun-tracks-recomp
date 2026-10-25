#ifndef FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H
#define FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H

#include "base_types.h"

/* Textes des menus : une rangée de 50 textes par langue (0 anglais à 5 français), puis les
 * noms des crédits. Le code lit un texte par son rang dans la rangée de la langue courante. */
typedef struct FtMenuTextsByLanguage {
    FtAddress32 texts[6][50];
    FtAddress32 credits_names[18];
} FtMenuTextsByLanguage;

extern FtMenuTextsByLanguage g_menu_texts_by_language;

#endif /* FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H */

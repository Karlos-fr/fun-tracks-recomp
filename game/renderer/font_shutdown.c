/**
 * @file font_shutdown.c
 * @brief Données de l'enregistrement de la fermeture des polices LFT.
 *
 * ft_render_initialize_lft_font_system (lft_font.c) remplit ces valeurs, puis les fait
 * recopier dans une case du registre des ressources mémoire (memory_resource_management.c),
 * qui appellera la routine de fermeture des polices à la libération.
 */
#include "platform/engine/memory_resource_management.h"
#include "game/renderer/font_shutdown.h"

/** Nom de l'entrée du registre : la chaîne « fontExit() ». */
/* Origine : 0x005C5460 g_FtLftFontCleanupName5C5460. */
const char *g_render_lft_font_cleanup_name;

/** Valeur rangée avec l'entrée du registre (toujours 0). */
/* Origine : 0x005C5468 g_FtLftFontCleanupContext5C5468. */
int32_t g_render_lft_font_cleanup_value;

/** Propriétaire des ressources des polices dans le registre, pris à l'initialisation ; la
 *  fermeture désactive toutes les ressources de ce propriétaire. */
/* Origine : 0x0050E680 g_FtLftFontRegistryHandle50E680. */
int32_t g_render_lft_font_resource_owner;

/** Routine appelée à la libération : ft_render_shutdown_lft_font_system. */
/* Origine : 0x005C5464 g_FtLftFontCleanupCallback5C5464. */
FtRegisteredMemoryResourceReleaseCallback g_render_lft_font_cleanup_callback;

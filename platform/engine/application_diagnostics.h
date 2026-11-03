/**
 * @file application_diagnostics.h
 * @brief Bannière de version et journal de mise au point.
 */
#ifndef FUNTRACKS_APPLICATION_DIAGNOSTICS_H
#define FUNTRACKS_APPLICATION_DIAGNOSTICS_H

#include "game/base_types.h"
#include "platform/ft_fs.h"

/**
 * @brief Écrit la bannière de version et le copyright.
 * @return 0.
 */
int ft_diag_publish_build_information(void);
/**
 * @brief Active le journal et ouvre son fichier si la sortie fichier est demandée.
 * @return 1, ou 0 si le fichier ne s'ouvre pas.
 */
int ft_diag_initialize_debug_log(void);
/**
 * @brief Arrête le journal et ferme son fichier. En 1997, le flux fermé restait noté ; il est oublié ici, car
 *        un FtFsFile fermé est libéré.
 * @return 1, ou 0 si la fermeture a échoué.
 */
int ft_diag_shutdown_debug_log(void);
/**
 * @brief Écrit un message (200 octets au plus) dans les sorties actives.
 * @param format Format printf du message, suivi de ses valeurs.
 * @return 1, ou 0 si le journal est éteint ou si son fichier ne s'ouvre pas.
 */
int ft_diag_debug_log(const char *format, ...);

#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif

/** Dernier code de diagnostic noté (codes réseau 3000 à 3250...). */
extern int32_t g_diag_last_diagnostic_line;
/** 1 quand le registre des ressources mémoire est prêt. */
extern int32_t g_diag_registered_memory_resources_initialized[1];

#endif

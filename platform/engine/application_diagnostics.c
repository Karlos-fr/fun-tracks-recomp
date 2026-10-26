/* Audit 2026-10-17: reconstructed bodies 0x0045B620-0x0045B7BD inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Build banner and configurable console/file diagnostic logging.
 *
 * Probable original compilation unit: 0x0045B620-0x0045B7BD
 * Compiler profile: MSVC 4.2 /O2
 * The grouping is functional; the original object boundary is not proven.
 */
#include "platform/engine/application_diagnostics.h"
#include "platform/engine/debug_logging.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* Origine : 0x004BAB18 g_FtBuildCompilationLabel. */
char g_diag_build_compilation_label[] = "Compilation 0.91.0";
/* Origine : 0x004BAB2C g_FtLastDiagnosticLine. */
int32_t g_diag_last_diagnostic_line = 0;
/* Origine : 0x004BAB30 g_FtRegisteredMemoryResourcesInitialized. */
int32_t g_diag_registered_memory_resources_initialized[1] = { 0 };

/* Origine : 0x005C5458 g_FtDebugLogStream. */
FtFsFile *g_diag_debug_log_stream;

/* Origine : 0x0045B620 PublishBuildInformation. */
/*
 * Print the development-system banner and copyright notice through CRT printf.
 * Parameters: none.
 * Returns: zero.
 */
int ft_diag_publish_build_information(void)
{
    (void)printf("\nLisa 2 Development System, %s\n", g_diag_build_compilation_label);
    (void)printf("Copyright (c) UDS, 1995-1996\n\n");
    return 0;
}

/* Origine : 0x0045B680 InitializeDebugLog. */
/*
 * Enable logging and open its file in binary-write mode if file output is enabled.
 * Parameters: none.
 * Returns: one on success, zero if the requested file cannot be opened.
 */
int ft_diag_initialize_debug_log(void)
{
    g_diag_debug_log_switches.enabled = 1;
    g_diag_debug_log_stream = 0;
    if (g_diag_debug_log_switches.file_output == 1) {
        g_diag_debug_log_stream = ft_fs_open_write(g_diag_default_debug_log_file_name);
        if (g_diag_debug_log_stream == 0) {
            return 0;
        }
    }
    return 1;
}

/* Origine : 0x0045B6C0 ShutdownDebugLog. */
/*
 * Arrête le journal et ferme son fichier. Renvoie 1, ou 0 si la fermeture a échoué.
 * En 1997, le flux fermé restait noté ; il est oublié ici, car un FtFsFile fermé est libéré.
 */
int ft_diag_shutdown_debug_log(void)
{
    FtFsFile *stream = g_diag_debug_log_stream;

    g_diag_debug_log_switches.enabled = 0;
    g_diag_debug_log_stream = 0;
    if (stream != 0 && !ft_fs_close(stream)) {
        return 0;
    }
    return 1;
}

/* Origine : 0x0045B6F0 DebugLog. */
/*
 * Format a diagnostic message and write/flush each enabled output.
 * Parameters:
 *   format: CRT format string; the expanded message must fit in 200 bytes.
 *   ...: arguments matching the format.
 * Returns: zero if logging is disabled or file opening fails; otherwise one.
 */
int ft_diag_debug_log(const char *format, ...)
{
    char message[200];
    va_list arguments;

    if (g_diag_debug_log_switches.enabled == 0) {
        return 0;
    }
    va_start(arguments, format);
    (void)vsprintf(message, format, arguments);
    va_end(arguments);

    if (g_diag_debug_log_switches.console_output == 1) {
        (void)printf("%s", message);
        (void)fflush(stdout);
    }

    /* Les deux lectures du drapeau de 1997, avant et après l'ouverture éventuelle du fichier. */
    if (*(volatile unsigned char *)&g_diag_debug_log_switches.file_output == 1 &&
        g_diag_debug_log_stream == 0) {
        g_diag_debug_log_stream = ft_fs_open_write(g_diag_default_debug_log_file_name);
        if (g_diag_debug_log_stream == 0) {
            return 0;
        }
    }
    if (*(volatile unsigned char *)&g_diag_debug_log_switches.file_output == 1) {
        (void)ft_fs_write(g_diag_debug_log_stream, message, strlen(message));
        (void)ft_fs_flush(g_diag_debug_log_stream);
    }
    return 1;
}


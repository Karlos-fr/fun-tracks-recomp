/* Audit 2026-10-17: reconstructed bodies 0x00446690-0x004466A7 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Fatal allocation failure: log the original message and exit with status 1.
 * Original object boundary remains unproven.
 */
#include "game/application/fatal_error.h"

/* Origine : 0x00446690 FatalOutOfMemory. */
/* Parameters: none. Returns: nothing; requests process termination. */
void ft_app_fatal_out_of_memory(void)
{
    ft_diag_debug_log("Out of memory, please refer to the manual!\n");
    exit(1);
}

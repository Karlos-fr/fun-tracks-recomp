/* Audit 2026-10-17: reconstructed bodies 0x0045AE80-0x0045B613 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include <stdlib.h>
#include <string.h>
#include "platform/memory_resource_management.h"
#include "renderer/resource_memory.h"
#include "application/application_diagnostics.h"
#include "renderer/graphics_dispatch.h"
#include "platform/directinput_backend.h"

/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BAB04 g_FtString004BAB04. */
char g_platform_memory_version_string[] = "1.00.0";
/* Origine : 0x005C5470 g_FtMemoryArenaTable. */
FtMemoryArena *g_memory_arena_table[FT_MEMORY_ARENA_COUNT];

extern void *__cdecl malloc(size_t size);

/* Origine : 0x0045AE80 InitializeDefaultProfileState. */
int __cdecl ft_platform_initialize_default_profile_state(void)
{
    memset(g_memory_arena_table, 0, sizeof(g_memory_arena_table));
    ft_platform_create_named_memory_arena("DEFAULT");
    return 1;
}


/* Origine : 0x0045AEB0 CreateNamedMemoryArena. */
int32_t __cdecl ft_platform_create_named_memory_arena(const char *name)
{
    FtMemoryArena *arena;
    int32_t index;
    int32_t length;

    index = 0;
    while (index < FT_MEMORY_ARENA_COUNT && g_memory_arena_table[index] != 0) {
        ++index;
    }
    if (index == FT_MEMORY_ARENA_COUNT) {
        return -1;
    }

    arena = (FtMemoryArena *)malloc(sizeof(FtMemoryArena));
    if (arena == NULL) {
        return -1;
    }
    g_memory_arena_table[index] = arena;

    if (name != NULL) {
        length = 0;
        while (name[length] != '\0' && length < 63) {
            arena->name[length] =
                name[length];
            ++length;
        }
        arena->name[length] = '\0';
    } else {
        arena->name[0] = '\0';
    }

    memset(arena->allocation_tables, 0,
           sizeof(arena->allocation_tables));
    return index;
}

/* Origine : 0x0045AF40 AllocateNamedMemoryArenaBlock. */
void *__cdecl ft_platform_allocate_named_memory_arena_block(int32_t arena_index, uint32_t size)
{
    FtMemoryArena *arena;
    FtMemoryArenaAllocationTable *table;
    FtMemoryArenaAllocationPage *page;
    int32_t table_index, record_index, page_index;
    FtMemoryArenaAllocationRecord *record;
    void *allocation;

    arena = g_memory_arena_table[arena_index];
    table_index = 0;

    /* Recomp (étape 3) : chaque boucle vérifie sa borne avant de lire la case.
     * Bizarrerie d'origine : l'original lit d'abord la case suivant la dernière (table, page ou
     * enregistrement pleins) et, si elle n'est pas nulle, continue au-delà. */
    while (table_index < 64 && arena->allocation_tables[table_index] != 0) {
        table = arena->allocation_tables[table_index];
        page_index = 0;

        while (page_index < 64 && table->pages[page_index] != 0) {
            page = table->pages[page_index];
            record_index = 0;

            /* Une taille nulle marque un enregistrement libre. */
            while (record_index < 16 && page->records[record_index].size != 0) {
                ++record_index;
            }

            if (record_index != 16) {
                allocation = malloc(size);
                if (allocation == 0) {
                    return 0;
                }
                record = &page->records[record_index];
                record->allocation = allocation;
                record->size = size;
                return allocation;
            }
            ++page_index;
        }

        if (page_index != 64) {
            page = (FtMemoryArenaAllocationPage *)malloc(sizeof(FtMemoryArenaAllocationPage));
            if (page == 0) {
                return 0;
            }
            table->pages[page_index] = page;
            for (record_index = 1; record_index < 16; ++record_index) {
                page->records[record_index].size = 0;
            }

            allocation = malloc(size);
            if (allocation == 0) {
                return 0;
            }
            page->records[0].allocation = allocation;
            page->records[0].size = size;
            return allocation;
        }

        ++table_index;
    }

    if (table_index == 64) {
        return 0;
    }

    table = (FtMemoryArenaAllocationTable *)malloc(sizeof(FtMemoryArenaAllocationTable));
    if (table == 0) {
        return 0;
    }
    arena->allocation_tables[table_index] = table;
    memset(table, 0, sizeof(*table));

    page = (FtMemoryArenaAllocationPage *)malloc(sizeof(FtMemoryArenaAllocationPage));
    if (page == 0) {
        return 0;
    }
    table->pages[0] = page;

    for (record_index = 0; record_index < 16; ++record_index) {
        page->records[record_index].size = 0;
    }

    allocation = malloc(size);
    if (allocation == 0) {
        return 0;
    }
    page->records[0].allocation = allocation;
    page->records[0].size = size;
    return allocation;
}

/* Origine : 0x0045B0E0 AllocateFromMemoryArena. */
/* Allocate a block from an arena and clear it.
 * Parameters: arena_index selects the arena; byte_count is the block size.
 * Returns: the block address, or 0.
 * The clear was an __asm block (REP STOSD then REP STOSB) in the original. */
void *__cdecl ft_platform_allocate_from_memory_arena(int32_t arena_index, uint32_t byte_count)
{
    void *allocation;

    allocation = ft_platform_allocate_named_memory_arena_block(arena_index, byte_count);
    if (allocation != 0) {
        /* Recomp (étape 8.1) : REP STOSD puis REP STOSB de l'original. */
        memset(allocation, 0, byte_count);
    }
    return allocation;
}

/* Origine : 0x0045B130 ReleaseTrackedAllocation. */
/*
 * Parameters: arena_index selects an existing arena; allocation is the block
 * address to find. Returns 1 after free and size reset, or 0 when absent.
 * The address field is deliberately left unchanged, as in the original.
 */
int32_t __cdecl ft_platform_release_tracked_allocation(uint32_t arena_index, void *allocation)
{
    FtMemoryArena *arena = g_memory_arena_table[arena_index];
    FtMemoryArenaAllocationTable *table;
    FtMemoryArenaAllocationPage *page;
    int32_t table_index;
    int32_t page_index;
    int32_t record_index;

    for (table_index = 0; table_index < 64; ++table_index) {
        table = arena->allocation_tables[table_index];
        if (table == 0) {
            continue;
        }
        for (page_index = 0; page_index < 64; ++page_index) {
            page = table->pages[page_index];
            if (page == 0) {
                continue;
            }
            for (record_index = 0; record_index < 16; ++record_index) {
                if (page->records[record_index].allocation == allocation) {
                    free(allocation);
                    page->records[record_index].size = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Origine : 0x0045B1B0 ReleaseNamedMemoryArena. */
int32_t __cdecl ft_platform_release_named_memory_arena(int32_t arena_index)
{
    FtMemoryArena *arena;
    FtMemoryArenaAllocationTable *table;
    FtMemoryArenaAllocationPage *page;
    int32_t table_index;
    int32_t page_index;
    int32_t record_index;

    arena = g_memory_arena_table[arena_index];
    for (table_index = 0; table_index < 64; ++table_index) {
        if (arena->allocation_tables[table_index] == 0) {
            continue;
        }
        table = arena->allocation_tables[table_index];
        for (page_index = 0; page_index < 64; ++page_index) {
            if (table->pages[page_index] == 0) {
                continue;
            }
            page = table->pages[page_index];
            for (record_index = 0; record_index < 16; ++record_index) {
                if (page->records[record_index].size != 0) {
                    free(page->records[record_index].allocation);
                }
            }
            free(page);
        }
        free(table);
    }
    free(arena);
    g_memory_arena_table[arena_index] = 0;
    return 1;
}

/* Origine : 0x0045B270 ReleaseAllNamedMemoryArenas. */
int32_t __cdecl ft_platform_release_all_named_memory_arenas(void)
{
    int32_t index;

    for (index = 0; index < FT_MEMORY_ARENA_COUNT; ++index) {
        if (g_memory_arena_table[index] != 0) {
            ft_platform_release_named_memory_arena(index);
        }
    }
    return 1;
}

/* Origine : 0x0045B2A0 PrepareApplicationSubsystems. */
int ft_platform_prepare_application_subsystems(void)
{
    ft_diag_publish_build_information();
    ft_platform_initialize_default_profile_state();
    ft_platform_initialize_indexed_resource_state();
    ft_platform_reset_direct_input_state();
    ft_render_initialize_renderer_state_tables();
    ft_render_configure_graphics_backend(0);
    return 1;
}

/* Origine : 0x0045B2D0 ShutdownMemorySubsystem. */
int32_t __cdecl ft_platform_shutdown_memory_subsystem(void)
{
    ft_platform_release_registered_memory_resources();
    ft_platform_release_all_named_memory_arenas();
    return 1;
}

/* Origine : 0x0045B2E0 AcquireRegisteredMemoryResourceHandle. */
int32_t __cdecl ft_platform_acquire_registered_memory_resource_handle(void)
{
    short cursor;
    int32_t index;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return -1;
    }

    cursor = g_sys_registered_memory_resource_free_index_cursor;
    index = cursor;
    if (index + 1 < 200) {
        g_sys_registered_memory_resource_free_index_cursor = (short)(cursor + 1);
        return (short)g_sys_registered_memory_resource_free_indices[index];
    }

    return -1;
}

/* Origine : 0x0045B320 InitializeIndexedResourceState. */
int32_t __cdecl ft_platform_initialize_indexed_resource_state(void)
{
    int32_t index;
    unsigned short free_index;

    if (g_diag_registered_memory_resources_initialized[0] == 1) {
        return 1;
    }

    g_diag_registered_memory_resources_initialized[0] = 1;
    memset(g_sys_registered_memory_resource_active, 0, 200 * sizeof(int32_t));

    index = 0;
    while (index < 200) {
        free_index = (unsigned short)(index + 1);
        /* Recomp (étape 3) : l'original écrit FreeIndices depuis la fin de Value (+798 octets),
         * les deux tableaux étant voisins ; ici, écriture directe dans FreeIndices. */
        g_sys_registered_memory_resource_free_indices[index] = free_index;
        ++index;
    }

    g_sys_registered_memory_resource_free_index_cursor = 0;
    return 1;
}

/* Origine : 0x0045B370 ReleaseRegisteredMemoryResources. */
/* Appelle la libération des ressources actives : catégorie 0x10000, puis 0x20000. */
int32_t __cdecl ft_platform_release_registered_memory_resources(void)
{
    int32_t index;
    uint32_t category;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 1;
    }

    g_diag_registered_memory_resources_initialized[0] = 0;
    category = 0x10000;
    for (index = 0; index < FT_REGISTERED_MEMORY_RESOURCE_COUNT; ++index) {
        if (g_sys_registered_memory_resource_active[index] == 1 &&
            g_sys_registered_memory_resource_flags[index] == category) {
            g_sys_registered_memory_resource_active[index] = 0;
            g_sys_registered_memory_resource_release_callback[index](
                g_sys_registered_memory_resource_value[index]);
        }
    }

    category = 0x20000;
    for (index = 0; index < FT_REGISTERED_MEMORY_RESOURCE_COUNT; ++index) {
        if (g_sys_registered_memory_resource_active[index] == 1 &&
            g_sys_registered_memory_resource_flags[index] == category) {
            g_sys_registered_memory_resource_active[index] = 0;
            g_sys_registered_memory_resource_release_callback[index](
                g_sys_registered_memory_resource_value[index]);
        }
    }

    return 1;
}

/* Origine : 0x0045B410 RegisterLftFontCleanupResourceFlag20000. */
int32_t __cdecl ft_platform_register_lft_font_cleanup_resource_flag20000(uint32_t owner)
{
    int32_t slot_index;
    int32_t inactive;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }

    slot_index = 0;
    inactive = 0;
    do {
        if (slot_index == 200) {
            return -1;
        }
        if (g_sys_registered_memory_resource_active[slot_index] == inactive) {
            break;
        }
        ++slot_index;
    } while (slot_index <= 200);

    g_sys_registered_memory_resource_active[slot_index] = 1;
    g_sys_registered_memory_resource_flags[slot_index] = 0x20000;
    g_sys_registered_memory_resource_name[slot_index] =
        g_render_lft_font_cleanup_name;
    g_sys_registered_memory_resource_owner[slot_index] = owner;
    g_sys_registered_memory_resource_value[slot_index] =
        g_render_lft_font_cleanup_value;
    g_sys_registered_memory_resource_release_callback[slot_index] =
        g_render_lft_font_cleanup_callback;
    return slot_index;
}

/* Origine : 0x0045B490 RegisterLftFontCleanupResourceFlag10000. */
int32_t __cdecl ft_platform_register_lft_font_cleanup_resource_flag10000(uint32_t owner)
{
    int32_t slot_index;
    int32_t inactive;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }

    slot_index = 0;
    inactive = 0;
    do {
        if (slot_index == 200) {
            return -1;
        }
        if (g_sys_registered_memory_resource_active[slot_index] == inactive) {
            break;
        }
        ++slot_index;
    } while (slot_index <= 200);

    g_sys_registered_memory_resource_active[slot_index] = 1;
    g_sys_registered_memory_resource_flags[slot_index] = 0x10000;
    g_sys_registered_memory_resource_name[slot_index] =
        g_render_lft_font_cleanup_name;
    g_sys_registered_memory_resource_owner[slot_index] = owner;
    g_sys_registered_memory_resource_value[slot_index] =
        g_render_lft_font_cleanup_value;
    g_sys_registered_memory_resource_release_callback[slot_index] =
        g_render_lft_font_cleanup_callback;
    return slot_index;
}

/* Origine : 0x0045B510 ClearRegisteredMemoryResourceSlot. */
int32_t __cdecl ft_platform_clear_registered_memory_resource_slot(uint32_t slot_index)
{
    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }
    g_sys_registered_memory_resource_active[slot_index] = 0;
    return 1;
}


/* Origine : 0x0045B540 DeactivateRegisteredMemoryResourcesByOwner. */
int32_t __cdecl ft_platform_deactivate_registered_memory_resources_by_owner(uint32_t owner)
{
    int32_t index;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }

    for (index = 0; index < FT_REGISTERED_MEMORY_RESOURCE_COUNT; ++index) {
        if (g_sys_registered_memory_resource_active[index] == 1 &&
            g_sys_registered_memory_resource_owner[index] == owner) {
            g_sys_registered_memory_resource_active[index] = 0;
        }
    }

    return 1;
}

/* Origine : 0x0045B580 ReleaseRegisteredMemoryResourceSlot. */
int32_t __cdecl ft_platform_release_registered_memory_resource_slot(uint32_t slot_index)
{
    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }
    g_sys_registered_memory_resource_active[slot_index] = 0;
    g_sys_registered_memory_resource_release_callback[slot_index](
        g_sys_registered_memory_resource_value[slot_index]);
    return 1;
}

/* Origine : 0x0045B5C0 ReleaseRegisteredMemoryResourcesByOwner. */
int32_t __cdecl ft_platform_release_registered_memory_resources_by_owner(uint32_t owner)
{
    int32_t index;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }

    for (index = 0; index < FT_REGISTERED_MEMORY_RESOURCE_COUNT; ++index) {
        if (g_sys_registered_memory_resource_active[index] == 1 &&
            g_sys_registered_memory_resource_owner[index] == owner) {
            g_sys_registered_memory_resource_active[index] = 0;
            g_sys_registered_memory_resource_release_callback[index](
                g_sys_registered_memory_resource_value[index]);
        }
    }

    return 1;
}

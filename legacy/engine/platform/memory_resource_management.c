/* Audit 2026-10-17: reconstructed bodies 0x0045AE80-0x0045B613 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include <stdlib.h>
#include <string.h>
#include "platform/memory_resource_management.h"

/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BAB04 g_FtString004BAB04. */
char g_platform_memory_version_string[] = "1.00.0";
/* Origine : 0x005C5470 g_FtMemoryArenaTable. */
FtAddress32 g_memory_arena_table[256];

extern void *__cdecl malloc(size_t size);
extern int ft_diag_publish_build_information(void);
extern int ft_platform_reset_direct_input_state(void);
extern int ft_render_initialize_renderer_state_tables(void);
extern int ft_render_configure_graphics_backend(int backend);

/* Origine : 0x0045AE80 InitializeDefaultProfileState. */
int __cdecl ft_platform_initialize_default_profile_state(void)
{
    memset(g_memory_arena_table, 0, 256 * sizeof(FtAddress32));
    ft_platform_create_named_memory_arena("DEFAULT");
    return 1;
}


/* Origine : 0x0045AEB0 CreateNamedMemoryArena. */
long __cdecl ft_platform_create_named_memory_arena(const char *name)
{
    FtMemoryArena *arena;
    FtAddress32 *slot;
    long index;
    long length;

    slot = g_memory_arena_table;
    index = 0;
    while (*slot != 0) {
        ++slot;
        ++index;
        if (slot >= g_memory_arena_table + 256) {
            break;
        }
    }
    if (index == 256) {
        return -1;
    }

    arena = (FtMemoryArena *)malloc(sizeof(FtMemoryArena));
    if (arena == NULL) {
        return -1;
    }
    g_memory_arena_table[index] = (FtAddress32)arena;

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
FtAddress32 __cdecl ft_platform_allocate_named_memory_arena_block(long arena_index, unsigned long size)
{
    FtMemoryArena *arena;
    FtMemoryArenaAllocationTable *table;
    FtMemoryArenaAllocationPage *page;
    long table_index, record_index, page_index;
    FtMemoryArenaAllocationRecord *record;
    void *allocation;
    FtMemoryArenaAllocationTable **table_slot;
    FtMemoryArenaAllocationPage **page_slot;
    unsigned long *record_size;


    arena = (FtMemoryArena *)g_memory_arena_table[arena_index];
    table_slot = arena->allocation_tables;
    table_index = 0;

    /* Recomp (étape 3) : chaque boucle vérifie sa borne avant de lire la case.
     * Bizarrerie d'origine : l'original lit d'abord la case suivant la dernière (table, page ou
     * enregistrement pleins) et, si elle n'est pas nulle, continue au-delà. */
    while (table_index < 64 && *table_slot != 0) {
        table = *table_slot;
        page_index = 0;

        while (page_index < 64 && table->pages[page_index] != 0) {
            page_slot = &table->pages[page_index];
            page = *page_slot;
            record_size = &page->records[0].size;
            record_index = 0;

            while (record_index < 16 && *record_size != 0) {
                record_size += 2;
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
                return (FtAddress32)allocation;
            }
            ++page_slot;
            ++page_index;
        }

        if (page_index != 64) {
            page = (FtMemoryArenaAllocationPage *)malloc(sizeof(FtMemoryArenaAllocationPage));
            if (page == 0) {
                return 0;
            }
            table->pages[page_index] = page;
            {
                long clear_count;
                unsigned long *clear_ptr;
                clear_ptr = &page->records[1].size;
                clear_count = 15;
                do {
                    *clear_ptr = 0;
                    clear_ptr += 2;
                } while (--clear_count != 0);
            }

            allocation = malloc(size);
            if (allocation == 0) {
                return 0;
            }
            page->records[0].allocation = allocation;
            page->records[0].size = size;
            return (FtAddress32)allocation;
        }

        ++table_slot;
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
    return (FtAddress32)allocation;
}

/* Origine : 0x0045B0E0 AllocateFromMemoryArena. */
/* Allocate a block from an arena and clear it.
 * Parameters: arena_index selects the arena; byte_count is the block size.
 * Returns: the block address, or 0.
 * The clear is an __asm block (REP STOSD then REP STOSB): MSVC 4.2 gives the
 * original bytes, and like the original no FPO record. */
FtAddress32 __cdecl ft_platform_allocate_from_memory_arena(long arena_index, unsigned long byte_count)
{
    FtAddress32 allocation;

    allocation = ft_platform_allocate_named_memory_arena_block(arena_index, byte_count);
    if (allocation != 0) {
        __asm {
            pushf
            push edi
            cld
            mov edi, allocation
            xor eax, eax
            mov ecx, byte_count
            shr ecx, 2
            rep stos dword ptr [edi]
            mov ecx, byte_count
            and ecx, 3
            rep stos byte ptr [edi]
            pop edi
            popf
        }
    }
    return allocation;
}

/* Origine : 0x0045B130 ReleaseTrackedAllocation. */
/*
 * Parameters: arena_index selects an existing arena; allocation is the block
 * address to find. Returns 1 after free and size reset, or 0 when absent.
 * The address field is deliberately left unchanged, as in the original.
 */
long __cdecl ft_platform_release_tracked_allocation(unsigned long arena_index, FtAddress32 allocation)
{
    FtMemoryArenaAllocationPage **page_slot;
    FtMemoryArenaAllocationRecord *record;
    long table_index = 0;
    FtMemoryArenaAllocationPage *page;
    long page_index;
    FtMemoryArenaAllocationTable **table_slot;
    long record_index;

    table_slot = ((FtMemoryArena *)g_memory_arena_table[arena_index])->allocation_tables;
    do {
        /* pages is the first member; keep a null table null until its test. */
        page_slot = (FtMemoryArenaAllocationPage **)*table_slot;
        if (page_slot != 0) {
            page_index = 0;
            do {
                page = *page_slot;
                if (page != 0) {
                    record_index = 0;
                    record = page->records;
                    do {
                        if (record->allocation == (void *)allocation) {
                            free((void *)allocation);
                            page->records[record_index].size = 0;
                            return 1;
                        }
                        ++record;
                        ++record_index;
                    } while (record_index < 16);
                }
                ++page_slot;
                ++page_index;
            } while (page_index < 64);
        }
        ++table_slot;
        ++table_index;
    } while (table_index < 64);
    return 0;
}

/* Origine : 0x0045B1B0 ReleaseNamedMemoryArena. */
long __cdecl ft_platform_release_named_memory_arena(long arena_index)
{
    FtMemoryArena *arena;
    FtMemoryArenaAllocationTable *table;
    FtMemoryArenaAllocationPage *page;
    long table_index;
    long page_index;
    long record_index;

    arena = (FtMemoryArena *)g_memory_arena_table[arena_index];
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
long __cdecl ft_platform_release_all_named_memory_arenas(void)
{
    long index;

    for (index = 0; index < 256; ++index) {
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
long __cdecl ft_platform_shutdown_memory_subsystem(void)
{
    ft_platform_release_registered_memory_resources();
    ft_platform_release_all_named_memory_arenas();
    return 1;
}

/* Origine : 0x0045B2E0 AcquireRegisteredMemoryResourceHandle. */
long __cdecl ft_platform_acquire_registered_memory_resource_handle(void)
{
    short cursor;
    long index;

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
long __cdecl ft_platform_initialize_indexed_resource_state(void)
{
    long index;
    unsigned short free_index;

    if (g_diag_registered_memory_resources_initialized[0] == 1) {
        return 1;
    }

    g_diag_registered_memory_resources_initialized[0] = 1;
    memset(g_sys_registered_memory_resource_active, 0, 200 * sizeof(long));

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
long __cdecl ft_platform_release_registered_memory_resources(void)
{
    long byte_offset;
    unsigned long category;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 1;
    }

    byte_offset = 0;
    category = 0x10000;
    g_diag_registered_memory_resources_initialized[0] = 0;
    do {
        if (*(long *)((unsigned char *)
                g_sys_registered_memory_resource_active + byte_offset) == 1 &&
            *(unsigned long *)((unsigned char *)
                g_sys_registered_memory_resource_flags + byte_offset) ==
                    category) {
            *(long *)((unsigned char *)
                g_sys_registered_memory_resource_active + byte_offset) = 0;
            ((FtRegisteredMemoryResourceReleaseCallback)
                *(FtCodePtr32 *)((unsigned char *)
                    g_sys_registered_memory_resource_release_callback +
                    byte_offset))(
                        *(unsigned long *)((unsigned char *)
                            g_sys_registered_memory_resource_value +
                            byte_offset));
        }
        byte_offset += 4;
    } while (byte_offset < 800);

    byte_offset = 0;
    category = 0x20000;
    do {
        if (*(long *)((unsigned char *)
                g_sys_registered_memory_resource_active + byte_offset) == 1 &&
            *(unsigned long *)((unsigned char *)
                g_sys_registered_memory_resource_flags + byte_offset) ==
                    category) {
            *(long *)((unsigned char *)
                g_sys_registered_memory_resource_active + byte_offset) = 0;
            ((FtRegisteredMemoryResourceReleaseCallback)
                *(FtCodePtr32 *)((unsigned char *)
                    g_sys_registered_memory_resource_release_callback +
                    byte_offset))(
                        *(unsigned long *)((unsigned char *)
                            g_sys_registered_memory_resource_value +
                            byte_offset));
        }
        byte_offset += 4;
    } while (byte_offset < 800);

    return 1;
}

/* Origine : 0x0045B410 RegisterLftFontCleanupResourceFlag20000. */
long __cdecl ft_platform_register_lft_font_cleanup_resource_flag20000(unsigned long owner)
{
    long slot_index;
    long inactive;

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
long __cdecl ft_platform_register_lft_font_cleanup_resource_flag10000(unsigned long owner)
{
    long slot_index;
    long inactive;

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
long __cdecl ft_platform_clear_registered_memory_resource_slot(unsigned long slot_index)
{
    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }
    g_sys_registered_memory_resource_active[slot_index] = 0;
    return 1;
}


/* Origine : 0x0045B540 DeactivateRegisteredMemoryResourcesByOwner. */
long __cdecl ft_platform_deactivate_registered_memory_resources_by_owner(unsigned long owner)
{
    long byte_offset;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }

    byte_offset = 0;
    do {
        if (*(long *)((unsigned char *)g_sys_registered_memory_resource_active + byte_offset) == 1 &&
            *(unsigned long *)((unsigned char *)g_sys_registered_memory_resource_owner + byte_offset) == owner) {
            *(long *)((unsigned char *)g_sys_registered_memory_resource_active + byte_offset) = 0;
        }
        byte_offset += 4;
    } while (byte_offset < 800);

    return 1;
}

/* Origine : 0x0045B580 ReleaseRegisteredMemoryResourceSlot. */
long __cdecl ft_platform_release_registered_memory_resource_slot(unsigned long slot_index)
{
    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }
    g_sys_registered_memory_resource_active[slot_index] = 0;
    ((FtRegisteredMemoryResourceReleaseCallback)
        g_sys_registered_memory_resource_release_callback[slot_index])(
            g_sys_registered_memory_resource_value[slot_index]);
    return 1;
}

/* Origine : 0x0045B5C0 ReleaseRegisteredMemoryResourcesByOwner. */
long __cdecl ft_platform_release_registered_memory_resources_by_owner(unsigned long owner)
{
    long byte_offset;

    if (g_diag_registered_memory_resources_initialized[0] == 0) {
        return 0;
    }

    byte_offset = 0;
    do {
        if (*(long *)((unsigned char *)
                g_sys_registered_memory_resource_active + byte_offset) == 1 &&
            *(unsigned long *)((unsigned char *)
                g_sys_registered_memory_resource_owner + byte_offset) == owner) {
            *(long *)((unsigned char *)
                g_sys_registered_memory_resource_active + byte_offset) = 0;
            ((FtRegisteredMemoryResourceReleaseCallback)
                *(FtCodePtr32 *)((unsigned char *)
                    g_sys_registered_memory_resource_release_callback +
                    byte_offset))(
                        *(unsigned long *)((unsigned char *)
                            g_sys_registered_memory_resource_value +
                            byte_offset));
        }
        byte_offset += 4;
    } while (byte_offset < 800);

    return 1;
}

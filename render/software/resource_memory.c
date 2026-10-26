/*
 * Renderer resources: state tables, lookup rendering, packed-angle matrices
 * and projection, allocation tables, resource records and their payload
 * variants, packed-angle sines, index chains, renderer descriptors, resource
 * file and 3DS loading, hash tables and mesh texture preparation,
 * 0x0045E740..0x00465CA0. MSVC 4.2 /O2 (engine library).
 *
 * One original file. Its routines share compiler literals that only one
 * object can hold (0x0047AEF8 and 0x0047AF04 are read by 0x0045F0D0/0x0045F160
 * and by 0x00463E00/0x00464D30; 0x0047AF10, 0x0047AF14, 0x0047AF24, 0x0047AF38
 * by 0x0045FC20 and by 0x00463E00..0x00465BF0), and this file compiled alone
 * emits the original literal pool 0x0047AEF0..0x0047AFC7 byte for byte, in the
 * same order (see NATURAL_BUILD_PLAN.md). The assembly module at 0x00465CE5
 * ends the object.
 */
#include "render/software/resource_memory.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "game/data/global_data_links.h"
#include "game/renderer/renderer_registry.h"
#include "game/renderer/renderer_state_initialization.h"

/* ---- Renderer state tables, lookup rendering, packed-angle matrices and
 * projection, 0x0045E740..0x0045F5C0. */
/* Origine : 0x0045E740 InitializeRendererStateTables. */
void __cdecl ft_render_initialize_renderer_state_tables(void)
{
    g_render_empty_pointer_table.free_slot_hint = 0;
    g_render_empty_pointer_table.scan_hint = 0;
    g_render_empty_pointer_table.capacity = 0;
    g_render_empty_pointer_table.entries = 0;
    g_render_resource_index_chain = g_render_empty_pointer_table;
    g_render_resource_record_table = g_render_empty_pointer_table;
    g_render_resource_lookup_table = g_render_empty_pointer_table;
    g_render_variant_table = g_render_empty_pointer_table;
    g_render_allocation_table = g_render_empty_pointer_table;
    g_render_unused_pointer_table = g_render_empty_pointer_table;
    g_render_resource_next_slot = g_render_empty_pointer_table;
    ft_render_initialize_spare_hash_table();
    ft_render_initialize_packed_angle_sine_table();
    ft_render_initialize_default_renderer_resource_descriptor();
    ft_render_initialize_renderer_registry_state();
    ft_render_reset_resource_index_chain_cursor();
    ft_render_initialize_default_resource_lookup_record();
    ft_render_reserve_builtin_resource_record_slots();
    ft_render_initialize_resource_record_registry();
}

/* Origine : 0x0045F5C0 InitializeRendererStateByOffset51FC20. */
void ft_render_initialize_spare_hash_table(void)
{
    ft_render_initialize_state_record_with128_byte_buffer(&g_render_unread_hash_table);
}

/* Origine : 0x0051FD00 g_51FD00. */
FtPointerTableState g_render_empty_pointer_table;

/* Origine : 0x005203A0 g_FtRendererStateByOffset5203A0. */
FtPointerTableState g_render_unused_pointer_table;

/* ---- Allocation tables and resource payload variants, 0x0045F5D0..0x00460850. */

/* Origine : 0x0051FBC8 g_FtDefaultResourceLookupRecord. */
FtResourceLookupRecord g_render_default_resource_lookup_record;

/* Origine : 0x0045F5D0 AllocateMemoryIfNonzero. */
void *ft_render_allocate_memory_if_nonzero(uint32_t size)
{
    if (size == 0) {
        return 0;
    }

    return malloc(size);
}

/* Origine : 0x0045F690 GrowPointerTableCapacity. */
void ft_render_grow_pointer_table_capacity(FtPointerTableState *table)
{
    void **old_entries;
    int32_t index;

    old_entries = table->entries;
    table->entries = (void **)malloc((uint32_t)(table->capacity + 1000) * sizeof(void *));
    for (index = 0; index < table->capacity; ++index) {
        table->entries[index] = old_entries[index];
    }

    for (index = table->capacity; index < table->capacity + 1000; ++index) {
        table->entries[index] = 0;
    }

    table->capacity += 1000;
    free(old_entries);
}

/* Origine : 0x0045F770 InitializeDefaultResourceLookupRecord. */
void ft_render_initialize_default_resource_lookup_record(void)
{
    g_render_default_resource_lookup_record.position.x = 0.0;
    g_render_default_resource_lookup_record.position.y = 0.0;
    g_render_default_resource_lookup_record.position.z = 0.0;
    g_render_default_resource_lookup_record.secondary.values[0] = 0;
    g_render_default_resource_lookup_record.secondary.values[1] = 0;
    g_render_default_resource_lookup_record.secondary.values[2] = 0;
    g_render_default_resource_lookup_record.resource_index = 0;
    (&g_render_resource_lookup_table)->free_slot_hint = 1;
    g_render_default_resource_lookup_record.extra_word = 0;
}

/* Origine : 0x0045F9E0 FreeMemoryIfNonzero. */
void ft_render_free_memory_if_nonzero(void *allocation)
{
    if (allocation != 0) {
        free(allocation);
    }
}

/* Origine : 0x0045FB80 InitializeRendererStateByOffset51FE30. */
void ft_render_reserve_builtin_resource_record_slots(void)
{
    g_render_variant_table.free_slot_hint = 8;
}

/* Origine : 0x004605B0 DuplicateStringAllocation. */
/*
 * Parameters: source is a zero-terminated string or NULL; copy_out receives
 * a newly allocated copy, including its terminator, or NULL for null input.
 * Returns: nothing. Allocation failure is not checked in the original.
 */
void ft_render_duplicate_string_allocation(
    const char *source,
    char **copy_out)
{
    int index;
    char *copy;
    int length;

    length = 0;
    if (source == 0) {
        *copy_out = 0;
        return;
    }

    while (source[length] != '\0') {
        ++length;
    }
    ++length;

    *copy_out = (char *)ft_render_allocate_memory_if_nonzero((uint32_t)length);
    copy = *copy_out;

    for (index = 0; index < length; ++index) {
        copy[index] = source[index];
    }
}

/* ---- Packed-angle sine table, 0x00460870..0x004608D0. */

/* Origine : 0x0051BB60 g_FtPackedAngleSineTable. */
int32_t g_render_packed_angle_sine_table[4096];

/* Origine : 0x00460870 InitializePackedAngleSineTable. */
/* Fill 4096 signed sine samples from the packed-angle phase.
 * Parameters: none. Returns: nothing.
 */
void ft_render_initialize_packed_angle_sine_table(void)
{
    int32_t index;
    double angle;

    /* Separate steps keep the 1/4096 and 6.283192 multiplications apart. */
    for (index = 0; index < 4096; ++index) {
        angle = index / 4096.0;
        angle = angle * 6.283192;
        g_render_packed_angle_sine_table[index] = (int32_t)(sin(angle) * 2147418112.0);
    }
}

/* ---- Resource names as zero-terminated chains of record indices, 0x004608F0..0x00460C20. */

/* Origine : 0x004608F0 InitializeRendererStateByOffset51FE98. */
/* Start automatic chain slot selection at index one.
 * Parameters: none. Returns: nothing.
 */
void ft_render_reset_resource_index_chain_cursor(void)
{
    g_render_resource_index_chain.free_slot_hint = 1;
}

/* ---- Resource records, renderer descriptors and their registry, 0x00460C80..0x00461B90. */

/* Origine : 0x00460C80 InitializeResourceRecordRegistry. */
/* Initialize the default record and both resource lookup states.
 * Parameters: none.
 * Returns: nothing.
 */
void ft_render_initialize_resource_record_registry(void)
{
    FtDefaultResourceRecord *record = &g_render_default_resource_record;

    ft_render_initialize_state_record_with128_byte_buffer(&g_render_resource_name_hash_table);
    record->name = "default";
    record->shading_scale = 1.0;
    record->shading_word_d = 0;
    record->reference_count = 0;
    record->option_byte = 0;
    record->shading_coefficient_c = 0.4;
    record->diffuse_coefficient = 0.5;
    record->shading_coefficient_a = 0.1;
    {
        /* Keep the pointer local: direct field writes add three reloads. */
        int32_t *serialized_block = (int32_t *)ft_render_allocate_memory_if_nonzero(16);

        record->serialized_block = serialized_block;
        serialized_block[0] = 12;
        serialized_block[1] = 0;
        serialized_block[2] = 4095;
        serialized_block[3] = 0;
    }
    g_render_resource_record_table.free_slot_hint = 1;
}

/* Origine : 0x00461300 InitializeDefaultRendererResourceDescriptor. */
/* Initialize the default renderer descriptor and next free slot.
 * Parameters: none.
 * Returns: nothing.
 */
void ft_render_initialize_default_renderer_resource_descriptor(void)
{
    g_render_default_renderer_resource_name_pointer.name = "default";
    g_render_default_renderer_resource_name_pointer.row_bytes = 0;
    g_render_default_renderer_resource_name_pointer.row_count = 0;
    g_render_default_renderer_resource_name_pointer.reserved_0c = 0;
    g_render_default_renderer_resource_name_pointer.data = 0;
    g_render_default_renderer_resource_name_pointer.row_stride = 0;
    g_render_default_renderer_resource_name_pointer.owned_name_copy = 0;
    g_render_resource_next_slot.free_slot_hint = 1;
}

/* Origine : 0x004613D0 CopyRendererResourceDescriptorData. */
/* Copy descriptor pixels row by row using each row stride.
 * Parameters: source and destination descriptors.
 * Returns: nothing.
 */
void ft_render_copy_renderer_resource_descriptor_data(const FtRendererResourceDescriptor *source, FtRendererResourceDescriptor *destination)
{
    int32_t column;
    int32_t row;
    const uint8_t *source_row;
    uint8_t *destination_row;

    source_row = source->data;
    destination_row = destination->data;
    for (row = 0; row < source->row_count; ++row) {
        for (column = 0; column < source->row_bytes; ++column) {
            destination_row[column] = source_row[column];
        }
        source_row += source->row_stride;
        destination_row += destination->row_stride;
    }
}

/* Origine : 0x00461410 CopyRendererResourceDescriptorByIndex. */
/* Copy a descriptor by index, falling back to the default descriptor.
 * Parameters: destination descriptor, table index.
 * Returns: nothing.
 */
void ft_render_copy_renderer_resource_descriptor_by_index(
    FtRendererResourceDescriptor *destination,
    int32_t index)
{
    const FtRendererResourceDescriptor *source;

    if (index <= 0 || index >= g_render_resource_next_slot.capacity) {
        *destination = g_render_default_renderer_resource_name_pointer;
        return;
    }

    source = (const FtRendererResourceDescriptor *)g_render_resource_next_slot.entries[index];
    if (source == 0) {
        *destination = g_render_default_renderer_resource_name_pointer;
        return;
    }

    *destination = *source;
    destination->owned_name_copy = 0;
    destination->owned_data_copy = 0;
}

/* Origine : 0x00461490 ManageRendererResourceDescriptor. */
/* Store or remove a renderer descriptor and its allocations.
 * Parameters: source descriptor or null, requested index (0 : first free one).
 * Returns: selected index, or zero.
 */
int32_t ft_render_manage_renderer_resource_descriptor(
    const FtRendererResourceDescriptor *descriptor,
    int32_t index)
{
    FtPointerTableState *table = &g_render_resource_next_slot;
    FtRendererResourceDescriptor *destination;
    int32_t next;

    for (;;) {
        if (descriptor == 0) {
            if (index > 0 && index < table->capacity) {
                destination = (FtRendererResourceDescriptor *)table->entries[index];
                if (destination != 0) {
                    ft_render_free_memory_if_nonzero(destination->name);
                    ft_render_release_renderer_registry_allocation(destination);
                }
                if ((int32_t)table->free_slot_hint > index) {
                    table->free_slot_hint = (uint32_t)index;
                }
                ft_render_free_memory_if_nonzero(table->entries[index]);
                table->entries[index] = 0;
            }
            return 0;
        }
        if (index == 0) {
            if ((int32_t)table->free_slot_hint >= table->capacity) {
                ft_render_grow_pointer_table_capacity(table);
                continue;
            }
            index = (int32_t)table->free_slot_hint;
            next = index + 1;
            while (next < table->capacity && table->entries[next] != 0) {
                ++next;
            }
            table->free_slot_hint = (uint32_t)next;
        } else if (index < 0 || index >= table->capacity) {
            return 0;
        }
        break;
    }
    destination = (FtRendererResourceDescriptor *)table->entries[index];
    if (destination == 0) {
        destination = (FtRendererResourceDescriptor *)
            ft_render_allocate_memory_if_nonzero(sizeof(FtRendererResourceDescriptor));
        table->entries[index] = destination;
    } else {
        ft_render_free_memory_if_nonzero(destination->name);
        ft_render_release_renderer_registry_allocation(destination);
    }

    /* Copie du descripteur, puis de son nom et de ses pixels (dans une page d'images). */
    *destination = *descriptor;
    ft_render_duplicate_string_allocation(destination->name, &destination->name);
    ft_render_allocate_renderer_descriptor_storage(destination);
    return index;
}

/* Registry storage views; external data retain their existing owners. */

/* Origine : 0x00461600 InitializeRendererRegistryState. */
/* Clear the six-word registry template, lookup table and list head. */
void ft_render_initialize_renderer_registry_state(void)
{
    g_render_image_page_block_template.previous = 0;
    g_render_image_page_block_template.next = 0;
    g_render_image_page_block_template.entries = 0;
    g_render_image_page_block_template.range_start = 0;
    g_render_image_page_block_template.range_end = 0;
    g_render_image_page_block_template.aligned_storage = 0;
    memset(g_render_registry_row_buckets, 0, sizeof(g_render_registry_row_buckets));
    g_render_image_page_list_head = 0;
}

/* Origine : 0x00461660 AllocateRendererDescriptorStorage. */
/* Range les pixels d'un descripteur dans une page d'images, puis y copie ses lignes.
 * Parameter: descriptor; Returns: nothing.
 */
void ft_render_allocate_renderer_descriptor_storage(FtRendererResourceDescriptor *descriptor)
{
    FtRendererResourceDescriptor source;
    FtRendererRegistryBucketNode *bucket;
    FtRendererRegistryBlock *outer_block;
    FtRendererRegistryBlock *insertion;
    FtRendererRegistryBlock *block;

    /* Deux chemins creent le bucket puis recommencent la validation. */
    while (descriptor->row_count > 0) {
        if (descriptor->row_count > 256 ||
            descriptor->row_bytes <= 0 || descriptor->row_bytes > 256) {
            return;
        }
        bucket = g_render_registry_row_buckets[descriptor->row_count];
        if (bucket == 0) {
            ft_render_ensure_renderer_registry_row_bucket(descriptor->row_count, g_render_image_page_list_head);
            continue;
        }
        for (;;) {
            if (bucket == 0) {
                break;
            }
            outer_block = bucket->block;
            insertion = ft_render_find_renderer_registry_range_insertion(
                descriptor->row_bytes,
                outer_block->entries);
            if (insertion != 0) {
                block = (FtRendererRegistryBlock *)
                    ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
                *block = g_render_image_page_block_template;
                if (insertion == FT_RENDER_REGISTRY_LEADING_GAP) {
                    block->range_end = descriptor->row_bytes;
                    block->aligned_storage = outer_block->aligned_storage + block->range_start;
                    block->next = outer_block->entries;
                    if (block->next != 0) {
                        block->next->previous = block;
                    }
                    outer_block->entries = block;
                } else {
                    block->range_start = insertion->range_end;
                    block->range_end = insertion->range_end + descriptor->row_bytes;
                    block->aligned_storage = outer_block->aligned_storage + block->range_start;
                    ft_render_link_renderer_registry_block_between(insertion, block, insertion->next);
                }
                source = *descriptor;
                descriptor->data = block->aligned_storage;
                descriptor->row_stride = 256;
                ft_render_copy_renderer_resource_descriptor_data(&source, descriptor);
                return;
            }
            bucket = bucket->next;
        }

        ft_render_ensure_renderer_registry_row_bucket(descriptor->row_count, g_render_image_page_list_head);
    }
}

/* Origine : 0x004617C0 LinkRendererRegistryBlockBetween. */
/* Link a block between its previous and next neighbors.
 * Parameters: previous block, new block, next block; Returns: nothing.
 */
void ft_render_link_renderer_registry_block_between(
    FtRendererRegistryBlock *previous,
    FtRendererRegistryBlock *block,
    FtRendererRegistryBlock *next)
{
    block->next = next;
    block->previous = previous;
    if (previous != 0) {
        previous->next = block;
    }
    if (next != 0) {
        next->previous = block;
    }
}

/* Origine : 0x004617F0 EnsureRendererRegistryRowBucket. */
/*
 * Find room for a row range, create its registry block, and link the row bucket.
 * Parameters:
 *   row_count: range length and index in the row bucket lookup table.
 *   head: first storage block to scan; a null head triggers block creation.
 * Returns: nothing.
 */
void ft_render_ensure_renderer_registry_row_bucket(
    int32_t row_count,
    FtRendererRegistryBlock *head)
{
    FtRendererRegistryBucketNode *bucket;
    FtRendererRegistryBlock *insertion;
    FtRendererRegistryBlock *block;

    for (;;) {
        if (head == 0) {
            ft_render_create_renderer_registry_block();
            head = g_render_image_page_list_head;
            continue;
        }
        for (;;) {
            if (head == 0) {
                break;
            }
            insertion = ft_render_find_renderer_registry_range_insertion(row_count, head->entries);
            if (insertion == 0) {
                head = head->next;
                continue;
            }

            block = (FtRendererRegistryBlock *)
                ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
            *block = g_render_image_page_block_template;
            if (insertion == FT_RENDER_REGISTRY_LEADING_GAP) {
                block->range_end = row_count;
                /* Rows are 256 bytes wide. */
                block->aligned_storage = head->aligned_storage + (block->range_start << 8);
                block->next = head->entries;
                if (block->next != 0) {
                    block->next->previous = block;
                }
                head->entries = block;
            } else {
                block->range_start = insertion->range_end;
                block->range_end = insertion->range_end + row_count;
                block->aligned_storage = head->aligned_storage + (block->range_start << 8);
                ft_render_link_renderer_registry_block_between(insertion, block, insertion->next);
            }
            goto link_bucket;
        }

        ft_render_create_renderer_registry_block();
        head = g_render_image_page_list_head;
    }

link_bucket:
    bucket = (FtRendererRegistryBucketNode *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBucketNode));
    bucket->next = g_render_registry_row_buckets[row_count];
    bucket->block = block;
    g_render_registry_row_buckets[row_count] = bucket;
}

/* Origine : 0x00461910 CreateRendererRegistryBlock. */
/* Crée une page d'images (64 Kio alignés sur 64 Kio) en tête de la liste des pages. */
void ft_render_create_renderer_registry_block(void)
{
    FtRendererRegistryBlock *block = (FtRendererRegistryBlock *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
    *block = g_render_image_page_block_template;
    block->next = g_render_image_page_list_head;
    block->aligned_storage = ft_render_allocate_aligned_memory(65536, 65536);
    if (g_render_image_page_list_head != 0) {
        g_render_image_page_list_head->previous = block;
    }
    g_render_image_page_list_head = block;
}

/* Origine : 0x00461970 AllocateAlignedMemory. */
/* Allocation alignée ; l'allocation brute est rangée juste avant le résultat.
 * Recomp (étape 8.3) : cette case a la taille d'un pointeur (4 octets à l'origine). */
uint8_t *ft_render_allocate_aligned_memory(uint32_t size, uint32_t alignment)
{
    uint8_t *raw_allocation;
    uint8_t *result;

    raw_allocation = (uint8_t *)ft_render_allocate_memory_if_nonzero(
        size + alignment + (uint32_t)sizeof(void *));
    result = raw_allocation + alignment + sizeof(void *);
    result -= ((uintptr_t)raw_allocation + sizeof(void *)) % alignment;
    ((void **)result)[-1] = raw_allocation;
    return result;
}

/* Origine : 0x004619A0 FindRendererRegistryRangeInsertion. */
/* Find a gap of the requested width in the ordered block list.
 * Parameters: width, first block.
 * Returns: insertion block, -1 for the leading gap, or null when full.
 */
FtRendererRegistryBlock *ft_render_find_renderer_registry_range_insertion(
    int32_t width,
    FtRendererRegistryBlock *block)
{
    FtRendererRegistryBlock *next;
    int32_t next_start;

    if (block == 0) {
        return FT_RENDER_REGISTRY_LEADING_GAP;
    }
    if (block->range_start >= width) {
        return FT_RENDER_REGISTRY_LEADING_GAP;
    }

    do {
        next = block->next;
        next_start = 256;
        if (next != 0) {
            next_start = next->range_start;
        }
        if (next_start - block->range_end >= width) {
            return block;
        }
        block = next;
    } while (next != 0);

    return 0;
}

/* Origine : 0x004619E0 ReleaseRendererRegistryAllocation. */
/* Libère la place d'un descripteur dans sa page d'images ; un bloc de lignes vide est retiré,
 * une page vide libérée. L'adresse des pixels désigne la page (bits hauts), le bloc de lignes
 * (bits hauts et ligne) et la plage (adresse exacte).
 * Parameter: descriptor; Returns: nothing.
 */
void ft_render_release_renderer_registry_allocation(FtRendererResourceDescriptor *allocation)
{
    FtRendererRegistryBlock *outer;
    FtRendererRegistryBlock *middle;
    FtRendererRegistryBlock *leaf;
    uintptr_t address;
    FtRendererRegistryBucketNode *link;
    FtRendererRegistryBucketNode *previous_link;
    uintptr_t outer_key;
    uintptr_t middle_key;
    int32_t bucket_index;
    int32_t range_width;

    bucket_index = allocation->row_count;
    if (bucket_index <= 0 || bucket_index > 256) {
        return;
    }
    range_width = allocation->row_bytes;
    if (range_width <= 0 || range_width > 256) {
        return;
    }

    address = (uintptr_t)allocation->data;
    outer = g_render_image_page_list_head;
    outer_key = address & ~(uintptr_t)0xFFFF;
    middle_key = address & ~(uintptr_t)0xFF;
    if (outer == 0) {
        return;
    }
    while ((uintptr_t)outer->aligned_storage != outer_key) {
        outer = outer->next;
        if (outer == 0) {
            return;
        }
    }

    middle = outer->entries;
    while ((uintptr_t)middle->aligned_storage != middle_key) {
        middle = middle->next;
        if (middle == 0) {
            return;
        }
    }

    leaf = middle->entries;
    while ((uintptr_t)leaf->aligned_storage != address) {
        leaf = leaf->next;
        if (leaf == 0) {
            return;
        }
    }

    previous_link = 0;
    link = g_render_registry_row_buckets[bucket_index];
    while (link->block != middle) {
        previous_link = link;
        link = link->next;
        if (link == 0) {
            return;
        }
    }

    if (leaf->next == 0 && leaf->previous == 0) {
        if (middle->next == 0 && middle->previous == 0) {
            ft_render_free_aligned_memory(outer->aligned_storage);
            if (outer->previous != 0) {
                outer->previous->next = outer->next;
            } else {
                g_render_image_page_list_head = outer->next;
            }
            if (outer->next != 0) {
                outer->next->previous = outer->previous;
            }
            ft_render_free_memory_if_nonzero(outer);
        } else {
            if (middle->previous != 0) {
                middle->previous->next = middle->next;
            } else {
                outer->entries = middle->next;
            }
            if (middle->next != 0) {
                middle->next->previous = middle->previous;
            }
        }

        if (previous_link != 0) {
            previous_link->next = link->next;
        } else {
            g_render_registry_row_buckets[allocation->row_count] = link->next;
        }
        ft_render_free_memory_if_nonzero(link);
        ft_render_free_memory_if_nonzero(middle);
    } else {
        if (leaf->previous != 0) {
            leaf->previous->next = leaf->next;
        } else {
            middle->entries = leaf->next;
        }
        if (leaf->next != 0) {
            leaf->next->previous = leaf->previous;
        }
    }

    ft_render_free_memory_if_nonzero(leaf);
}

/* Origine : 0x0051FF58 g_FtRendererRegistryLookupByOffset51FF58. */
FtRendererRegistryBucketNode *g_render_registry_row_buckets[FT_RENDER_REGISTRY_ROW_BUCKETS];

/* Origine : 0x00520370 g_FtResourceNameHashTableByOffset520370. */
FtHashTableState g_render_resource_name_hash_table;

/* Origine : 0x004BACE8 g_FtQuantizedPaletteInitializationPending. */
int32_t g_render_quantized_palette_initialization_pending = 1;
/* Origine : 0x004BACEC g_FtRendererResourceConversionPending. */
int32_t g_render_resource_conversion_pending = 0;

/* Origine : 0x0051AAE0 g_FtDefaultResourceRecord. */
FtDefaultResourceRecord g_render_default_resource_record;

/* Default renderer descriptor (index 0); the block keeps the name of its
 * first word. */
/* Origine : 0x0051FB88 g_FtDefaultRendererResourceNamePointer. */
FtRendererResourceDescriptor g_render_default_renderer_resource_name_pointer;

/* Origine : 0x00461B90 FreeAlignedMemory. */
/* Free the allocation base stored immediately before the aligned pointer. */
void ft_render_free_aligned_memory(uint8_t *aligned_allocation)
{
    ft_render_free_memory_if_nonzero(((void **)aligned_allocation)[-1]);
}

/* ---- Hash tables and keyed record storage, 0x00463860..0x00463BE0. */

/* Origine : 0x00463BE0 InitializeStateRecordWith128ByteBuffer. */
/*
 * Allocate and clear a 128-byte array for sixteen hash entries.
 *
 * Parameters:
 *   state: receives the entry address, capacity sixteen, mask fifteen and count zero.
 * Returns: nothing.
 */
void ft_render_initialize_state_record_with128_byte_buffer(FtHashTableState *state)
{
    int32_t index;

    state->entries = (FtHashTableEntry *)ft_render_allocate_memory_if_nonzero(128u);
    for (index = 0; index < 16; ++index) {
        (state->entries)[index].hash = 0;
        (state->entries)[index].value = 0;
    }

    state->mask = 15;
    state->count = 0;
    state->capacity = 16;
}

/* Origine : 0x00465CA0 AddVec3dInPlace. */
/*
 * Ajoute un vecteur 3D au vecteur destination.
 *
 * Parameters:
 *   destination: vecteur modifie en place.
 *   addend: vecteur ajoute.
 * Returns: nothing.
 */
void ft_render_add_vec3d_in_place(
    FtVec3d *destination,
    const FtVec3d *addend)
{
    destination->x += addend->x;
    destination->y += addend->y;
    destination->z += addend->z;
}

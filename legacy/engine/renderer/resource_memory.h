/* Declarations of renderer/resource_memory.c (one original file, see there). */
#ifndef FUNTRACKS_RESOURCE_MEMORY_H
#define FUNTRACKS_RESOURCE_MEMORY_H

#include "base_types.h"
#include "renderer/graphics_dispatch.h"

/* ---- Allocation tables and resource payload variants. */

/**
 * Table extensible de pointeurs (allocations, enregistrements de ressources, instances...) : la
 * capacité croît de 1000 entrées ; une entrée nulle est libre.
 */
typedef struct FtPointerTableState {
    uint32_t free_slot_hint;   /**< Plus petit indice peut-être libre ; certaines tables y gardent un premier indice réservé. */
    uint32_t scan_hint;        /**< Indice de départ d'une recherche (haut de pile des allocations, prochaine place des instances). */
    int32_t capacity;
    FtAddress32 *entries;
} FtPointerTableState;

typedef struct FtResourceLookupSecondaryFields {
    uint32_t values[3];
} FtResourceLookupSecondaryFields;

/* The 44-byte lookup record: position and renderer resource index.
 * It uses four-byte packing in every view. */
#pragma pack(push, 4)
typedef struct FtResourceLookupRecord {
    FtVec3d position;
    FtResourceLookupSecondaryFields secondary;
    int32_t resource_index;
    uint32_t extra_word;
} FtResourceLookupRecord;
#pragma pack(pop)



extern FtResourceLookupRecord g_render_default_resource_lookup_record;
extern FtPointerTableState g_render_allocation_table;
extern FtPointerTableState g_render_resource_next_slot;
extern FtPointerTableState g_render_variant_table;
/* This declaration order preserves the lookup CMP operands and exact neighbors
 * under MSVC 4.2 /O2. See historical/0045F8E0/summary.json. */
extern FtPointerTableState g_render_resource_lookup_table;
extern FtPointerTableState g_render_resource_record_table;

FtAddress32 ft_render_allocate_memory_if_nonzero(uint32_t size);

void ft_render_grow_pointer_table_capacity(FtPointerTableState *table);

void ft_render_initialize_default_resource_lookup_record(void);

void ft_render_free_memory_if_nonzero(FtAddress32 allocation);

void ft_render_reserve_builtin_resource_record_slots(void);

/*
 * Parameters: source is a zero-terminated string or NULL; copy_out receives
 * a newly allocated copy, including its terminator, or NULL for null input.
 * Returns: nothing. Allocation failure is not checked in the original.
 */
void ft_render_duplicate_string_allocation(
    const char *source,
    char **copy_out);


/* ---- Hash tables and keyed record storage. */

typedef struct FtHashTableEntry {
    uint32_t hash;       /* +0x00 */
    uint32_t value;      /* +0x04 */
} FtHashTableEntry;

/* État d'une table de hachage (16 octets en 32 bits). */
typedef struct FtHashTableState {
    int32_t capacity;            /* +0x00: number of entry slots */
    int32_t count;               /* +0x04: occupied entry count */
    uint32_t mask;               /* +0x08: wraps the probe slot */
    FtHashTableEntry *entries;   /* +0x0C: entry array */
} FtHashTableState;


void ft_render_initialize_state_record_with128_byte_buffer(FtHashTableState *state);


/* ---- Resource records, renderer descriptors and their registry. */

#pragma pack(push, 1)
typedef struct FtDefaultResourceRecord {
    const char *name;
    int32_t reference_count;
    int32_t delete_when_unreferenced;
    float shading_scale;
    float shading_coefficient_a;
    float diffuse_coefficient;
    float shading_coefficient_c;
    int32_t shading_word_d;
    char option_byte;
    int32_t *serialized_block;
    const char *owned_name_copy;
    void *owned_blob_copy;
    char remaining_fields[32];
} FtDefaultResourceRecord;
typedef struct FtCopiedRendererResourceDescriptor {
    const char *name;
    int32_t row_bytes;
    int32_t row_count;
    uint32_t reserved_0c;
    unsigned char *data;
    int32_t row_stride;
    const char *owned_name_copy;
    unsigned char *owned_data_copy;
    char unused_tail[32];
} FtCopiedRendererResourceDescriptor;
#pragma pack(pop)
typedef struct FtRendererResourceDescriptor { uint32_t fields[16]; } FtRendererResourceDescriptor;
typedef struct FtRendererResourceTableState {
    int32_t next_slot_00;
    int32_t scan_hint;
    int32_t capacity_08;
    FtAddress32 *entries_0c;
} FtRendererResourceTableState;
/* Allocation and descriptor helpers retain their proven x86 address ABI. */
extern void ft_render_allocate_renderer_descriptor_storage(FtRendererResourceDescriptor *descriptor);
extern void ft_render_release_renderer_registry_allocation(FtRendererResourceDescriptor *descriptor);
/* Original data owner remains global_data_links.c. */
extern FtDefaultResourceRecord g_render_default_resource_record;
/** Table de hachage des noms de ressources (hachage du nom vers indice d'enregistrement). Origine : 0x00520370. */
extern FtHashTableState g_render_resource_name_hash_table;
extern FtPointerTableState g_render_resource_next_slot;
/* Globals defined in resource_record.c. Their original object boundary is unproven. */
/* Declaration order preserves the descriptor cursor comparisons in MSVC 4.2. */
extern FtCopiedRendererResourceDescriptor g_render_default_renderer_resource_name_pointer;
void ft_render_initialize_resource_record_registry(void);
void ft_render_initialize_default_renderer_resource_descriptor(void);
void ft_render_copy_renderer_resource_descriptor_data(const FtCopiedRendererResourceDescriptor *source, FtCopiedRendererResourceDescriptor *destination);
void ft_render_copy_renderer_resource_descriptor_by_index(
    FtRendererResourceDescriptor *destination,
    int32_t index);
int32_t ft_render_manage_renderer_resource_descriptor(
    const FtRendererResourceDescriptor *descriptor,
    int32_t index);

/* Registry node layout follows the six-word template at 0x0051FC00. */
typedef struct FtRendererRegistryBlock {
    int32_t range_start;
    int32_t range_end;
    unsigned char *aligned_storage;
    struct FtRendererRegistryBlock *entries;
    struct FtRendererRegistryBlock *previous;
    struct FtRendererRegistryBlock *next;
} FtRendererRegistryBlock;

typedef struct FtRendererRegistryBucketNode {
    struct FtRendererRegistryBucketNode *next;
    FtRendererRegistryBlock *block;
} FtRendererRegistryBucketNode;

/* Release searches the same layout by the stored address at offset 8. */
typedef struct FtRendererRegistryNode {
    int32_t range_start;
    int32_t range_end;
    uint32_t key_08; /* Full 32-bit allocation address. */
    struct FtRendererRegistryNode *child_0c;
    struct FtRendererRegistryNode *previous_10;
    struct FtRendererRegistryNode *next_14;
} FtRendererRegistryNode;

typedef struct FtRendererRegistryBucketLink {
    struct FtRendererRegistryBucketLink *next_00;
    FtRendererRegistryNode *node_04;
} FtRendererRegistryBucketLink;


/* Definitions remain in renderer_registry.c and global_data_links.c. */
extern FtRendererRegistryBlock g_render_image_page_block_template;
extern FtAddress32 g_render_image_page_list_head;
/** Nombre de listes du registre, une par nombre de lignes (0 à 256). */
#define FT_RENDER_REGISTRY_ROW_BUCKETS 257
/** Listes de blocs du registre, indexées par nombre de lignes. Origine : 0x0051FF58. */
extern FtAddress32 g_render_registry_row_buckets[FT_RENDER_REGISTRY_ROW_BUCKETS];
extern uint32_t ft_render_allocate_aligned_memory(uint32_t size, uint32_t alignment);
void ft_render_free_aligned_memory(uint32_t allocation);
void ft_render_link_renderer_registry_block_between(FtRendererRegistryBlock *previous,
    FtRendererRegistryBlock *block, FtRendererRegistryBlock *next);
void ft_render_ensure_renderer_registry_row_bucket(int32_t row_count, FtRendererRegistryBlock *head);
void ft_render_create_renderer_registry_block(void);
FtRendererRegistryBlock *ft_render_find_renderer_registry_range_insertion(int32_t width,
    FtRendererRegistryBlock *block);

void ft_render_initialize_renderer_registry_state(void);


/* ---- Packed-angle sine table. */


extern int32_t g_render_packed_angle_sine_table[4096];

void ft_render_initialize_packed_angle_sine_table(void);


/* ---- Resource index chains. */


/* Keep the cursor in its existing contiguous data owner. */
extern FtPointerTableState g_render_resource_index_chain;

void ft_render_reset_resource_index_chain_cursor(void);


/* ---- Resource file selection and parsers. */



/* ---- 3DS stream parsing and texture file loading. */







/* ---- Five-slot allocation records and growable dword arrays. */



/* ---- Empty two-argument routine (role unknown). */

/* ---- RGB textures, palettes and mesh geometry preparation. */





extern int32_t g_render_resource_conversion_pending;

/* Origine : 0x00465CA0 ft_render_add_vec3d_in_place. */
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
    const FtVec3d *addend);


/* ---- Renderer state tables, lookup rendering, packed-angle matrices and projection. */

/* ---- Types ---------------------------------------------------------- */












/* ---- Globals -------------------------------------------------------- */

extern FtPointerTableState g_render_empty_pointer_table;
/** Table de pointeurs remise à vide à l'initialisation ; aucune routine ne la lit. Origine : 0x005203A0. */
extern FtPointerTableState g_render_unused_pointer_table;

extern int32_t g_render_quantized_palette_initialization_pending;
extern int32_t g_render_resource_conversion_pending;

extern int32_t g_render_packed_angle_sine_table[0x1000];

extern FtHashTableState g_render_unread_hash_table;

/* ---- External routines ---------------------------------------------- */


/* ---- Routines of this unit ------------------------------------------ */

void __cdecl ft_render_initialize_renderer_state_tables(void);
void ft_render_initialize_spare_hash_table(void);


#endif

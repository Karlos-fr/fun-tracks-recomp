/* Declarations of renderer/resource_memory.c (one original file, see there). */
#ifndef FUNTRACKS_RESOURCE_MEMORY_H
#define FUNTRACKS_RESOURCE_MEMORY_H

#include "game/base_types.h"
#include "render/software/graphics_dispatch.h"

/* ---- Allocation tables and resource payload variants. */

/**
 * Table extensible de pointeurs (allocations, enregistrements de ressources, instances...) : la
 * capacité croît de 1000 entrées ; une entrée nulle est libre.
 */
typedef struct FtPointerTableState {
    uint32_t free_slot_hint;   /**< Plus petit indice peut-être libre ; certaines tables y gardent un premier indice réservé. */
    uint32_t scan_hint;        /**< Indice de départ d'une recherche (haut de pile des allocations, prochaine place des instances). */
    int32_t capacity;
    void **entries;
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
/* This declaration order preserves the lookup CMP operands and exact neighbors
 * under MSVC 4.2 /O2. See historical/0045F8E0/summary.json. */

void *ft_render_allocate_memory_if_nonzero(uint32_t size);

void ft_render_grow_pointer_table_capacity(FtPointerTableState *table);

void ft_render_initialize_default_resource_lookup_record(void);

void ft_render_free_memory_if_nonzero(void *allocation);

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
#pragma pack(pop)
/**
 * Descripteur d'une image du rendu logiciel (64 octets en 32 bits). Rangée par
 * ft_render_manage_renderer_resource_descriptor, l'image est recopiée dans une page d'images :
 * data pointe alors dans la page et row_stride vaut 256.
 */
typedef struct FtRendererResourceDescriptor {
    char *name;                   /* +0x00, nom (copie possédée ; 0 pour les images du jeu) */
    int32_t row_bytes;            /* +0x04, largeur en octets */
    int32_t row_count;            /* +0x08, hauteur en lignes */
    uint32_t reserved_0c;
    uint8_t *data;                /* +0x10, pixels */
    int32_t row_stride;           /* +0x14, pas entre deux lignes */
    const char *owned_name_copy;  /* +0x18, remis à 0 par la copie par indice */
    uint8_t *owned_data_copy;     /* +0x1C, remis à 0 par la copie par indice */
    uint32_t unused_tail[8];
} FtRendererResourceDescriptor;
/** Range les pixels d'un descripteur dans une page d'images, puis y copie ses lignes.
 * Parameter: descriptor; Returns: nothing.
 */
void ft_render_allocate_renderer_descriptor_storage(FtRendererResourceDescriptor *descriptor);
/** Libère la place d'un descripteur dans sa page d'images ; un bloc de lignes vide est retiré,
 * une page vide libérée. L'adresse des pixels désigne la page (bits hauts), le bloc de lignes
 * (bits hauts et ligne) et la plage (adresse exacte).
 * Parameter: descriptor; Returns: nothing.
 */
void ft_render_release_renderer_registry_allocation(FtRendererResourceDescriptor *descriptor);
/* Original data owner remains global_data_links.c. */
extern FtDefaultResourceRecord g_render_default_resource_record;
/** Table de hachage des noms de ressources (hachage du nom vers indice d'enregistrement). Origine : 0x00520370. */
extern FtHashTableState g_render_resource_name_hash_table;
/* Globals defined in resource_record.c. Their original object boundary is unproven. */
/* Declaration order preserves the descriptor cursor comparisons in MSVC 4.2. */
extern FtRendererResourceDescriptor g_render_default_renderer_resource_name_pointer;
void ft_render_initialize_resource_record_registry(void);
void ft_render_initialize_default_renderer_resource_descriptor(void);
void ft_render_copy_renderer_resource_descriptor_data(const FtRendererResourceDescriptor *source, FtRendererResourceDescriptor *destination);
void ft_render_copy_renderer_resource_descriptor_by_index(
    FtRendererResourceDescriptor *destination,
    int32_t index);
int32_t ft_render_manage_renderer_resource_descriptor(
    const FtRendererResourceDescriptor *descriptor,
    int32_t index);

/* Bloc du registre des pages d'images : une page (64 Kio), un bloc de lignes d'une page ou une
 * plage d'octets d'un bloc de lignes ; entries est la liste des blocs contenus. */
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

/** Résultat de ft_render_find_renderer_registry_range_insertion : la place libre est en tête. */
#define FT_RENDER_REGISTRY_LEADING_GAP ((FtRendererRegistryBlock *)-1)

/* Definitions remain in renderer_registry.c and global_data_links.c. */
/** Nombre de listes du registre, une par nombre de lignes (0 à 256). */
#define FT_RENDER_REGISTRY_ROW_BUCKETS 257
/** Listes de blocs du registre, indexées par nombre de lignes. Origine : 0x0051FF58. */
extern FtRendererRegistryBucketNode *g_render_registry_row_buckets[FT_RENDER_REGISTRY_ROW_BUCKETS];
/** Allocation alignée ; l'allocation brute est rangée juste avant le résultat.
 * Recomp (étape 8.3) : cette case a la taille d'un pointeur (4 octets à l'origine). */
uint8_t *ft_render_allocate_aligned_memory(uint32_t size, uint32_t alignment);
void ft_render_free_aligned_memory(uint8_t *allocation);
void ft_render_link_renderer_registry_block_between(FtRendererRegistryBlock *previous,
    FtRendererRegistryBlock *block, FtRendererRegistryBlock *next);
void ft_render_ensure_renderer_registry_row_bucket(int32_t row_count, FtRendererRegistryBlock *head);
/** Crée une page d'images (64 Kio alignés sur 64 Kio) en tête de la liste des pages. */
void ft_render_create_renderer_registry_block(void);
FtRendererRegistryBlock *ft_render_find_renderer_registry_range_insertion(int32_t width,
    FtRendererRegistryBlock *block);

void ft_render_initialize_renderer_registry_state(void);

/* ---- Packed-angle sine table. */

extern int32_t g_render_packed_angle_sine_table[4096];

void ft_render_initialize_packed_angle_sine_table(void);

/* ---- Resource index chains. */

/* Keep the cursor in its existing contiguous data owner. */

void ft_render_reset_resource_index_chain_cursor(void);

/* ---- Mesh geometry helpers. */

extern int32_t g_render_resource_conversion_pending;

/**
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

/* ---- Renderer state tables. */

/* ---- Globals -------------------------------------------------------- */

extern FtPointerTableState g_render_empty_pointer_table;
/** Table de pointeurs remise à vide à l'initialisation ; aucune routine ne la lit. Origine : 0x005203A0. */
extern FtPointerTableState g_render_unused_pointer_table;

extern int32_t g_render_quantized_palette_initialization_pending;
extern int32_t g_render_resource_conversion_pending;



/* ---- Routines of this unit ------------------------------------------ */

void __cdecl ft_render_initialize_renderer_state_tables(void);
void ft_render_initialize_spare_hash_table(void);

#endif

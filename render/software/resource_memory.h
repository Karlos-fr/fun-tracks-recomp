/**
 * @file resource_memory.h
 * @brief Ressources du rendu (voir resource_memory.c).
 */
#ifndef FUNTRACKS_RESOURCE_MEMORY_H
#define FUNTRACKS_RESOURCE_MEMORY_H

#include "game/base_types.h"
#include "render/software/graphics_dispatch.h"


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

/** Enregistrement de recherche par défaut. */
extern FtResourceLookupRecord g_render_default_resource_lookup_record;

/**
 * @brief malloc, sauf pour une taille nulle.
 * @param size Taille en octets.
 * @return L'allocation, ou NULL pour une taille nulle.
 */
void *ft_render_allocate_memory_if_nonzero(uint32_t size);

/**
 * @brief Agrandit une table de pointeurs de 1 000 entrées.
 * @param table Table agrandie.
 */
void ft_render_grow_pointer_table_capacity(FtPointerTableState *table);

/** Prépare l'enregistrement de recherche par défaut. */
void ft_render_initialize_default_resource_lookup_record(void);

/**
 * @brief free, sauf pour NULL.
 * @param allocation Allocation, ou NULL.
 */
void ft_render_free_memory_if_nonzero(void *allocation);

/** Réserve les places des ressources intégrées. */
void ft_render_reserve_builtin_resource_record_slots(void);

/**
 * @brief Recopie une chaîne dans une nouvelle allocation.
 * @param source Chaîne, ou NULL.
 * @param copy_out Reçoit la copie (NULL pour NULL).
 */
void ft_render_duplicate_string_allocation(
    const char *source,
    char **copy_out);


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

/**
 * @brief Prépare une table de hachage de 16 entrées (128 octets).
 * @param state Table préparée.
 */
void ft_render_initialize_state_record_with128_byte_buffer(FtHashTableState *state);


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
/**
 * @brief Range les pixels d'un descripteur dans une page d'images, puis y copie ses lignes.
 * @param descriptor Descripteur, dont l'adresse des pixels change.
 */
void ft_render_allocate_renderer_descriptor_storage(FtRendererResourceDescriptor *descriptor);
/**
 * @brief Libère la place d'un descripteur dans sa page d'images ; un bloc de lignes vide est retiré, une page
 *        vide libérée. L'adresse des pixels désigne la page (bits hauts), le bloc de lignes (bits hauts et
 *        ligne) et la plage (adresse exacte).
 * @param descriptor Descripteur dont la place est libérée.
 */
void ft_render_release_renderer_registry_allocation(FtRendererResourceDescriptor *descriptor);
/* Original data owner remains global_data_links.c. */
/** Ressource par défaut. */
extern FtDefaultResourceRecord g_render_default_resource_record;
/** Table de hachage des noms de ressources (hachage du nom vers indice d'enregistrement). Origine : 0x00520370. */
extern FtHashTableState g_render_resource_name_hash_table;
/* Globals defined in resource_record.c. Their original object boundary is unproven. */
/* Declaration order preserves the descriptor cursor comparisons in MSVC 4.2. */
/** Descripteur d'image par défaut (« default »). */
extern FtRendererResourceDescriptor g_render_default_renderer_resource_name_pointer;
/** Prépare la ressource par défaut et les deux tables de
 *  recherche. */
void ft_render_initialize_resource_record_registry(void);
/** Prépare le descripteur par défaut et la prochaine
 *  place libre. */
void ft_render_initialize_default_renderer_resource_descriptor(void);
/**
 * @brief Recopie les pixels d'un descripteur ligne par ligne.
 * @param source Descripteur d'origine.
 * @param destination Descripteur qui reçoit les pixels.
 */
void ft_render_copy_renderer_resource_descriptor_data(const FtRendererResourceDescriptor *source, FtRendererResourceDescriptor *destination);
/**
 * @brief Recopie un descripteur par indice (le descripteur par défaut s'il manque).
 * @param destination Reçoit le descripteur.
 * @param index Indice dans la table.
 */
void ft_render_copy_renderer_resource_descriptor_by_index(
    FtRendererResourceDescriptor *destination,
    int32_t index);
/**
 * @brief Range ou retire un descripteur et ses allocations.
 * @param descriptor Descripteur à ranger, ou NULL pour retirer celui de l'indice.
 * @param index Indice demandé (0 : la première place libre).
 * @return L'indice choisi, ou 0.
 */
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

/** Nombre de listes du registre, une par nombre de lignes (0 à 256). */
#define FT_RENDER_REGISTRY_ROW_BUCKETS 257
/** Listes de blocs du registre, indexées par nombre de lignes. Origine : 0x0051FF58. */
extern FtRendererRegistryBucketNode *g_render_registry_row_buckets[FT_RENDER_REGISTRY_ROW_BUCKETS];
/**
 * @brief Allocation alignée ; l'allocation brute est rangée juste avant le résultat. Recomp (étape 8.3) :
 *        cette case a la taille d'un pointeur (4 octets à l'origine).
 * @param size Taille en octets.
 * @param alignment Alignement en octets.
 * @return L'allocation alignée.
 */
uint8_t *ft_render_allocate_aligned_memory(uint32_t size, uint32_t alignment);
/**
 * @brief Libère une allocation alignée (base rangée juste avant).
 * @param allocation Allocation rendue par ft_render_allocate_aligned_memory.
 */
void ft_render_free_aligned_memory(uint8_t *allocation);
/**
 * @brief Insère un bloc entre ses deux voisins.
 * @param previous Bloc précédent, ou NULL.
 * @param block Bloc inséré.
 * @param next Bloc suivant, ou NULL.
 */
void ft_render_link_renderer_registry_block_between(FtRendererRegistryBlock *previous,
    FtRendererRegistryBlock *block, FtRendererRegistryBlock *next);
/**
 * @brief Trouve la place d'une suite de lignes, crée son bloc et le relie à son seau.
 * @param row_count Nombre de lignes.
 * @param head Premier bloc de la liste.
 */
void ft_render_ensure_renderer_registry_row_bucket(int32_t row_count, FtRendererRegistryBlock *head);
/** Crée une page d'images (64 Kio alignés sur 64 Kio) en tête de la liste des pages. */
void ft_render_create_renderer_registry_block(void);
/**
 * @brief Cherche un trou de la largeur demandée dans la liste.
 * @param width Largeur demandée.
 * @param block Premier bloc de la liste.
 * @return Le bloc d'insertion, -1 pour le début, NULL si la liste est pleine.
 */
FtRendererRegistryBlock *ft_render_find_renderer_registry_range_insertion(int32_t width,
    FtRendererRegistryBlock *block);

/** Vide le modèle de bloc, la table et la tête de liste du
 *  registre. */
void ft_render_initialize_renderer_registry_state(void);

/** ---- Packed-angle sine table. */

extern int32_t g_render_packed_angle_sine_table[4096];

/** Remplit la table de 4 096 sinus des angles compactés. */
void ft_render_initialize_packed_angle_sine_table(void);

/** ---- Resource index chains. */


void ft_render_reset_resource_index_chain_cursor(void);

/** ---- Globals -------------------------------------------------------- */

extern FtPointerTableState g_render_empty_pointer_table;
/** Table de pointeurs remise à vide à l'initialisation ; aucune routine ne la lit. Origine : 0x005203A0. */
extern FtPointerTableState g_render_unused_pointer_table;




/** Prépare toutes les tables d'état du rendu. */
void __cdecl ft_render_initialize_renderer_state_tables(void);
/** Prépare la table de hachage de réserve. */
void ft_render_initialize_spare_hash_table(void);

#endif

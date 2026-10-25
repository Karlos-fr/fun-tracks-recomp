/* Declarations of renderer/resource_memory.c (one original file, see there). */
#ifndef FUNTRACKS_RESOURCE_MEMORY_H
#define FUNTRACKS_RESOURCE_MEMORY_H

#include "base_types.h"

/* ---- Allocation tables and resource payload variants. */

/* Partial x86 views: unknown fields remain unnamed; storage owners are separate. */
typedef struct FtPointerTableState {
    unsigned long unknown_00;
    unsigned long unknown_04;
    long capacity;
    FtAddress32 *entries;
} FtPointerTableState;

typedef struct FtResourceLookupSecondaryFields {
    unsigned long values[3];
} FtResourceLookupSecondaryFields;

/* The 44-byte lookup record: position and renderer resource index.
 * It uses four-byte packing in every view. */
#pragma pack(push, 4)
typedef struct FtResourceLookupRecord {
    FtVec3d position;
    FtResourceLookupSecondaryFields secondary;
    long resource_index;
    unsigned long field_28;
} FtResourceLookupRecord;
#pragma pack(pop)

typedef struct FtStoredResourceLookupRecord {
    unsigned char unknown_00[0x34];
    FtResourceLookupRecord lookup;
} FtStoredResourceLookupRecord;

typedef struct FtRendererPointerTableView {
    long cursor_00;
    unsigned long unknown_04;
    long capacity_08;
    FtAddress32 entries_0c;
} FtRendererPointerTableView;

typedef struct FtRendererResourceRecord {
    FtAddress32 name_00;
    unsigned long fields_04_to_30[12];
    long variant_34;
    FtAddress32 payload_38;
} FtRendererResourceRecord;

typedef struct FtResourceRecordPayloadOwners {
    FtAddress32 name_00;
    unsigned long fields_04_to_30[12];
    long variant_34;
    FtAddress32 payload_38;
} FtResourceRecordPayloadOwners;

typedef struct FtResourceRecordPayloadAllocationView {
    unsigned long unknown_00[3];
    FtAddress32 common_allocation_0c;
    FtAddress32 common_allocation_10;
    FtAddress32 variant_allocations_14_to_28[6];
    unsigned long unknown_2c[2];
    unsigned long variant;
    FtAddress32 payload;
} FtResourceRecordPayloadAllocationView;

typedef struct FtResourceRecordReleaseState {
    FtAddress32 common_allocation_00;
    unsigned long unknown_04[12];
    unsigned long variant;
    FtAddress32 payload;
} FtResourceRecordReleaseState;

typedef struct FtResourceRecordVariant1Payload {
    unsigned long fields_00_to_20[9];
} FtResourceRecordVariant1Payload;

typedef struct FtResourceRecordVariant1SizedEntry {
    unsigned long kind;
    unsigned long fields_04_to_0c[3];
} FtResourceRecordVariant1SizedEntry;

typedef struct FtThreeDwordEntry {
    unsigned long values[3];
} FtThreeDwordEntry;

typedef struct FtTwoDwordEntry {
    unsigned long values[2];
} FtTwoDwordEntry;

typedef struct FtResourceRecordVariant1SizedPayload {
    long entry_count_00;
    FtAddress32 entries_04_stride_0c;
    FtAddress32 transient_08;
    long group_count_0c;
    FtAddress32 compact_groups_10;
    FtAddress32 group_pairs_14;
    FtAddress32 transient_18;
    FtAddress32 group_values_1c;
    FtAddress32 allocation_chain_20;
} FtResourceRecordVariant1SizedPayload;

typedef struct FtResourceRecordVariant2Payload {
    float horizontal_angle_00;
    float vertical_angle_04;
    float field_08;
    float field_0c;
    unsigned long unknown_10;
    long width_14;
    long height_18;
    unsigned long unknown_1c_to_24[3];
    float vertical_projection_scale_28;
    float horizontal_projection_scale_2c;
    long half_width_fixed_30;
    long half_height_fixed_34;
    FtAddress32 allocation_chain_38;
} FtResourceRecordVariant2Payload;

typedef struct FtResourceRecordVariant3Payload {
    unsigned long field_00;
    unsigned long fields_04_to_0c[3];
    unsigned long field_10;
    unsigned long unknown_14;
    unsigned long unknown_18;
    float field_1c;
    unsigned long field_20;
} FtResourceRecordVariant3Payload;

#pragma pack(push, 1)
typedef struct FtResourceRecordVariant4Payload {
    unsigned long fields_00_to_20[9];
    unsigned char flag_24;
    unsigned long field_25;
    FtAddress32 allocation_chain_29;
} FtResourceRecordVariant4Payload;
#pragma pack(pop)

typedef struct FtNineDwordResourceRecord {
    unsigned long fields_00_to_1c[8];
    FtAddress32 allocation_chain;
} FtNineDwordResourceRecord;

typedef struct FtLinkedSizedAllocationPartial {
    long size_00;                   /* +0x00, signed copy length */
    unsigned char unknown_04[4];
    FtAddress32 next_08;             /* +0x08, next source node */
} FtLinkedSizedAllocationPartial;

typedef struct FtSizedAllocationCopySlotPartial {
    FtAddress32 allocation_00;       /* +0x00, allocated copy */
    unsigned char unknown_04[4];
} FtSizedAllocationCopySlotPartial;


extern FtResourceLookupRecord g_render_default_resource_lookup_record;
extern FtPointerTableState g_FtPointerTableFreeCursorByOffset51FC88;
extern FtPointerTableState g_render_resource_next_slot;
extern FtPointerTableState g_FtRendererStateByOffset51FE30;
/* This declaration order preserves the lookup CMP operands and exact neighbors
 * under MSVC 4.2 /O2. See historical/0045F8E0/summary.json. */
extern FtPointerTableState g_FtResourceLookupStateByOffset520360;
extern FtPointerTableState g_FtResourceRecordStateByOffset5203B8;

FtAddress32 ft_render_allocate_memory_if_nonzero(unsigned long size);

FtAddress32 ft_render_allocate_pointer_table_memory(unsigned long size);

void ft_render_grow_pointer_table_capacity(FtPointerTableState *table);

void ft_render_release_pointer_table_allocation(FtAddress32 allocation);

void ft_render_initialize_default_resource_lookup_record(void);

void ft_render_get_resource_lookup_record_by_index(
    FtResourceLookupRecord *destination,
    long index);

long ft_render_find_next_occupied_resource_lookup_slot(long current_index);

long ft_render_find_next_occupied_renderer_state_slot(long current_index);

long ft_render_find_next_occupied_resource_record_slot(long current_index);

long ft_render_find_next_occupied_renderer_resource_slot(long current_index);

long ft_render_find_next_occupied_pointer_table_slot(
    long current_index,
    const FtPointerTableState *table);

long ft_render_update_resource_lookup_record_slot(
    const FtResourceLookupRecord *record,
    long index);

void ft_render_free_memory_if_nonzero(FtAddress32 allocation);

void ft_render_store_resource_lookup_record(
    FtStoredResourceLookupRecord *destination,
    const FtResourceLookupRecord *source);

void ft_render_load_resource_lookup_record(
    FtResourceLookupRecord *destination,
    const FtStoredResourceLookupRecord *source);

void ft_render_clear_resource_lookup_slot_selected_by_flag(long select_free_slot);

void InitializeRendererStateByOffset51FE30(void);

void ft_render_initialize_resource_record_variant1(unsigned long *record);

void ft_render_initialize_resource_record_variant2(unsigned long *record);

void ft_render_initialize_resource_record_variant3(unsigned long *record);

void ft_render_initialize_resource_record_variant4(unsigned long *record);

void ft_render_initialize_resource_record_variant5(unsigned long *record);

void ft_render_initialize_sized_resource_record_variant1(
    unsigned long * volatile record,
    long count);

void ft_render_initialize_resource_record_by_variant(
    FtResourceRecordPayloadOwners *record,
    long variant);

void ft_render_release_resource_record_payload_allocations(
    FtResourceRecordPayloadAllocationView *record);

void ft_render_release_resource_record_allocations_by_variant(
    FtResourceRecordReleaseState *record);

long ft_render_store_renderer_resource_record(
    FtAddress32 source_address,
    long slot);

void ft_render_copy_resource_record_variant2_payload_deep(
    const FtResourceRecordVariant2Payload *source,
    FtAddress32 *copy_out);

void ft_render_copy_nine_dword_resource_record_deep(
    const FtNineDwordResourceRecord *source,
    FtNineDwordResourceRecord **copy_out);

void ft_render_copy_resource_record_variant4_payload_deep(
    const FtResourceRecordVariant4Payload *source,
    FtResourceRecordVariant4Payload **copy_out);

/*
 * Parameters: source is a zero-terminated string or NULL; copy_out receives
 * a newly allocated copy, including its terminator, or NULL for null input.
 * Returns: nothing. Allocation failure is not checked in the original.
 */
void ft_render_duplicate_string_allocation(
    const char *source,
    char **copy_out);

void ft_render_copy_sized_resource_record_variant1_payload_deep(
    const FtResourceRecordVariant1SizedPayload *source,
    FtResourceRecordVariant1SizedPayload **copy_out);

/*
 * Copy size_00 bytes from each node, including its leading header bytes.
 * Parameters:
 *   source: address of the first source node, or zero for an empty chain.
 *   copy_out: writable eight-byte slots, including a final null-address slot.
 * Returns: nothing. The second word of every output slot is left untouched.
 */
void ft_render_copy_linked_sized_allocations(FtAddress32 source, FtAddress32 *copy_out);

void ft_render_free_memory_if_nonzero_forwarder(FtAddress32 allocation);


/* ---- Hash tables and keyed record storage. */

typedef struct FtHashTableEntry {
    unsigned long hash;       /* +0x00 */
    unsigned long value;      /* +0x04 */
} FtHashTableEntry;

/* Sixteen-byte state; entries stores the original x86 array address. */
typedef struct FtHashTableState {
    long capacity;            /* +0x00: number of entry slots */
    long count;               /* +0x04: occupied entry count */
    unsigned long mask;       /* +0x08: wraps the probe slot */
    unsigned long entries;    /* +0x0C: entry-array address */
} FtHashTableState;


unsigned long ft_render_find_hash_table_value(
    unsigned long hash,
    const void *table_data,
    long *slot_out);
void ft_render_remove_hash_table_value_and_compact_cluster(
    unsigned long hash,
    unsigned long value,
    FtHashTableState *table);
void ft_render_insert_hash_table_entry(
    unsigned long hash,
    unsigned long value,
    FtHashTableState *table);
void ft_render_grow_hash_table_and_reinsert_entries(FtHashTableState *table);
void ft_render_shrink_hash_table_and_reinsert_entries(FtHashTableState *table);
void ft_render_initialize_state_record_with128_byte_buffer(FtHashTableState *state);
unsigned long ft_render_compute_string_hash(const char *text);
unsigned long ft_render_find_record_payload_by_key(unsigned long records, unsigned long key);
unsigned long ft_render_find_or_allocate_record_storage(
    unsigned long key, unsigned long *records, unsigned long payload_size, unsigned long unused);


/* ---- Resource records, renderer descriptors and their registry. */

#pragma pack(push, 1)
typedef struct FtDefaultResourceRecord {
    const char *name;
    long field_04;
    long field_08;
    float field_0c;
    float field_10;
    float field_14;
    float field_18;
    long field_1c;
    char field_20;
    long *serialized_block;
    const char *owned_name_copy;
    void *owned_blob_copy;
    char remaining_fields[32];
} FtDefaultResourceRecord;
typedef struct FtCopiedRendererResourceDescriptor {
    const char *name;
    long row_bytes;
    long row_count;
    unsigned long unknown_0c;
    unsigned char *data;
    long row_stride;
    const char *owned_name_copy;
    unsigned char *owned_data_copy;
    char unknown_20[32];
} FtCopiedRendererResourceDescriptor;
#pragma pack(pop)
#pragma pack(push, 1)
typedef struct FtStoredResourceRecord {
    const char *name;
    unsigned char unknown_04[29];
    unsigned char *serialized_block;
    unsigned char unknown_25[40];
} FtStoredResourceRecord;
typedef struct FtNamedResourceRecord {
    const char *name_00;
    unsigned char unknown_04[29];
    unsigned char *serialized_block_21;
    unsigned char unknown_25[40];
} FtNamedResourceRecord;
#pragma pack(pop)
typedef struct FtResourceRecordNameView { unsigned long name; } FtResourceRecordNameView;
typedef struct FtRendererResourceDescriptor { unsigned long fields[16]; } FtRendererResourceDescriptor;
typedef struct FtRendererResourceTableState {
    long next_slot_00;
    long unknown_04;
    long capacity_08;
    unsigned long entries_0c;
} FtRendererResourceTableState;
/* Allocation and descriptor helpers retain their proven x86 address ABI. */
extern unsigned long ft_render_allocate_memory_if_nonzero(unsigned long size);
extern void ft_render_free_memory_if_nonzero(unsigned long allocation);
extern void ft_render_duplicate_string_allocation(const char *source, char **copy_out);
extern void ft_render_allocate_renderer_descriptor_storage(FtRendererResourceDescriptor *descriptor);
extern void ft_render_release_renderer_registry_allocation(FtRendererResourceDescriptor *descriptor);
/* Original data owner remains global_data_links.c. */
// GLOBAL: FUNWIN 0x004BACF0
// GLOBAL: FUNWIN 0x0051AAE0
extern FtDefaultResourceRecord g_render_default_resource_record;
// GLOBAL: FUNWIN 0x00520370
extern FtHashTableState g_FtResourceNameHashTableByOffset520370;
// GLOBAL: FUNWIN 0x00520380
extern FtPointerTableState g_render_resource_next_slot;
/* Globals defined in resource_record.c. Their original object boundary is unproven. */
/* Declaration order preserves the descriptor cursor comparisons in MSVC 4.2. */
// GLOBAL: FUNWIN 0x0051FB88
extern FtCopiedRendererResourceDescriptor g_render_default_renderer_resource_name_pointer;
void ft_render_initialize_resource_record_registry(void);
void ft_render_copy_resource_record_by_base_name(
    FtDefaultResourceRecord *destination,
    const char *name);
unsigned long ft_render_find_resource_record_by_name(const char *name);
void ft_render_initialize_default_resource_record(FtDefaultResourceRecord *record);
void ft_render_copy_resource_record_deep_by_index(
    FtDefaultResourceRecord *destination,
    long index);
long ft_render_duplicate_serialized_resource_block(const unsigned char *source, unsigned char **out_copy);
long ft_render_store_or_remove_resource_record_by_index(
    const FtStoredResourceRecord *source,
    long index);
long ft_render_store_resource_record_by_name_or_index(
    const FtNamedResourceRecord *source,
    long index);
void ft_render_release_copied_resource_record_allocations(FtDefaultResourceRecord *record);
void ft_render_initialize_default_renderer_resource_descriptor(void);
void ft_render_copy_renderer_resource_descriptor_deep_by_index(
    FtCopiedRendererResourceDescriptor *destination,
    long index);
void ft_render_copy_renderer_resource_descriptor_data(const FtCopiedRendererResourceDescriptor *source, FtCopiedRendererResourceDescriptor *destination);
void ft_render_copy_renderer_resource_descriptor_by_index(
    FtRendererResourceDescriptor *destination,
    long index);
long ft_render_manage_renderer_resource_descriptor(
    const FtRendererResourceDescriptor *descriptor,
    long index);
void ft_render_release_copied_renderer_resource_descriptor_allocations(FtCopiedRendererResourceDescriptor *descriptor);

/* Registry node layout follows the six-word template at 0x0051FC00. */
typedef struct FtRendererRegistryBlock {
    long range_start;
    long range_end;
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
    long unknown_00;
    long unknown_04;
    unsigned long key_08; /* Full 32-bit allocation address. */
    struct FtRendererRegistryNode *child_0c;
    struct FtRendererRegistryNode *previous_10;
    struct FtRendererRegistryNode *next_14;
} FtRendererRegistryNode;

typedef struct FtRendererRegistryBucketLink {
    struct FtRendererRegistryBucketLink *next_00;
    FtRendererRegistryNode *node_04;
} FtRendererRegistryBucketLink;


/* Definitions remain in renderer_registry.c and global_data_links.c. */
// GLOBAL: FUNWIN 0x0051FC00
extern FtRendererRegistryBlock g_FtRendererRegistryStateByOffset51FC00;
// GLOBAL: FUNWIN 0x0051FE40
extern unsigned long g_FtRendererRegistryHeadByOffset51FE40;
// GLOBAL: FUNWIN 0x0051FF58
extern unsigned char g_FtRendererRegistryLookupByOffset51FF58[1028];
extern unsigned long ft_render_allocate_aligned_memory(unsigned long size, unsigned long alignment);
void ft_render_free_aligned_memory(unsigned long allocation);
void ft_render_link_renderer_registry_block_between(FtRendererRegistryBlock *previous,
    FtRendererRegistryBlock *block, FtRendererRegistryBlock *next);
void ft_render_ensure_renderer_registry_row_bucket(long row_count, FtRendererRegistryBlock *head);
void ft_render_create_renderer_registry_block(void);
FtRendererRegistryBlock *ft_render_find_renderer_registry_range_insertion(long width,
    FtRendererRegistryBlock *block);

// GLOBAL: FUNWIN 0x0051FC04
// GLOBAL: FUNWIN 0x0051FC08
// GLOBAL: FUNWIN 0x0051FC0C
// GLOBAL: FUNWIN 0x0051FC10
// GLOBAL: FUNWIN 0x0051FC14
void ft_render_initialize_renderer_registry_state(void);
long ft_render_return_zero_renderer_registry_arguments(unsigned long unused_first, unsigned long unused_second);
void ft_render_no_op_renderer_registry_arguments(unsigned long unused_first, unsigned long unused_second);


/* ---- Packed-angle sine table. */


extern long g_render_packed_angle_sine_write_bias;
extern long g_render_packed_angle_sine_table[4096];

void ft_render_initialize_packed_angle_sine_table(void);
long LookupTable51BB60ByPackedIndex(unsigned long packed_index);
long LookupTable51BB60ByOffsetPackedIndex(unsigned long packed_index);


/* ---- Resource index chains. */

/* Prefix read by the chain routines; the full record is owned by resource_record. */
typedef struct FtResourceRecordReferenceHeader {
    const char *name;
    long reference_count;
    long delete_when_unreferenced;
} FtResourceRecordReferenceHeader;


/* Keep the cursor in its existing contiguous data owner. */
extern FtPointerTableState g_FtRendererStateByOffset51FE98;

void InitializeRendererStateByOffset51FE98(void);
void ft_render_build_resource_index_chain_name(char *destination, long chain_index);
long ft_render_store_or_remove_resource_index_chain_by_name(char *name, long index);
void ft_render_release_leading_unchained_resource_references(long unused);


/* ---- Resource file selection and parsers. */

typedef struct FtFiveAllocationRecord {
    FtAddress32 allocations[5];
} FtFiveAllocationRecord;

typedef struct FtResourceIndexArraySet {
    FtAddress32 arrays[5];
} FtResourceIndexArraySet;

typedef struct FtResourceIndexCountSet {
    int32_t counts[5];
} FtResourceIndexCountSet;

typedef struct FtDoubleVector3 {
    double x;
    double y;
    double z;
} FtDoubleVector3;

typedef struct FtIntVector3 {
    int32_t x;
    int32_t y;
    int32_t z;
} FtIntVector3;

typedef struct FtFloatTriple { float x; float y; float z; } FtFloatTriple;

typedef struct FtSizedPayloadEntry {
    uint32_t kind;
    int32_t a;
    int32_t b;
    int32_t c;
} FtSizedPayloadEntry;

typedef struct FtSizedPayload {
    int32_t count_00;
    FtFloatTriple *float_triples_04;
    FtAddress32 array_08;
    int32_t count_0c;
    FtSizedPayloadEntry *entries_10;
    FtAddress32 array_14;
    FtAddress32 array_18;
    FtAddress32 array_1c;
    uint32_t field_20;
} FtSizedPayload;

typedef struct FtUvPair { int32_t u; int32_t v; } FtUvPair;

FtFiveAllocationRecord *ft_render_load_renderer_resource_file_by_extension(FtFiveAllocationRecord *, const char *, unsigned long, unsigned long, unsigned long);
FtFiveAllocationRecord *ft_render_parse_renderer_resource_by_format(FtFiveAllocationRecord *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
void ft_render_transform_resource_lookup_index_lists(FtResourceIndexArraySet *array_set, FtResourceIndexCountSet *count_set, const FtDoubleVector3 *double_offset, const FtIntVector3 *integer_offset);
FtFiveAllocationRecord ft_render_parse_renderer_resource_text_block(char *, unsigned long, unsigned long);
char *ft_render_find_next_text_line(char *);
FtFiveAllocationRecord ft_render_deserialize_indexed_mesh_resources(void *, unsigned long, unsigned long, unsigned long);

extern unsigned long ft_render_load_file_with_path_prefix(const char *, const char *, FtAddress32 *);
extern void ft_render_free_memory_if_nonzero(FtAddress32);
extern FtFiveAllocationRecord ft_l3d_parse_l3d_resource_file(unsigned long, unsigned long, unsigned long, unsigned long);
extern void ft_render_get_resource_lookup_record_by_index(FtResourceLookupRecord *, long);
extern long ft_render_update_resource_lookup_record_slot(const FtResourceLookupRecord *, long);
extern void ft_render_append_dword_to_growable_array(FtAddress32 *, long *, unsigned long);
extern long ft_render_store_renderer_resource_record(FtAddress32, long);
extern FtAddress32 ft_render_allocate_memory_if_nonzero(unsigned long);

/* ---- 3DS stream parsing and texture file loading. */

typedef unsigned char Ft3dsName[256];
typedef unsigned long Ft3dsWords5[5];
typedef struct Ft3dsResourceScratch { unsigned long words[15]; } Ft3dsResourceScratch;
typedef struct Ft3dsFace { long count; long vertices[3]; } Ft3dsFace;
typedef struct Ft3dsMesh {
    long vertex_count; float *vertices; unsigned long field_08;
    long face_count; Ft3dsFace *faces; unsigned long *texcoords;
    unsigned long field_18; long *materials;
} Ft3dsMesh;
typedef struct Ft3dsPrimaryNode {
    char *name; long handle; float matrix[9]; struct Ft3dsPrimaryNode *next;
} Ft3dsPrimaryNode;
typedef struct Ft3dsSecondaryNode {
    char *name; long handle; unsigned long field_08; float factor;
    struct Ft3dsSecondaryNode *next;
} Ft3dsSecondaryNode;
/* Allocation-only views retained for the proven session cleanup codegen. */
typedef struct Ft3dsPrimaryAllocationNode {
    FtAddress32 allocation;
    uint8_t unknown_04[0x28];
    FtAddress32 next;
} Ft3dsPrimaryAllocationNode;
typedef struct Ft3dsSecondaryAllocationNode {
    FtAddress32 allocation;
    uint8_t unknown_04[0x0c];
    FtAddress32 next;
} Ft3dsSecondaryAllocationNode;


#pragma pack(push, 1)
typedef struct FtCopiedResourceRecord {
    FtAddress32 name;
    int32_t reference_count;
    uint8_t unknown_08[0x19];
    FtAddress32 serialized_block;
    FtAddress32 owned_name_copy;
    FtAddress32 owned_blob_copy;
    uint8_t unknown_2d[0x20];
} FtCopiedResourceRecord;

/* Address-based descriptor view used by the existing texture loaders. */
typedef struct FtTextureRendererDescriptorView {
    FtAddress32 name;
    int32_t row_bytes;
    int32_t row_count;
    uint32_t unknown_0c;
    FtAddress32 data;
    int32_t row_stride;
    FtAddress32 owned_name_copy;
    FtAddress32 owned_data_copy;
    uint8_t unknown_20[0x20];
} FtTextureRendererDescriptorView;

typedef struct FtTextureResourceReferenceBlock {
    uint32_t payload_size;
    uint32_t kind;
    int32_t renderer_resource_index;
    uint32_t unknown_0c;
} FtTextureResourceReferenceBlock;

typedef union FtTextureHeaderSpan {
    uint32_t value;
    uint8_t bytes[4];
} FtTextureHeaderSpan;
#pragma pack(pop)


/* Alias of command-buffer +16 during 3DS decoding; no separate storage. */
extern Ft3dsMesh *g_gfx_ds_current_mesh;

FtFiveAllocationRecord ft_render_parse_ds_chunk_stream(
    FtAddress32 chunk_cursor, FtAddress32 chunk_end,
    uint32_t unused_08, uint32_t unused_0c);
void ft_render_parse_ds_chunks(void);
unsigned char ft_render_read_next_ds_byte(void);
unsigned short ft_render_read_next_ds_word(void);
unsigned long ft_render_read_next_ds_dword(void);
float ft_render_read_next_ds_float(void);
int32_t ft_render_load_and_register_texture_resource(
    const char *file_name, const char *path_prefix,
    FtAddress32 *array_allocations, int32_t *array_counts);
int32_t ft_render_load_and_register_indexed_texture_resource(
    const char *file_name, const char *path_prefix,
    FtAddress32 *array_allocations, int32_t *array_counts);
uint32_t ft_render_load_file_with_path_prefix(
    const char *file_name, const char *path_prefix, FtAddress32 *allocation_out);

/* Storage stays in the existing owners; no ownership is inferred from calls. */
extern uint32_t g_fmt_ds_parse_result_values[219];
extern FtAddress32 g_fmt_ds_primary_list_insert_cursor;
extern FtAddress32 g_fmt_ds_secondary_list_insert_cursor;
extern uint32_t g_fmt_ds_parser_scratch_values[22];
extern FtAddress32 g_render_ds_chunk_cursor;
extern FtAddress32 g_fmt_ds_chunk_end;
extern Ft3dsResourceScratch g_fmt_ds_parser_resource_scratch;
extern FtAddress32 g_fmt_ds_primary_list_head;
extern FtAddress32 g_fmt_ds_secondary_list_head;


/* ---- Five-slot allocation records and growable dword arrays. */


void ft_render_initialize_five_allocation_records(
    FtFiveAllocationRecord *first, FtFiveAllocationRecord *second);
void ft_render_release_five_allocation_record(FtFiveAllocationRecord *record);
void ft_render_append_dword_to_growable_array(
    FtAddress32 *allocation, long *count, unsigned long value);

/* ---- Empty two-argument routine (role unknown). */

void ft_render_no_op_record_storage_arguments(unsigned long unused_first, unsigned long unused_second);

/* ---- RGB textures, palettes and mesh geometry preparation. */

/* Sommet XYZ et coordonnees UV ; pas observe de 20 octets. */
typedef struct FtMeshVertex { float x,y,z,u,v; } FtMeshVertex;

/* Face contenant un compte et trois indices de sommets. */
typedef struct FtMeshFace { long count; long vertices[3]; } FtMeshFace;

/* Vue partielle des tableaux de sommets, faces, UV et materiaux. */
typedef struct FtPreparedMesh {
    long vertex_count; float *vertices; unsigned long field_08;
    long face_count; FtMeshFace *faces; float *uv;
    unsigned long field_18; long *materials;
} FtPreparedMesh;

/* Vue du descripteur image : dimensions, pixels et pas de ligne. */
typedef struct FtRgbDescriptor {
    unsigned long name; long width,height; unsigned long field_0c;
    unsigned char *data; long stride; unsigned long owned_name,owned_data;
    unsigned char unknown_20[32];
} FtRgbDescriptor;

#pragma pack(push,1)
/* Vue compacte du materiau copie ; contenu serialise au decalage 33. */
typedef struct FtCopiedMaterial {
    unsigned long name; unsigned char unknown_04[29];
    unsigned long *serialized; unsigned long owned_name,owned_blob;
    unsigned char unknown_2d[32];
} FtCopiedMaterial;
#pragma pack(pop)

/* Quatre mots de reference de texture ; sens du dernier non prouve. */
typedef struct FtTextureReference { unsigned long size,kind,index,field_0c; } FtTextureReference;

/* Emplacement local partage entre une valeur flottante et un entier. */
typedef union FtScalarTemp { float real; long integer; } FtScalarTemp;

/* Emplacement local partage entre un double, un float et un entier. */
typedef union FtWideTemp { double denominator; float real; long integer; } FtWideTemp;

#pragma pack(push,4)
/* Disposition observee des temporaires de preparation de ressources. */
typedef struct FtMeshResourceLocals {
    FtScalarTemp fraction_a; /* ESP+0x010 after saves */
    FtScalarTemp distance_a; /* ESP+0x014 after saves */
    FtWideTemp wide_temp; /* ESP+0x018 after saves */
    FtScalarTemp distance_b; /* ESP+0x020 after saves */
    long uv_offset; /* ESP+0x024 after saves */
    long lookup_index; /* ESP+0x028 after saves */
    float scale; /* ESP+0x02C after saves */
    float * control; /* ESP+0x030 after saves */
    long light_count; /* ESP+0x034 after saves */
    long material_offset; /* ESP+0x038 after saves */
    long face_index; /* ESP+0x03C after saves */
    long default_descriptor; /* ESP+0x040 after saves */
    long * face_count; /* ESP+0x044 after saves */
    float lengths[3]; /* ESP+0x048 after saves */
    FtMeshVertex mapping[4]; /* ESP+0x054 after saves */
    long pixel45; /* ESP+0x0A4 after saves */
    FtRgbDescriptor descriptor; /* ESP+0x0A8 after saves */
    FtVec3d point0; /* ESP+0x0E8 after saves */
    FtTextureReference texture_reference; /* ESP+0x100 after saves */
    FtVec3d point1; /* ESP+0x110 after saves */
    FtVec3d edge_a; /* ESP+0x128 after saves */
    FtVec3d edge_b; /* ESP+0x140 after saves */
    FtVec3d point2; /* ESP+0x158 after saves */
    FtRendererResourceRecord resource; /* ESP+0x170 after saves */
    FtResourceLookupRecord lookup; /* ESP+0x1AC after saves */
    FtVec3d point3; /* ESP+0x1D8 after saves */
    FtVec3d centroid; /* ESP+0x1F0 after saves */
    FtVec3d corners[4]; /* ESP+0x208 after saves */
    FtVec3d normal; /* ESP+0x268 after saves */
    unsigned char unknown_280[60]; /* ESP+0x280 after saves */
    float corner_c[3]; /* ESP+0x2BC after saves */
    unsigned char unknown_2c8[8]; /* ESP+0x2C8 after saves */
    FtVec3d directions[3]; /* ESP+0x2D0 after saves */
    FtCopiedMaterial material; /* ESP+0x318 after saves */
    unsigned char unknown_365[3]; /* ESP+0x365 after saves */
    FtRgbDescriptor default_pixel_descriptor; /* ESP+0x368 after saves */
    FtResourceLookupRecord light_lookup; /* ESP+0x3A8 after saves */
    FtRendererResourceRecord light_resource; /* ESP+0x3D4 after saves */
} FtMeshResourceLocals;
#pragma pack(pop)

/* Vue partielle des dimensions et pixels de l image multiplicatrice. */
typedef struct FtRgb24ImageDescriptor {
    long field_00;
    long width_04;
    long height_08;
    long field_0c;
    unsigned char *pixels_10;
    long row_stride_14;
} FtRgb24ImageDescriptor;

/* Vue partielle des coordonnees UV de correspondance. */
typedef struct FtRgb24MappingCorners {
    float field_00;
    float field_04;
    float field_08;
    float u0_0c;
    float v0_10;
    float field_14;
    float field_18;
    float field_1c;
    float u1_20;
    float v1_24;
    float field_28;
    float field_2c;
    float field_30;
    float field_34;
    float field_38;
    float field_3c;
    float field_40;
    float field_44;
    float u2_48;
    float v2_4c;
} FtRgb24MappingCorners;

/* Vue partielle des bases RGB et de l echelle couleur. */
typedef struct FtRgbGeometryScalePartial {
    long field_00;
    long red_base_04;
    long green_base_08;
    long blue_base_0c;
    long field_10;
    long field_14;
    long field_18;
    float color_scale_1c;
} FtRgbGeometryScalePartial;

/* Vue partielle du controle flottant au decalage 0x14. */
typedef struct FtRgbGeometryControlPartial {
    unsigned char pad_00[0x14];
    float field_14;
} FtRgbGeometryControlPartial;

/* Copie locale des six mots d un vecteur de trois doubles. */
typedef struct FtVec3dStackCopy {
    long dword_00;
    long dword_04;
    long dword_08;
    long dword_0c;
    long dword_10;
    long dword_14;
} FtVec3dStackCopy;

#pragma pack(push,4)
/* Disposition observee des temporaires de generation RGB24. */
typedef struct FtGenerateRgb24TextureLocals {
    float divisor_10;
    float temp_14;
    long green_value_18;
    long output_offset_1c;
    float red_scale_20;
    float green_scale_24;
    float blue_scale_28;
    long inner_remaining_2c;
    long outer_remaining_30;
    FtVec3dStackCopy work_delta_34;
    FtVec3dStackCopy work_point_4c;
    FtVec3dStackCopy outer_delta_a_64;
    FtVec3dStackCopy outer_point_a_7c;
    FtVec3dStackCopy outer_delta_c_94;
    FtVec3dStackCopy outer_point_c_ac;
} FtGenerateRgb24TextureLocals;
#pragma pack(pop)

/* Aligned storage for the 180-byte local workspace, including divisor. */
typedef union FtRgb24TextureFrame {
    unsigned char bytes[180];
    long words[45];
} FtRgb24TextureFrame;


/* Globals keep their existing data owners; only declarations live here. */
// GLOBAL: FUNWIN 0x004BACE4
extern unsigned long g_render_signed_square_lookup_center_pointer;
// GLOBAL: FUNWIN 0x0051B360
extern long g_render_signed_square_lookup_table[810];
// GLOBAL: FUNWIN 0x004BACEC
extern long g_render_resource_conversion_pending;
// GLOBAL: FUNWIN 0x0051AB34
extern unsigned long g_render_rgb_palette_for_quantized_index_table;
// GLOBAL: FUNWIN 0x0051FE48
extern unsigned long g_render_quantized_rgb_palette_index_table;
// GLOBAL: FUNWIN 0x0051FB70
extern unsigned char g_FtOpaqueZeroFillRegion_0051FB70[];
// GLOBAL: FUNWIN 0x0051FEB0
extern unsigned char g_FtObservedAbsoluteData_0051FEB0[];
// GLOBAL: FUNWIN 0x0051FEF0
extern unsigned char g_FtObservedAbsoluteData_0051FEF0[];
extern long ft_render_store_renderer_resource_record(unsigned long,long);
extern long ft_render_find_next_occupied_resource_lookup_slot(long);
extern void ft_render_get_resource_lookup_record_by_index(FtResourceLookupRecord *,long);
extern long ft_render_update_resource_lookup_record_slot(const FtResourceLookupRecord *,long);

/* Public routines, in original address order. */
// FUNCTION: FUNWIN 0x00463C30
/*
 * Construit la table des indices de palette pour les RGB quantifies par pas de 8.
 *
 * Parameters:
 *   palette: palette de 256 triplets RGB.
 *   output: table de sortie de 32768 indices.
 * Returns: nothing.
 */
void ft_render_build_quantized_rgb_palette_index_table(
    const unsigned char *palette,
    unsigned char *output);

// FUNCTION: FUNWIN 0x00463CA0
/*
 * Initialise la table symetrique des carres autour de son centre global.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_render_initialize_signed_square_lookup_table(void);

// FUNCTION: FUNWIN 0x00463CF0
/*
 * Cherche la couleur de palette dont la distance RGB au carre est minimale.
 *
 * Parameters:
 *   rgb: trois composantes RGB entieres.
 *   palette: palette de 256 triplets RGB.
 *   unused_output_cursor: parametre non utilise.
 * Returns: indice de palette entre 0 et 255.
 */
long ft_render_find_nearest_palette_index(
    const long *rgb,
    const unsigned char *palette,
    unsigned char *unused_output_cursor);

// FUNCTION: FUNWIN 0x00463D90
/*
 * Convertit des lignes RGB24 en pixels RGB565.
 *
 * Parameters:
 *   source: pixels RGB24 en entree.
 *   width: nombre de pixels par ligne.
 *   height: nombre de lignes.
 *   source_stride: pas entre lignes source, en octets.
 *   destination: pixels RGB565 en sortie.
 *   destination_stride: pas entre lignes destination, en octets.
 *   unused_table: parametre non utilise.
 * Returns: nothing.
 */
void ft_render_convert_rgb24_rows_to_rgb565(
    const unsigned char *source,
    long width,
    long height,
    long source_stride,
    unsigned short *destination,
    long destination_stride,
    const void *unused_table);

// FUNCTION: FUNWIN 0x00463E00
/*
 * Prepare les ressources, la geometrie et les textures du record selectionne.
 *
 * Parameters:
 *   input: record de recherche fournissant position et indice de ressource.
 * Returns: nothing.
 */
void ft_render_prepare_renderer_resources_for_lookup(FtResourceLookupRecord *input);

// FUNCTION: FUNWIN 0x00464CB0
/*
 * Convertit des lignes RGB24 en indices de palette quantifiee.
 *
 * Parameters:
 *   source: pixels RGB24 en entree.
 *   width: nombre de pixels par ligne.
 *   height: nombre de lignes.
 *   source_stride: pas entre lignes source, en octets.
 *   destination: indices de palette en sortie.
 *   destination_stride: pas entre lignes destination, en octets.
 *   quantized_palette_indices: table de 32768 indices RGB quantifies.
 * Returns: nothing.
 */
void ft_render_convert_rgb24_rows_to_palette_indices(
    const unsigned char *source,
    long width,
    long height,
    long source_stride,
    unsigned char *destination,
    long destination_stride,
    const unsigned char *quantized_palette_indices);

// FUNCTION: FUNWIN 0x00464D30
/*
 * Multiplie les composantes RGB par une image echantillonnee avec bouclage.
 *
 * Parameters:
 *   unused_01: parametre non utilise.
 *   unused_02: parametre non utilise.
 *   unused_03: parametre non utilise.
 *   unused_04: parametre non utilise.
 *   unused_05: parametre non utilise.
 *   unused_06: parametre non utilise.
 *   source_pixels: pixels RGB24 source.
 *   source_x: debut horizontal source.
 *   source_y: debut vertical source.
 *   source_x_end: borne horizontale source.
 *   source_y_end: borne verticale source.
 *   source_stride: pas de ligne source, en octets.
 *   destination_pixels: pixels RGB24 de sortie.
 *   width: largeur de sortie, en pixels.
 *   height: hauteur de sortie, en pixels.
 *   destination_stride: pas de ligne destination, en octets.
 *   mapping: coordonnees de correspondance UV.
 *   mapped_image: image utilisee comme multiplicateur.
 * Returns: nothing.
 */
void ft_render_multiply_wrapped_rgb24_rectangle(
    long unused_01,
    long unused_02,
    long unused_03,
    long unused_04,
    long unused_05,
    long unused_06,
    const unsigned char *source_pixels,
    long source_x,
    long source_y,
    long source_x_end,
    long source_y_end,
    long source_stride,
    unsigned char *destination_pixels,
    long width,
    long height,
    long destination_stride,
    const FtRgb24MappingCorners *mapping,
    const FtRgb24ImageDescriptor *mapped_image);

// FUNCTION: FUNWIN 0x00465120
/*
 * Remplit un rectangle RGB24 avec la valeur 12 pour chaque composante.
 *
 * Parameters:
 *   destination: tampon RGB24 de sortie.
 *   width: largeur du rectangle, en pixels.
 *   height: hauteur du rectangle, en pixels.
 *   row_stride: pas de ligne, en octets.
 * Returns: nothing.
 */
void ft_render_fill_rgb24_rectangle_with12(
    unsigned char *destination,
    long width,
    long height,
    long row_stride);

// FUNCTION: FUNWIN 0x00465160
/*
 * Convertit des lignes d indices de palette en triplets RGB24.
 *
 * Parameters:
 *   source: indices de palette source.
 *   width: nombre de pixels par ligne.
 *   height: nombre de lignes.
 *   source_stride: pas entre lignes source, en octets.
 *   destination: pixels RGB24 en sortie.
 *   destination_stride: pas entre lignes destination, en octets.
 *   palette: palette de 256 triplets RGB.
 * Returns: nothing.
 */
void ft_render_convert_palette_index_rows_to_rgb24(
    const unsigned char *source,
    long width,
    long height,
    long source_stride,
    unsigned char *destination,
    long destination_stride,
    const unsigned char *palette);

// FUNCTION: FUNWIN 0x004651E0
/*
 * Calcule la geometrie et les coordonnees de texture de la face selectionnee.
 *
 * Parameters:
 *   lookup: record fournissant la translation.
 *   mesh: tableaux de sommets, faces et UV.
 *   face_index: indice de la face dans le maillage.
 * Returns: nothing.
 */
void ft_render_compute_triangle_geometry_basis(const FtResourceLookupRecord *lookup,
    const FtPreparedMesh *mesh, long face_index);

// FUNCTION: FUNWIN 0x00465720
/*
 * Genere ou modifie une texture RGB24 a partir de vecteurs 3D.
 *
 * Parameters:
 *   inner_count: nombre d elements dans la boucle interne.
 *   outer_count: nombre de passes externes.
 *   output_rgb: tampon RGB modifie par triplets d octets.
 *   vector_a: premier vecteur source.
 *   vector_d: second vecteur source de bord.
 *   vector_b: second vecteur source.
 *   vector_c: role non prouve par cette routine.
 *   dot_reference: reference pour le produit scalaire normalise.
 *   dot_subtrahend: vecteur soustrait dans le produit scalaire.
 *   color_scale: champs entiers RGB et echelle couleur.
 *   control_scale: echelle flottante supplementaire.
 * Returns: nothing.
 */
void ft_render_generate_rgb24_texture_from_geometry(
    long inner_count,
    long outer_count,
    unsigned char *output_rgb,
    const FtVec3d *vector_a,
    const FtVec3d *vector_d,
    const FtVec3d *vector_b,
    const FtVec3d *vector_c,
    const FtVec3d *dot_reference,
    const FtVec3d *dot_subtrahend,
    const FtRgbGeometryScalePartial *color_scale,
    const FtRgbGeometryControlPartial *control_scale);

// FUNCTION: FUNWIN 0x00465A40
/*
 * Calcule le produit scalaire avec la difference normalisee de deux vecteurs.
 *
 * Parameters:
 *   reference: vecteur du produit scalaire.
 *   minuend: vecteur dont on soustrait subtrahend.
 *   subtrahend: vecteur soustrait.
 * Returns: produit scalaire.
 */
double ft_render_dot_vec3d_with_normalized_difference(
    const FtVec3d *reference,
    const FtVec3d *minuend,
    const FtVec3d *subtrahend);

// FUNCTION: FUNWIN 0x00465A90
/*
 * Calcule le produit scalaire de deux vecteurs 3D.
 *
 * Parameters:
 *   left: premier vecteur.
 *   right: second vecteur.
 * Returns: produit scalaire.
 */
double ft_render_dot_vec3d(
    const FtVec3d *left,
    const FtVec3d *right);

// FUNCTION: FUNWIN 0x00465AB0
/*
 * Calcule le produit vectoriel des directions normalisees depuis une origine.
 *
 * Parameters:
 *   first: extremite de la premiere direction.
 *   origin: origine commune.
 *   second: extremite de la seconde direction.
 *   result: vecteur de sortie.
 * Returns: nothing.
 */
void ft_render_compute_normalized_difference_cross_product(
    const FtVec3d *first,
    const FtVec3d *origin,
    const FtVec3d *second,
    FtVec3d *result);

// FUNCTION: FUNWIN 0x00465B30
/*
 * Calcule le produit vectoriel de deux vecteurs 3D.
 *
 * Parameters:
 *   left: premier vecteur.
 *   right: second vecteur.
 *   result: vecteur de sortie.
 * Returns: nothing.
 */
void ft_render_cross_vec3d(
    const FtVec3d *left,
    const FtVec3d *right,
    FtVec3d *result);

// FUNCTION: FUNWIN 0x00465B70
/*
 * Calcule la distance euclidienne entre deux vecteurs 3D.
 *
 * Parameters:
 *   left: premier vecteur.
 *   right: second vecteur.
 * Returns: distance euclidienne.
 */
double ft_render_distance_vec3d(
    const FtVec3d *left,
    const FtVec3d *right);

// FUNCTION: FUNWIN 0x00465BA0
/*
 * Calcule le carre de la distance entre deux vecteurs 3D.
 *
 * Parameters:
 *   left: premier vecteur.
 *   right: second vecteur.
 * Returns: distance au carre.
 */
double ft_render_squared_distance_vec3d(
    const FtVec3d *left,
    const FtVec3d *right);

// FUNCTION: FUNWIN 0x00465BD0
/*
 * Calcule la longueur euclidienne d un vecteur 3D.
 *
 * Parameters:
 *   vector: vecteur a mesurer.
 * Returns: longueur du vecteur.
 */
double ft_render_length_vec3d(const FtVec3d *vector);

// FUNCTION: FUNWIN 0x00465BF0
/*
 * Normalise un vecteur 3D en place si sa longueur est non nulle.
 *
 * Parameters:
 *   vector: vecteur modifie en place.
 * Returns: nothing.
 */
void ft_render_normalize_vec3d_in_place(FtVec3d *vector);

// FUNCTION: FUNWIN 0x00465C30
/*
 * Divise chaque composante d un vecteur 3D par un scalaire.
 *
 * Parameters:
 *   vector: vecteur modifie en place.
 *   divisor: diviseur scalaire.
 * Returns: nothing.
 */
void ft_render_divide_vec3d_by_float(FtVec3d *vector, float divisor);

// FUNCTION: FUNWIN 0x00465C50
/*
 * Multiplie chaque composante d un vecteur 3D par un scalaire.
 *
 * Parameters:
 *   vector: vecteur modifie en place.
 *   scale: multiplicateur scalaire.
 * Returns: nothing.
 */
void ft_render_scale_vec3d_by_float(FtVec3d *vector, float scale);

// FUNCTION: FUNWIN 0x00465C70
/*
 * Soustrait un vecteur 3D au vecteur destination.
 *
 * Parameters:
 *   destination: vecteur modifie en place.
 *   subtrahend: vecteur soustrait.
 * Returns: nothing.
 */
void ft_render_subtract_vec3d_in_place(
    FtVec3d *destination,
    const FtVec3d *subtrahend);

// FUNCTION: FUNWIN 0x00465CA0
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

#ifndef FT_DECLARED_FtPackedAngleRotationMatrixConvention
#define FT_DECLARED_FtPackedAngleRotationMatrixConvention
typedef struct FtPackedAngleRotationMatrixConvention {
    float element[9];
} FtPackedAngleRotationMatrixConvention;
#endif

#ifndef FT_DECLARED_FtPackedAngleVector3
#define FT_DECLARED_FtPackedAngleVector3
/* Three consecutive packed angles passed by value (one turn = 2^32). */
typedef struct FtPackedAngleVector3 {
    unsigned long angle_0;
    unsigned long angle_1;
    unsigned long angle_2;
} FtPackedAngleVector3;
#endif

#ifndef FT_DECLARED_FtFloatVector3
#define FT_DECLARED_FtFloatVector3
typedef struct FtFloatVector3 {
    float x_00;
    float y_04;
    float z_08;
} FtFloatVector3;
#endif

#ifndef FT_DECLARED_FtFloatVector3Array
#define FT_DECLARED_FtFloatVector3Array
typedef struct FtFloatVector3Array {
    int32_t count_00;
    FtAddress32 values_04;
} FtFloatVector3Array;
#endif

#ifndef FT_DECLARED_FtProjectionContextPartial
#define FT_DECLARED_FtProjectionContextPartial
typedef struct FtProjectionContextPartial {
    uint8_t unknown_00[0x28];
    float scale_y_28;
    float scale_x_2c;
    int32_t center_x_30;
    int32_t center_y_34;
} FtProjectionContextPartial;
#endif

#ifndef FT_DECLARED_FtFloatMatrix3x3
#define FT_DECLARED_FtFloatMatrix3x3
typedef struct FtFloatMatrix3x3 {
    float values[9];
} FtFloatMatrix3x3;
#endif

#pragma pack(push, 1)
#ifndef FT_DECLARED_FtCopiedResourceRecordPartial
#define FT_DECLARED_FtCopiedResourceRecordPartial
typedef struct FtCopiedResourceRecordPartial {
    FtAddress32 name_00;
    unsigned char unknown_04[0x1D];
    FtAddress32 payload_21;
    FtAddress32 owned_name_25;
    FtAddress32 owned_payload_29;
    unsigned char unknown_2d[0x20];
} FtCopiedResourceRecordPartial;
#endif
#pragma pack(pop)

#pragma pack(push, 4)
#ifndef FT_DECLARED_FtRendererBucketSourcePartial
#define FT_DECLARED_FtRendererBucketSourcePartial
typedef struct FtRendererBucketSourcePartial {
    unsigned char pad_00[0x0C];
    long face_count_0c;
    FtAddress32 face_records_10;
    FtAddress32 float_values_14;
    unsigned long field_18;
    FtAddress32 resource_index_table_1c;
} FtRendererBucketSourcePartial;
#endif

#ifndef FT_DECLARED_FtRendererFaceIndexRecordPartial
#define FT_DECLARED_FtRendererFaceIndexRecordPartial
typedef struct FtRendererFaceIndexRecordPartial {
    long field_00;
    long index0_04;
    long index1_08;
    long index2_0c;
} FtRendererFaceIndexRecordPartial;
#endif

#ifndef FT_DECLARED_FtRendererVertexPartial
#define FT_DECLARED_FtRendererVertexPartial
typedef struct FtRendererVertexPartial {
    long x_00;
    long y_04;
    long depth_08;
} FtRendererVertexPartial;
#endif

#ifndef FT_DECLARED_FtRendererResourceDescriptorPartial
#define FT_DECLARED_FtRendererResourceDescriptorPartial
typedef struct FtRendererResourceDescriptorPartial {
    unsigned long field_00;
    long scale_x_04;
    long scale_y_08;
    unsigned long field_0c;
    unsigned long field_10;
    unsigned long field_14;
    unsigned long packed_18;
    unsigned long field_1c;
    unsigned long field_20;
    unsigned long field_24;
    unsigned long field_28;
    unsigned long field_2c;
    unsigned long field_30;
    unsigned long field_34;
    unsigned long field_38;
    unsigned long field_3c;
} FtRendererResourceDescriptorPartial;
#endif

#ifndef FT_DECLARED_FtRendererBucketNodePartial
#define FT_DECLARED_FtRendererBucketNodePartial
typedef struct FtRendererBucketNodePartial {
    FtAddress32 next_00;
    unsigned long source_dword_offset_04;
} FtRendererBucketNodePartial;
#endif
#pragma pack(pop)

#ifndef FT_DECLARED_FtRendererBucketLink
#define FT_DECLARED_FtRendererBucketLink
typedef struct FtRendererBucketLink {
    FtAddress32 next_00;
    uint32_t source_dword_offset_04;
} FtRendererBucketLink;
#endif

#ifndef FT_DECLARED_FtRendererDispatchCommand
#define FT_DECLARED_FtRendererDispatchCommand
typedef struct FtRendererDispatchCommand {
    FtAddress32 state_00;
    FtAddress32 data_04;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t unknown_14[9];
} FtRendererDispatchCommand;
#endif


/* ---- Globals -------------------------------------------------------- */

extern FtPointerTableState g_51FD00;
extern uint32_t g_FtRendererStateByOffset5203A0[4];

extern FtAddress32 g_render_rgb_palette_for_quantized_index_table;
extern FtAddress32 g_render_quantized_rgb_palette_index_table;
extern int32_t g_render_quantized_palette_initialization_pending;
extern int32_t g_render_resource_conversion_pending;

extern int32_t g_render_packed_angle_sine_table[0x1000];

extern uint32_t g_render_shared_record_field0;
extern uint32_t g_render_shared_record_field4;
extern uint8_t g_render_workspace_a;
extern uint8_t g_render_workspace_b;
extern FtAddress32 g_render_workspace_cursor_a;
extern FtAddress32 g_render_workspace_cursor_b;
extern uint32_t g_render_resource_table_offset;
extern uint32_t g_render_resource_entry_count;
extern FtAddress32 g_render_shared_record_pointer_table[1024];
extern FtAddress32 g_render_shared_record_pointer_table_last[4529];
extern uint32_t g_render_command_buffer;
extern uint32_t g_render_command_source;
extern uint32_t g_render_command_source_field1;
extern uint32_t g_render_command_source_field2;
extern uint32_t g_render_command_source_field3;
extern unsigned char g_FtObservedAbsoluteData_0051FEF0[104];
extern uint32_t g_FtRendererStateByOffset51FC20[4];

/* ---- External routines ---------------------------------------------- */

extern void __cdecl ft_render_initialize_packed_angle_sine_table(void);
extern void __cdecl ft_render_initialize_default_renderer_resource_descriptor(void);
extern void __cdecl ft_render_initialize_renderer_registry_state(void);
extern void __cdecl InitializeRendererStateByOffset51FE98(void);
extern void __cdecl ft_render_initialize_default_resource_lookup_record(void);
extern void __cdecl InitializeRendererStateByOffset51FE30(void);
extern void __cdecl ft_render_initialize_resource_record_registry(void);
extern FtAddress32 ft_render_allocate_memory_if_nonzero(uint32_t size);
extern void ft_render_build_quantized_rgb_palette_index_table(
    const uint8_t *palette, uint8_t *output);
extern void ft_render_get_resource_lookup_record_by_index(
    FtResourceLookupRecord *destination, int32_t index);
extern int32_t ft_render_configure_software_render_target(
    uint32_t target, uint32_t width, uint32_t height,
    uint32_t parameter4, uint32_t parameter5);
extern void ft_render_prepare_renderer_resources_for_lookup(
    FtResourceLookupRecord *lookup);
extern int32_t ft_render_software_renderer_dispatch18(uint32_t command);

/* ---- Routines of this unit ------------------------------------------ */

void __cdecl ft_render_initialize_renderer_state_tables(void);
void ft_render_resource_lookup_entries(
    int32_t lookup_index,
    uint32_t render_target,
    const uint8_t *palette);
/*
 * Builds packed-angle matrices for a stored renderer resource, projects its
 * vertices into the renderer workspace, optionally emits buckets, then releases
 * the two temporary resource records.
 */
void ft_render_resource_with_packed_angle_transform(
    FtStoredResourceLookupRecord stored,
    FtResourceLookupRecord lookup,
    unsigned long render_target);
/* Build the 3x3 rotation matrix from three packed angles (Q31 sine table). */
void ft_render_build_packed_angle_rotation_matrix_3x3(
    FtPackedAngleRotationMatrixConvention *matrix,
    FtPackedAngleVector3 angles);
/* Compose two packed-angle rotations into one 3x3 float matrix. */
void ft_render_build_composite_packed_angle_rotation_matrix_3x3(
    FtPackedAngleRotationMatrixConvention *matrix,
    uint32_t angle_0,
    uint32_t angle_1,
    uint32_t angle_2,
    uint32_t angle_3,
    uint32_t angle_4,
    uint32_t angle_5);
/* Project vertices through a 3x3 matrix and translation into the workspace;
 * advances the workspace cursor by three DWORDs per vertex. */
void ft_render_transform_renderer_vertices_to_workspace(
    const FtFloatVector3Array *vertices,
    const FtProjectionContextPartial *projection,
    const FtFloatMatrix3x3 *matrix,
    uint32_t unused,
    float tx,
    float ty,
    float tz);
/* Transform a double point by a float matrix and translation, then project
 * X/Y about the fixed screen center. No zero-depth check. */
void ft_render_transform_and_project_renderer_point(
    const double point[3],
    const float matrix[9],
    double projected[3],
    const double translation[3]);
void ft_render_no_op_before_renderer_resource_state_reset(void);
/* Builds renderer bucket nodes for visible source faces. */
void ft_render_build_renderer_buckets_from_resource(
    FtAddress32 source_address,
    unsigned long unknown_arg_1,
    unsigned long unknown_arg_2,
    FtAddress32 vertex_table_address);
void ft_render_initialize_renderer_resource_workspace(void);
void ft_render_submit_renderer_bucket_links(void);
void InitializeRendererStateByOffset51FC20(void);


#endif

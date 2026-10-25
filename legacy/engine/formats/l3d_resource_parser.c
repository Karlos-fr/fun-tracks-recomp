/* Audit 2026-10-17: reconstructed bodies 0x004682A0-0x00468C7C inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
* L3D resource file parser compilation unit.
*
* Probable original compilation unit: 0x004682A0-0x00468C7F
*/
#include "formats/l3d_resource_parser.h"
#include <stdlib.h>
#include <string.h>

/* Origine : 0x004BAF0C g_FtNamedRecordListHead. */
FtAddress32 g_l3d_named_record_list_head = 0;

// GLOBAL: FUNWIN 0x004BAF10
FtAddress32 g_FtObservedPointer_004BAF10 =
    (FtAddress32)(uintptr_t)&g_l3d_named_record_list_head;

// GLOBAL: FUNWIN 0x00520450
uint8_t g_FtObservedAbsoluteData_00520450[144];

// GLOBAL: FUNWIN 0x005204E0
uint8_t g_FtObservedAbsoluteData_005204E0[2504];

// GLOBAL: FUNWIN 0x0052556C
uint8_t g_FtObservedAbsoluteData_0052556C[4];

// GLOBAL: FUNWIN 0x005255A0
uint8_t g_FtObservedAbsoluteData_005255A0[40];

// GLOBAL: FUNWIN 0x005255C8
FtAddress32 g_FtObservedAbsoluteData_005255C8;

/* Origine : 0x0052560C g_FtResourceChunkCursor. */
FtAddress32 g_resource_chunk_cursor;

// GLOBAL: FUNWIN 0x00525640
unsigned char g_FtObservedResourceRecord_00525640[84];

// GLOBAL: FUNWIN 0x00525694
FtAddress32 g_FtObservedAbsoluteData_00525694;

// GLOBAL: FUNWIN 0x005256B8
unsigned char g_FtObservedResourceRecord_005256B8[1332];

// GLOBAL: FUNWIN 0x00525BF0
long g_FtObservedAbsoluteData_00525BF0;

extern unsigned char g_FtObservedAbsoluteData_005204E0[2504];
extern unsigned char g_FtObservedAbsoluteData_0052556C[4];
extern unsigned char g_FtObservedAbsoluteData_005255A0[40];
extern FtAddress32 g_FtObservedAbsoluteData_005255C8;
extern FtAddress32 g_FtObservedAbsoluteData_00525694;
extern long g_FtObservedAbsoluteData_00525BF0;
extern FtAddress32 g_l3d_named_record_list_head;
extern FtAddress32 g_resource_chunk_cursor;

extern void ft_render_initialize_resource_record_by_variant(void *record, int variant);
extern void ft_render_release_resource_record_payload_allocations(void *record);
extern void ft_render_append_dword_to_growable_array(
FtAddress32 *array_address,
long *count,
unsigned long value);
void ft_l3d_parse_l3d_resource_chunk_stream(void);

#define FT_L3D_VECTOR_LIST_A ((FtAddress32 *)(void *)g_FtObservedAbsoluteData_005204E0)
#define FT_L3D_VECTOR_LIST_B ((FtAddress32 *)(void *)g_FtObservedAbsoluteData_005255A0)
#define FT_L3D_ACTIVE_NODE_LIST (*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_0052556C)
#define FT_L3D_ACTIVE_NODE_LIST_ADDRESS ((FtAddress32 *)(void *)g_FtObservedAbsoluteData_0052556C)
#define FT_L3D_ACTIVE_NODE_LIST_TAIL (g_FtObservedAbsoluteData_005255C8)
#define FT_L3D_STREAM_LIMIT (g_FtObservedAbsoluteData_00525694)
#define FT_L3D_MISSING_INPUT_FLAG (g_FtObservedAbsoluteData_00525BF0)

/* Origine : 0x004682A0 ParseL3dResourceFile. */
/*
* Initializes the L3D parser state, parses the resource chunk stream, releases
* temporary records, then copies five parser counters to the caller buffer.
*
* Parameters:
*   counters_out: destination for five DWORD parser counters.
*   stream_cursor: initial chunk stream cursor stored in the global cursor.
*   stream_limit: stream limit stored for the chunk reader.
*   input_a: required input pointer or handle; zero marks missing input.
*   input_b: required input pointer or handle; zero marks missing input.
* Returns: counters_out after copying the five counters.
*/
unsigned long *ft_l3d_parse_l3d_resource_file(
unsigned long *counters_out,
FtAddress32 stream_cursor,
FtAddress32 stream_limit,
FtAddress32 input_a,
FtAddress32 input_b)
{
    FtL3dNamedRecord *record;
    FtAddress32 next_record;

    FT_L3D_MISSING_INPUT_FLAG = 0;
    FT_L3D_VECTOR_LIST_A[0] = 0;
    FT_L3D_VECTOR_LIST_A[1] = 0;
    FT_L3D_VECTOR_LIST_A[2] = 0;
    FT_L3D_VECTOR_LIST_A[3] = 0;
    FT_L3D_VECTOR_LIST_A[4] = 0;
    FT_L3D_VECTOR_LIST_B[0] = 0;
    FT_L3D_VECTOR_LIST_B[1] = 0;
    FT_L3D_VECTOR_LIST_B[2] = 0;
    FT_L3D_VECTOR_LIST_B[3] = 0;
    FT_L3D_VECTOR_LIST_B[4] = 0;

    g_resource_chunk_cursor = stream_cursor;
    FT_L3D_STREAM_LIMIT = stream_limit;

    if (input_a == 0 || input_b == 0) {
        FT_L3D_MISSING_INPUT_FLAG = 1;
    }

    FT_L3D_ACTIVE_NODE_LIST = 0;
    FT_L3D_ACTIVE_NODE_LIST_TAIL = (FtAddress32)(uintptr_t)FT_L3D_ACTIVE_NODE_LIST_ADDRESS;

    next_record = g_l3d_named_record_list_head;
    while (next_record != 0) {
        record = (FtL3dNamedRecord *)(uintptr_t)next_record;
        record->field_04 = 0;
        next_record = record->next_20;
    }

    ft_render_initialize_resource_record_by_variant(&g_FtObservedResourceRecord_005256B8[0], 7);
    ft_render_initialize_resource_record_by_variant(&g_FtObservedResourceRecord_00525640[0], 2);

    ft_l3d_parse_l3d_resource_chunk_stream();

    ft_render_release_resource_record_payload_allocations(&g_FtObservedResourceRecord_00525640[0]);
    ft_render_release_resource_record_payload_allocations(&g_FtObservedResourceRecord_005256B8[0]);

    ft_render_append_dword_to_growable_array(
    &FT_L3D_VECTOR_LIST_A[1],
    (long *)&FT_L3D_VECTOR_LIST_B[1],
    0);
    ft_render_append_dword_to_growable_array(
    &FT_L3D_VECTOR_LIST_A[4],
    (long *)&FT_L3D_VECTOR_LIST_B[4],
    0);
    ft_render_append_dword_to_growable_array(
    &FT_L3D_VECTOR_LIST_A[3],
    (long *)&FT_L3D_VECTOR_LIST_B[3],
    0);
    ft_render_append_dword_to_growable_array(
    &FT_L3D_VECTOR_LIST_A[2],
    (long *)&FT_L3D_VECTOR_LIST_B[2],
    0);

    record = (FtL3dNamedRecord *)(uintptr_t)FT_L3D_ACTIVE_NODE_LIST;
    while (record != 0) {
        FtL3dNamedRecord *next;

        next = *(FtL3dNamedRecord **)((unsigned char *)record + 8);
        free(record);
        record = next;
    }

    return (unsigned long *)memcpy(counters_out, FT_L3D_VECTOR_LIST_A, 20);
}



/* Origine : 0x00468400 ReleaseNamedRecordList. */
void ft_l3d_release_named_record_list(void)
{
    FtL3dNamedRecord *record;

    record = (FtL3dNamedRecord *)(uintptr_t)g_l3d_named_record_list_head;
    while (record != 0) {
        FtL3dNamedRecord *next;

        if (record->name_00 != 0u) {
            free((void *)(uintptr_t)record->name_00);
        }
        next = (FtL3dNamedRecord *)(uintptr_t)record->next_20;
        free(record);
        record = next;
    }
}

extern unsigned char g_FtObservedAbsoluteData_00520450[144];
extern FtAddress32 g_FtObservedPointer_004BAF10;

extern unsigned short ft_l3d_begin_next_resource_chunk(void);
extern void ft_l3d_end_current_resource_chunk(void);
extern long ft_l3d_current_resource_chunk_has_remaining_data(void);
extern unsigned long ft_l3d_read_next_resource_chunk_dword(void);
extern float ft_l3d_read_next_resource_chunk_float(void);
extern void ft_render_get_resource_lookup_record_by_index(
FtL3dTemporaryRecord *destination,
long index);
extern long ft_render_update_resource_lookup_record_slot(
FtL3dTemporaryRecord *record,
long index);
extern FtAddress32 ft_render_store_renderer_resource_record(
FtAddress32 source_address,
long slot);
extern void ft_render_copy_resource_record_deep_by_index(void *destination, long index);
extern long ft_render_store_or_remove_resource_record_by_index(void *source, long index);
extern long ft_render_load_and_register_indexed_texture_resource(
const char *file_name,
const char *path_prefix,
FtAddress32 *array_allocations,
long *array_counts);

#define FT_TEMP_RECORD ((FtL3dTemporaryRecord *)(void *)g_FtObservedAbsoluteData_00520450)
#define FT_ACTIVE_NODE_LIST (*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_0052556C)
#define FT_ACTIVE_NODE_LIST_TAIL (g_FtObservedAbsoluteData_005255C8)
#define FT_STREAM_LIMIT (g_FtObservedAbsoluteData_00525694)
#define FT_MISSING_INPUT_FLAG (g_FtObservedAbsoluteData_00525BF0)
#define FT_TARGET_4100 ((FtL3dTarget4100 *)(void *)(*(FtAddress32 *)(void *)(g_FtObservedResourceRecord_005256B8 + 56)))
#define FT_TARGET_4200 ((FtL3dTarget4200 *)(void *)(*(FtAddress32 *)(void *)(g_FtObservedResourceRecord_00525640 + 56)))
#define FT_STATE_256BC_FIELD00 (*(long *)(void *)(g_FtObservedResourceRecord_005256B8 + 4))
#define FT_STATE_256BC_FIELD04 (*(long *)(void *)((g_FtObservedResourceRecord_005256B8 + 4) + 4))
#define FT_LIST_SLOT_BAF10 (*(FtAddress32 *)(void *)&g_FtObservedPointer_004BAF10)
#define FT_LIST_SLOT_255C8 (g_FtObservedAbsoluteData_005255C8)
#define FT_FLOAT_0047AFDC 255.0f
/* The chunk cursor viewed as the current string. */
#define FT_CHUNK_STRING_CURSOR (*(char **)(void *)&g_resource_chunk_cursor)
/* Origine : 0x00468430 ParseL3dResourceChunkStream. */
/*
* Parses the current L3D resource chunk stream and builds renderer/material
* records from sections 0x3000, 0x4000 and 0x5000.
*
* Parameters: none.
* Returns: nothing.
*/
void ft_l3d_parse_l3d_resource_chunk_stream(void)
{
    FtL3dGroupRecord4100 *record4100;
    FtAddress32 resolved;
    long resolved_count;
    FtL3dRecord4200 *record4200;
    int token;
    long lookup_node;
    char *material_file_name;
    long *next_link;
    FtNamedRecordNode *named_node;
    long *entry_count;
    FtL3dTarget4200 *target4200;
    FtAddress32 created_record;
    FtAddress32 current_string;
    char *cursor_string;
    long index;
    long table_index;
    long byte_offset;
    FtL3dTarget4100 *target4100;
    float *minimum;
    long local_frame_00[20];
    FtL3dMaterialRecord *material;

    token = (unsigned short)ft_l3d_begin_next_resource_chunk();
    if (token != 0x1000) {
        goto final_consume;
    }
    if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
        goto final_consume;
    }

    do {
        token = (unsigned short)ft_l3d_begin_next_resource_chunk();
        switch(token) {
        default:
            if (token != 0x5000)
                break;
            if (FT_MISSING_INPUT_FLAG == 1) {
                break;
            }
            if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
                break;
            }

            do {
                if (ft_l3d_begin_next_resource_chunk() != 0x5100) {
                    goto end_5000_record;
                }

                ft_render_get_resource_lookup_record_by_index(FT_TEMP_RECORD, 0);
                /* Clear the three doubles and three longs of the record. */
                FT_TEMP_RECORD->field_24 = 0;
                FT_TEMP_RECORD->field_00 = 0.0;
                FT_TEMP_RECORD->field_08 = 0.0;
                FT_TEMP_RECORD->field_10 = 0.0;
                FT_TEMP_RECORD->field_18 = 0;
                FT_TEMP_RECORD->field_1c = 0;
                FT_TEMP_RECORD->field_20 = 0;

                while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                    switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                    case 0x5110:

                        token = ft_l3d_read_next_resource_chunk_dword();
                        lookup_node = (long)FT_ACTIVE_NODE_LIST;
                        if (lookup_node != 0) {
                            while (((FtL3dLookupNode *)(uintptr_t)lookup_node)->field_00 != (long)token) {
                                lookup_node = ((FtL3dLookupNode *)(uintptr_t)lookup_node)->next_08;
                                if (lookup_node == 0) {
                                    goto consume_5100_field;
                                }
                            }
                            FT_TEMP_RECORD->field_24 = ((FtL3dLookupNode *)(uintptr_t)lookup_node)->field_04;
                        }
                        break;
                    case 0x5120:

                        FT_TEMP_RECORD->field_00 = (double)ft_l3d_read_next_resource_chunk_float();
                        FT_TEMP_RECORD->field_08 = (double)ft_l3d_read_next_resource_chunk_float();
                        FT_TEMP_RECORD->field_10 = (double)ft_l3d_read_next_resource_chunk_float();
                        break;
                    case 0x5130:

                        FT_TEMP_RECORD->field_18 = (long)ft_l3d_read_next_resource_chunk_float();
                        FT_TEMP_RECORD->field_1c = (long)ft_l3d_read_next_resource_chunk_float();
                        FT_TEMP_RECORD->field_20 = (long)ft_l3d_read_next_resource_chunk_float();


                        break;
                    }
                consume_5100_field:
                    ft_l3d_end_current_resource_chunk();
                }

                token = (unsigned long)ft_render_update_resource_lookup_record_slot(FT_TEMP_RECORD, 0);
                if (token != 0) {
                    ft_render_append_dword_to_growable_array(
                    (FtAddress32 *)(void *)&g_FtObservedAbsoluteData_005204E0[8],
                    (long *)(void *)&g_FtObservedAbsoluteData_005255A0[8],
                    token);
                }
            end_5000_record:
                ft_l3d_end_current_resource_chunk();
            } while (ft_l3d_current_resource_chunk_has_remaining_data());
            break;
        case 0x3000:

            if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
                break;
            }
            do {
                if (ft_l3d_begin_next_resource_chunk() != 0x3100) {
                    goto end_3000_record;
                }

                material = (FtL3dMaterialRecord *)calloc(0x24u, 1u);
                material->name_00 = 0;
                material->field_04 = 0;
                material->field_08 = 0;
                material->field_20 = 0;
                material->field_0c = 1.0f;
                material->field_10 = 0.0f;
                material->field_14 = 0.0f;
                material->field_18 = 0.0f;
                material->field_1c = 0.0f;
                material_file_name = 0;

                while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                    switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                    case 0x3110:
                        material->field_04 = (long)ft_l3d_read_next_resource_chunk_dword();
                        break;
                    case 0x3130:

                        current_string = (FtAddress32)(uintptr_t)FT_CHUNK_STRING_CURSOR;
                        material_file_name = (char *)(uintptr_t)current_string;
                        cursor_string = (char *)(uintptr_t)current_string;
                        index = 0;
                        while (FT_CHUNK_STRING_CURSOR[index] != 0) {
                            ++index;
                        }
                        if (((char *)(uintptr_t)FT_CHUNK_STRING_CURSOR)[index] != '.') {
                            while (index > 0) {
                                --index;
                                if (((char *)(uintptr_t)FT_CHUNK_STRING_CURSOR)[index] == '.') {
                                    break;
                                }
                            }
                        }
                        if (index != 0) {
                            cursor_string = (char *)(uintptr_t)(FT_CHUNK_STRING_CURSOR + index);
                            cursor_string[1] = 'T';
                            cursor_string[2] = 'G';
                            cursor_string[3] = 'A';
                        }
                        break;


                    case 0x3140:
                        material->field_0c = ft_l3d_read_next_resource_chunk_float();
                        break;
                    case 0x3150:
                        material->field_10 = ft_l3d_read_next_resource_chunk_float();
                        material->field_14 = ft_l3d_read_next_resource_chunk_float();
                        material->field_18 = ft_l3d_read_next_resource_chunk_float();
                        material->field_1c = ft_l3d_read_next_resource_chunk_float();
                        break;
                    case 0x8001:

                        index = 0;
                        if (((char *)(uintptr_t)FT_CHUNK_STRING_CURSOR)[0] != 0) {
                            do {
                                ++index;
                            } while (((char *)(uintptr_t)FT_CHUNK_STRING_CURSOR)[index] != 0);
                        }
                        material->name_00 = (FtAddress32)(uintptr_t)calloc(
                        (unsigned long)(index + 1), 1u);
                        index = 0;
                        if (((char *)(uintptr_t)FT_CHUNK_STRING_CURSOR)[0] != 0) {
                            do {
                                ((char *)(uintptr_t)material->name_00)[index] =
                                ((char *)(uintptr_t)FT_CHUNK_STRING_CURSOR)[index];
                                ++index;
                            } while (((char *)(uintptr_t)FT_CHUNK_STRING_CURSOR)[index] != 0);
                        }
                        ((char *)(uintptr_t)material->name_00)[index] = 0;

                        break;
                    }
                    ft_l3d_end_current_resource_chunk();
                }

                named_node = (FtNamedRecordNode *)(uintptr_t)g_l3d_named_record_list_head;
                if (named_node != 0) {
                    do {
                        if (strcmp((const char *)(uintptr_t)named_node->name_00,
                        (const char *)(uintptr_t)material->name_00) == 0) {
                            named_node->key_04 = material->field_04;
                            break;
                        }
                        named_node = (FtNamedRecordNode *)(uintptr_t)named_node->next_20;
                    } while (named_node != 0);
                }
                if (named_node == 0 && material_file_name != 0) {
                    material->field_08 = ft_render_load_and_register_indexed_texture_resource(
                    material_file_name,
                    (const char *)(uintptr_t)FT_STREAM_LIMIT,
                    (FtAddress32 *)(void *)g_FtObservedAbsoluteData_005204E0,
                    (long *)(void *)g_FtObservedAbsoluteData_005255A0);
                    if (material->field_08 != 0) {
                        ft_render_copy_resource_record_deep_by_index(local_frame_00, material->field_08);
                        local_frame_00[3] = *(long *)(void *)&material->field_0c;
                        local_frame_00[4] = *(long *)(void *)&material->field_10;
                        local_frame_00[5] = *(long *)(void *)&material->field_14;
                        local_frame_00[6] = *(long *)(void *)&material->field_18;
                        local_frame_00[7] = *(long *)(void *)&material->field_1c;
                        ft_render_store_or_remove_resource_record_by_index(local_frame_00, material->field_08);
                    }
                }
                if (material->field_08 != 0) {
                    *(FtAddress32 *)(uintptr_t)FT_LIST_SLOT_BAF10 = (FtAddress32)(uintptr_t)material;
                    FT_LIST_SLOT_BAF10 = (FtAddress32)(uintptr_t)&material->field_20;
                } else {
                    if (material->name_00 != 0) {
                        free((void *)(uintptr_t)material->name_00);
                    }
                    free(material);
                }
            end_3000_record:
                ft_l3d_end_current_resource_chunk();
            } while (ft_l3d_current_resource_chunk_has_remaining_data());
            break;
        case 0x4000:

            if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
                break;
            }

            do {
                switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                case 0x4100:

                    record4100 = (FtL3dGroupRecord4100 *)calloc(0x0cu, 1u);
                    next_link = &record4100->field_08;
                    record4100->field_00 = 0;
                    record4100->field_04 = 0;
                    record4100->field_08 = 0;
                    target4100 = FT_TARGET_4100;
                    entry_count = &target4100->field_0c;
                    FT_STATE_256BC_FIELD00 = 0;
                    FT_STATE_256BC_FIELD04 = 0;
                    *entry_count = 0;
                    target4100->field_00 = 0;

                    while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                        switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                        case 0x4110:
                            token = ft_l3d_read_next_resource_chunk_dword();
                            record4100->field_00 = token;
                            break;

                        case 0x4120:
                            index = 0;
                            target4100->field_00 = (long)ft_l3d_read_next_resource_chunk_dword();
                            if (target4100->field_00 > 0) {
                                byte_offset = 0;
                                do {
                                    byte_offset += 12;
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->points_04 + byte_offset - 12) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->points_04 + byte_offset - 8) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->points_04 + byte_offset - 4) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    ++index;
                                } while (target4100->field_00 > index);
                            }
                            break;

                        case 0x4140:
                            *entry_count = (long)ft_l3d_read_next_resource_chunk_dword();
                            /* An unresolved key retains the previous resolved value. */
                            resolved = 0;
                            resolved_count = 0;
                            if (*entry_count > 0) {
                                table_index = 0;
                                byte_offset = 0;
                                do {
                                    token = ft_l3d_read_next_resource_chunk_dword();
                                    if (token != 0) {
                                        named_node = (FtNamedRecordNode *)(uintptr_t)g_l3d_named_record_list_head;
                                        if (named_node != 0) {
                                            while (named_node->key_04 != (long)token) {
                                                named_node = (FtNamedRecordNode *)(uintptr_t)
                                                named_node->next_20;
                                                if (named_node == 0) {
                                                    goto store_resolved_entry;
                                                }
                                            }
                                            resolved = named_node->value_08;
                                        }
                                    }
                                store_resolved_entry:
                                    *(FtAddress32 *)(void *)((unsigned char *)(uintptr_t)target4100->resolved_1c + byte_offset) =
                                    resolved;
                                    *(long *)(void *)((unsigned char *)(uintptr_t)target4100->entries_10 + table_index) = 3;
                                    *(long *)(void *)((unsigned char *)(uintptr_t)target4100->entries_10 + table_index + 4) =
                                    (long)ft_l3d_read_next_resource_chunk_dword();
                                    *(long *)(void *)((unsigned char *)(uintptr_t)target4100->entries_10 + table_index + 8) =
                                    (long)ft_l3d_read_next_resource_chunk_dword();
                                    *(long *)(void *)((unsigned char *)(uintptr_t)target4100->entries_10 + table_index + 12) =
                                    (long)ft_l3d_read_next_resource_chunk_dword();
                                            table_index += 16;
                                    byte_offset += 4;
                                    ++resolved_count;
                                } while (*entry_count > resolved_count);
                            }
                            break;

                        case 0x4150:
                            byte_offset = 0;
                            if (*entry_count > 0) {
                                table_index = 0;
                                do {
                                    table_index += 24;
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->faces_14 + table_index - 24) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->faces_14 + table_index - 20) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->faces_14 + table_index - 16) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->faces_14 + table_index - 12) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->faces_14 + table_index - 8) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    *(float *)(void *)((unsigned char *)(uintptr_t)target4100->faces_14 + table_index - 4) =
                                    ft_l3d_read_next_resource_chunk_float();
                                    ++byte_offset;
                                } while (*entry_count > byte_offset);
                            }
                            break;
                        }

                        ft_l3d_end_current_resource_chunk();
                    }

                    created_record = ft_render_store_renderer_resource_record(
                    (FtAddress32)(uintptr_t)&g_FtObservedResourceRecord_005256B8[0], 0);
                    record4100->field_04 = created_record;
                    if (record4100->field_04 != 0) {
                        ft_render_append_dword_to_growable_array(
                        (FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005204E0 + 12),
                        (long *)(void *)&g_FtObservedAbsoluteData_005255A0[12],
                        record4100->field_04);
                        *(FtAddress32 *)(uintptr_t)FT_LIST_SLOT_255C8 = (FtAddress32)record4100;
                        FT_LIST_SLOT_255C8 = (FtAddress32)next_link;
                        break;
                    }
                    free(record4100);
                    break;


                case 0x4200:

                    record4200 = (FtL3dRecord4200 *)calloc(0x0cu, 1u);
                    record4200->field_00 = 0;
                    record4200->field_04 = 0;
                    record4200->field_08 = 0;
                    target4200 = FT_TARGET_4200;
                    minimum = &target4200->field_14;
                    *minimum = 3.40282347e+38f;
                    target4200->field_18 = 3.40282347e+38f;

                    while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                        switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                        case 0x4210:
                            record4200->field_00 = (long)ft_l3d_read_next_resource_chunk_dword();
                            break;
                        case 0x4220:
                            target4200->field_1c = ft_l3d_read_next_resource_chunk_float();
                            break;
                        case 0x4230:
                            *minimum = ft_l3d_read_next_resource_chunk_float();
                            target4200->field_18 = ft_l3d_read_next_resource_chunk_float();
                            break;
                        case 0x8002:
                            target4200->field_04 = (long)(ft_l3d_read_next_resource_chunk_float() * FT_FLOAT_0047AFDC);
                            target4200->field_08 = (long)(ft_l3d_read_next_resource_chunk_float() * FT_FLOAT_0047AFDC);
                            target4200->field_0c = (long)(ft_l3d_read_next_resource_chunk_float() * FT_FLOAT_0047AFDC);
                            break;
                        }
                        ft_l3d_end_current_resource_chunk();
                    }

                    record4200->field_04 = ft_render_store_renderer_resource_record(
                    (FtAddress32)(uintptr_t)&g_FtObservedResourceRecord_00525640[0], 0);
                    if (record4200->field_04 != 0) {
                        ft_render_append_dword_to_growable_array(
                        (FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005204E0 + 12),
                        (long *)(void *)&g_FtObservedAbsoluteData_005255A0[12],
                        record4200->field_04);
                        *(FtAddress32 *)(uintptr_t)FT_LIST_SLOT_255C8 =
                        (FtAddress32)(uintptr_t)record4200;
                        FT_LIST_SLOT_255C8 = (FtAddress32)(uintptr_t)&record4200->field_08;
                        goto consume_4000_record;
                    }
                    free(record4200);

                    break;
                }
            consume_4000_record:
                ft_l3d_end_current_resource_chunk();
            } while (ft_l3d_current_resource_chunk_has_remaining_data());
            break;
        }
        ft_l3d_end_current_resource_chunk();
    } while(ft_l3d_current_resource_chunk_has_remaining_data());
final_consume:
    ft_l3d_end_current_resource_chunk();
}

/* Resource chunk scope stack and stream cursor readers (0x00468C80..
 * 0x00468D9F), part of this file: LINK 4.20 pulled them right after the
 * parser, before the span and voice modules that earlier members of the
 * engine library reference, so they share its object; only the parser
 * calls them, and the chunk scope head 0x00525BEC sits against the
 * parser's .bss block. */
#define FT_RESOURCE_CHUNK_SCOPE_HEAD g_FtResourceChunkScopeHead525BEC
#define FT_RESOURCE_CHUNK_CURSOR g_resource_chunk_cursor

/* Origine : 0x00468C80 BeginNextResourceChunk. */
unsigned short ft_l3d_begin_next_resource_chunk(void)
{
    FtAddress32 *slot;
    FtResourceChunkScope *scope;
    unsigned long chunk_size;
    unsigned short chunk_id;

    slot = &FT_RESOURCE_CHUNK_SCOPE_HEAD;
    if (*slot != 0) {
        do {
            scope = (FtResourceChunkScope *)(uintptr_t)*slot;
            slot = &scope->next;
        } while (*slot != 0);
    }

    *slot = (FtAddress32)(uintptr_t)calloc(12, 1);
    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    scope->start = FT_RESOURCE_CHUNK_CURSOR;
    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    scope->next = 0;
    chunk_id = ft_l3d_read_next_resource_chunk_word();
    chunk_size = ft_l3d_read_next_resource_chunk_dword();
    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    scope->size = chunk_size;
    return chunk_id;
}

/* Origine : 0x00468CE0 EndCurrentResourceChunk. */
void ft_l3d_end_current_resource_chunk(void)
{
    FtAddress32 *slot;
    FtResourceChunkScope *scope;

    slot = &FT_RESOURCE_CHUNK_SCOPE_HEAD;
    if (*slot != 0) {
        scope = (FtResourceChunkScope *)(uintptr_t)*slot;
        if (scope->next != 0) {
            do {
                scope = (FtResourceChunkScope *)(uintptr_t)*slot;
                slot = &scope->next;
                scope = (FtResourceChunkScope *)(uintptr_t)*slot;
            } while (scope->next != 0);
        }

        scope = (FtResourceChunkScope *)(uintptr_t)*slot;
        FT_RESOURCE_CHUNK_CURSOR = scope->start + scope->size;
        free((void *)(uintptr_t)*slot);
        *slot = 0;
    }
}

/* Origine : 0x00468D30 CurrentResourceChunkHasRemainingData. */
long ft_l3d_current_resource_chunk_has_remaining_data(void)
{
    FtAddress32 *slot;
    FtResourceChunkScope *scope;

    slot = &FT_RESOURCE_CHUNK_SCOPE_HEAD;
    if (*slot == 0) {
        return 0;
    }

    while (((FtResourceChunkScope *)(uintptr_t)*slot)->next != 0) {
        scope = (FtResourceChunkScope *)(uintptr_t)*slot;
        slot = &scope->next;
    }

    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    return (unsigned char *)(uintptr_t)scope->start + scope->size >
        (unsigned char *)(uintptr_t)FT_RESOURCE_CHUNK_CURSOR;
}

/* Origine : 0x00468D70 ReadNextResourceChunkWord. */
unsigned short ft_l3d_read_next_resource_chunk_word(void)
{
    unsigned short value;

    value = *(unsigned short *)(uintptr_t)FT_RESOURCE_CHUNK_CURSOR;
    FT_RESOURCE_CHUNK_CURSOR += 2;
    return value;
}

/* Origine : 0x00468D80 ReadNextResourceChunkDword. */
unsigned long ft_l3d_read_next_resource_chunk_dword(void)
{
    unsigned long value;

    value = *(unsigned long *)(uintptr_t)FT_RESOURCE_CHUNK_CURSOR;
    FT_RESOURCE_CHUNK_CURSOR += 4;
    return value;
}

/* Origine : 0x00468D90 ReadNextResourceChunkFloat. */
float ft_l3d_read_next_resource_chunk_float(void)
{
    float value;

    value = *(float *)(uintptr_t)FT_RESOURCE_CHUNK_CURSOR;
    FT_RESOURCE_CHUNK_CURSOR += 4;
    return value;
}

// GLOBAL: FUNWIN 0x00525BEC
FtAddress32 g_FtResourceChunkScopeHead525BEC;

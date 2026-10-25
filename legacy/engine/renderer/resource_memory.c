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
#include "renderer/resource_memory.h"
#include <math.h>
#include <string.h>
#include <fcntl.h>
#include <io.h>
#include <stdlib.h>
#include <stdio.h>

/* ---- Renderer state tables, lookup rendering, packed-angle matrices and
 * projection, 0x0045E740..0x0045F5C0. */
/* Sine of a packed angle (one turn = 2^32) from the Q31 table. */
static __inline double PackedAngleSine(uint32_t angle)
{
    uint32_t offset;

    offset = (angle & 0xfff3ffffu) >> 18;
    return (double)*(const int32_t *)(
        (const uint8_t *)g_render_packed_angle_sine_table + offset) / 2147483648.0;
}

/* Origine : 0x0045E740 InitializeRendererStateTables. */
void __cdecl ft_render_initialize_renderer_state_tables(void)
{
    g_render_empty_pointer_table.free_slot_hint = 0;
    g_render_empty_pointer_table.scan_hint = 0;
    g_render_empty_pointer_table.capacity = 0;
    g_render_empty_pointer_table.entries = 0;
    g_FtRendererStateByOffset51FE98 = g_render_empty_pointer_table;
    g_FtResourceRecordStateByOffset5203B8 = g_render_empty_pointer_table;
    g_FtResourceLookupStateByOffset520360 = g_render_empty_pointer_table;
    g_FtRendererStateByOffset51FE30 = g_render_empty_pointer_table;
    g_FtPointerTableFreeCursorByOffset51FC88 = g_render_empty_pointer_table;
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

/* Origine : 0x0045E890 RenderResourceLookupEntries. */
void ft_render_resource_lookup_entries(
    int32_t lookup_index,
    uint32_t render_target,
    const uint8_t *palette)
{
    FtResourceLookupRecord lookup;
    FtRendererResourceRecord resource;
    FtStoredResourceLookupRecord *stored;
    const unsigned long *payload;
    int32_t index;

    if (g_render_quantized_palette_initialization_pending == 1) {
        g_render_rgb_palette_for_quantized_index_table = (FtAddress32)palette;
        g_render_quantized_rgb_palette_index_table = ft_render_allocate_memory_if_nonzero(0x10000u);
        if (g_render_resource_conversion_pending == 1) {
            ft_render_build_quantized_rgb_palette_index_table(
                (const uint8_t *)g_render_rgb_palette_for_quantized_index_table,
                (uint8_t *)g_render_quantized_rgb_palette_index_table);
        }
    }

    ft_render_get_resource_lookup_record_by_index(&lookup, lookup_index);
    ft_render_initialize_resource_record_by_variant(&resource, lookup.resource_index);
    payload = (const unsigned long *)resource.payload_38;
    if (g_render_quantized_palette_initialization_pending == 1) {
        ft_render_prepare_renderer_resources_for_lookup(&lookup);
    }
    g_render_quantized_palette_initialization_pending = 0;

    ft_render_configure_software_render_target(render_target, payload[5], payload[5], payload[6], 8u);
    ft_render_no_op_before_renderer_resource_state_reset();
    ft_render_initialize_renderer_resource_workspace();

    for (index = 1; index < g_FtResourceLookupStateByOffset520360.capacity; ++index) {
        stored = (FtStoredResourceLookupRecord *)g_FtResourceLookupStateByOffset520360.entries[index];
        if (stored != 0) {
            ft_render_resource_with_packed_angle_transform(*stored, lookup, render_target);
        }
    }

    ft_render_submit_renderer_bucket_links();
}

/* Origine : 0x0045E9B0 RenderResourceWithPackedAngleTransform. */
void ft_render_resource_with_packed_angle_transform(
    FtStoredResourceLookupRecord stored,
    FtResourceLookupRecord lookup,
    unsigned long render_target)
{
    FtPackedAngleVector3 negative_angles;
    float projected_z;
    float projected_y;
    float projected_x;
    FtPackedAngleRotationMatrixConvention base_matrix;
    FtRendererResourceRecord primary_resource;
    FtRendererResourceRecord secondary_resource;
    double delta_x;
    double delta_y;
    double delta_z;
    FtAddress32 workspace_cursor;

    negative_angles.angle_0 = (unsigned long)-(long)lookup.secondary.values[0];
    negative_angles.angle_1 = (unsigned long)-(long)lookup.secondary.values[1];
    negative_angles.angle_2 = (unsigned long)-(long)lookup.secondary.values[2];

    ft_render_build_packed_angle_rotation_matrix_3x3(&base_matrix, negative_angles);

    /* The records hold doubles at these dword positions. */
    delta_z = stored.lookup.position.y - lookup.position.y;
    delta_y = stored.lookup.position.z - lookup.position.z;
    delta_x = stored.lookup.position.x - lookup.position.x;

    projected_x = (float)(base_matrix.element[3] * delta_z +
                          base_matrix.element[6] * delta_y +
                          base_matrix.element[0] * delta_x);
    projected_y = (float)(base_matrix.element[4] * delta_z +
                          base_matrix.element[7] * delta_y +
                          base_matrix.element[1] * delta_x);
    projected_z = (float)(base_matrix.element[5] * delta_z +
                          base_matrix.element[8] * delta_y +
                          base_matrix.element[2] * delta_x);

    ft_render_build_composite_packed_angle_rotation_matrix_3x3(
        &base_matrix,
        stored.lookup.secondary.values[0],
        stored.lookup.secondary.values[1],
        stored.lookup.secondary.values[2],
        negative_angles.angle_0,
        negative_angles.angle_1,
        negative_angles.angle_2);

    ft_render_initialize_resource_record_by_variant(&primary_resource, stored.lookup.resource_index);
    ft_render_initialize_resource_record_by_variant(&secondary_resource, lookup.resource_index);

    if (primary_resource.variant_34 == 1) {
        workspace_cursor = g_render_workspace_cursor_a;

        ft_render_transform_renderer_vertices_to_workspace(
            (const FtFloatVector3Array *)primary_resource.payload_38,
            (const FtProjectionContextPartial *)secondary_resource.payload_38,
            (const FtFloatMatrix3x3 *)&base_matrix,
            workspace_cursor,
            projected_x,
            projected_y,
            projected_z);

        ft_render_build_renderer_buckets_from_resource(
            primary_resource.payload_38,
            secondary_resource.payload_38,
            render_target,
            workspace_cursor);
    }

    ft_render_release_resource_record_payload_allocations(&primary_resource);
    ft_render_release_resource_record_payload_allocations(&secondary_resource);
}

/* Origine : 0x0045EB50 BuildPackedAngleRotationMatrix3x3. */
void ft_render_build_packed_angle_rotation_matrix_3x3(
    FtPackedAngleRotationMatrixConvention *matrix,
    FtPackedAngleVector3 angles)
{
    float cosine_0;
    float sine_0;
    float cosine_1;
    float sine_1;
    float cosine_2;
    float sine_2;
    float sine_1_cosine_0;
    float sine_1_sine_0;

    cosine_0 = PackedAngleSine(angles.angle_0 + 0x40000000u);
    sine_0 = PackedAngleSine(angles.angle_0);
    cosine_1 = PackedAngleSine(angles.angle_1 + 0x40000000u);
    sine_1 = PackedAngleSine(angles.angle_1);
    cosine_2 = PackedAngleSine(angles.angle_2 + 0x40000000u);
    sine_2 = PackedAngleSine(angles.angle_2);

    matrix->element[0] = cosine_1 * cosine_0;
    matrix->element[1] = -(cosine_1 * sine_0);
    matrix->element[2] = sine_1;

    sine_1_cosine_0 = sine_1 * cosine_0;
    matrix->element[3] = sine_0 * cosine_2 + sine_2 * sine_1_cosine_0;
    sine_1_sine_0 = sine_1 * sine_0;
    matrix->element[4] = cosine_2 * cosine_0 - sine_2 * sine_1_sine_0;
    matrix->element[5] = -(cosine_1 * sine_2);
    matrix->element[6] = sine_2 * sine_0 - cosine_2 * sine_1_cosine_0;
    matrix->element[7] = cosine_2 * sine_1_sine_0 + cosine_0 * sine_2;
    matrix->element[8] = cosine_2 * cosine_1;
}

/* Origine : 0x0045EC70 BuildCompositePackedAngleRotationMatrix3x3. */
/*
 * Compose two packed-angle rotations directly into a 3x3 float matrix.
 * Parameters: matrix receives nine floats; angle_0..2 and angle_3..5 are
 * the two sets of unsigned, wrapping packed angles.
 * Returns: nothing.
 */
void ft_render_build_composite_packed_angle_rotation_matrix_3x3(
    FtPackedAngleRotationMatrixConvention *matrix,
    unsigned long angle_0,
    unsigned long angle_1,
    unsigned long angle_2,
    unsigned long angle_3,
    unsigned long angle_4,
    unsigned long angle_5)
{
    float cosine_0, sine_0;
    float cosine_1, sine_1;
    float cosine_2, sine_2;
    float cosine_3, sine_3;
    float cosine_4, sine_4;
    float cosine_5, sine_5;
    float element_10, element_11, element_20, element_21;
    float cosine_5_sine_4;
    float product;
    float row_sum;
    float row_scaled;
    float row_difference;
    float residual;

    cosine_0 = PackedAngleSine(angle_0 + 0x40000000u);
    sine_0 = PackedAngleSine(angle_0);
    cosine_1 = PackedAngleSine(angle_1 + 0x40000000u);
    sine_1 = PackedAngleSine(angle_1);
    cosine_2 = PackedAngleSine(angle_2 + 0x40000000u);
    sine_2 = PackedAngleSine(angle_2);
    cosine_3 = PackedAngleSine(angle_3 + 0x40000000u);
    sine_3 = PackedAngleSine(angle_3);
    cosine_4 = PackedAngleSine(angle_4 + 0x40000000u);
    sine_4 = PackedAngleSine(angle_4);
    cosine_5 = PackedAngleSine(angle_5 + 0x40000000u);
    sine_5 = PackedAngleSine(angle_5);

    /* Second rotation (angles 3..5). */
    element_10 = (sine_5 * sine_4) * cosine_3 + cosine_5 * sine_3;
    cosine_5_sine_4 = cosine_5 * sine_4;
    element_20 = sine_3 * sine_5 - cosine_3 * cosine_5_sine_4;
    element_21 = sine_3 * cosine_5_sine_4 + cosine_3 * sine_5;
    element_11 = cosine_5 * cosine_3 - (sine_4 * sine_3) * sine_5;

    matrix->element[0] = ((cosine_4 * cosine_3) * cosine_0 - element_10 * sine_0) * cosine_1 +
        element_20 * sine_1;
    matrix->element[1] = element_21 * sine_1 -
        ((cosine_4 * sine_3) * cosine_0 + element_11 * sine_0) * cosine_1;
    matrix->element[2] = ((cosine_1 * sine_0) * sine_5 + cosine_5 * sine_1) * cosine_4 +
        (sine_4 * cosine_1) * cosine_0;

    product = sine_2 * sine_1;
    row_difference = cosine_2 * cosine_0 - product * sine_0;
    row_sum = cosine_2 * sine_0 + product * cosine_0;
    row_scaled = row_sum * cosine_4;
    matrix->element[3] = (cosine_3 * row_scaled - (sine_2 * cosine_1) * element_20) +
        row_difference * element_10;
    matrix->element[4] = row_difference * element_11 - (sine_2 * cosine_1) * element_21 -
        sine_3 * row_scaled;
    matrix->element[5] = sine_4 * row_sum -
        ((cosine_5 * sine_2) * cosine_1 + row_difference * sine_5) * cosine_4;

    product = cosine_2 * sine_1;
    row_sum = sine_2 * cosine_0 + product * sine_0;
    residual = sine_0 * sine_2 - product * cosine_0;
    product = cosine_4 * residual;
    matrix->element[6] = ((cosine_2 * cosine_1) * element_20 + cosine_3 * product) +
        row_sum * element_10;
    matrix->element[7] = ((cosine_1 * cosine_2) * element_21 - sine_3 * product) +
        row_sum * element_11;
    matrix->element[8] = ((cosine_2 * cosine_5) * cosine_1 - row_sum * sine_5) * cosine_4 +
        sine_4 * residual;
}

/* Origine : 0x0045EFD0 TransformRendererVerticesToWorkspace. */
/* Project the resource vertices through a float matrix into workspace triples.
 * Parameters: vertices and projection describe the input and viewport; matrix
 * is the 3x3 transform, unused is ignored, tx/ty/tz are its translation.
 * Returns: nothing; advances the workspace cursor by three words per vertex. */
void ft_render_transform_renderer_vertices_to_workspace(
    const FtFloatVector3Array *vertices,
    const FtProjectionContextPartial *projection,
    const FtFloatMatrix3x3 *matrix,
    uint32_t unused,
    float tx,
    float ty,
    float tz)
{
    const FtFloatVector3 *vertex;
    long remaining;
    float scale_x;
    long center_x;
    float scale_y;
    long center_y;
    float transformed_x;
    float transformed_y;
    float transformed_z;

    center_x = projection->center_x_30;
    center_y = projection->center_y_34;
    scale_x = projection->scale_x_2c;
    scale_y = projection->scale_y_28;
    vertex = (const FtFloatVector3 *)vertices->values_04;
    remaining = vertices->count_00;

    while (remaining > 0) {
        transformed_x = vertex->x_00 * matrix->values[0] + vertex->z_08 * matrix->values[6] +
                        vertex->y_04 * matrix->values[3] + tx;
        transformed_y = vertex->x_00 * matrix->values[1] + vertex->z_08 * matrix->values[7] +
                        vertex->y_04 * matrix->values[4] + ty;
        transformed_z = vertex->x_00 * matrix->values[2] + vertex->y_04 * matrix->values[5] +
                        vertex->z_08 * matrix->values[8] + tz;

        *(int32_t *)g_render_workspace_cursor_a =
            (int32_t)(transformed_x * scale_x / transformed_z) + center_x;
        g_render_workspace_cursor_a += sizeof(int32_t);
        *(int32_t *)g_render_workspace_cursor_a =
            (int32_t)(transformed_y * scale_y / transformed_z) + center_y;
        g_render_workspace_cursor_a += sizeof(int32_t);
        *(int32_t *)g_render_workspace_cursor_a = (int32_t)transformed_z;
        g_render_workspace_cursor_a += sizeof(int32_t);

        ++vertex;
        --remaining;
    }
}

/* Origine : 0x0045F0D0 TransformAndProjectRendererPoint. */
void ft_render_transform_and_project_renderer_point(
    const double point[3],
    const float matrix[9],
    double projected[3],
    const double translation[3])
{
    float transformed_y;
    float transformed_z;
    float transformed_x;

    transformed_y = matrix[7] * point[2] + matrix[1] * point[0] + matrix[4] * point[1] + translation[1];
    transformed_z = matrix[5] * point[1] + matrix[2] * point[0] + matrix[8] * point[2] + translation[2];
    transformed_x = matrix[3] * point[1] + matrix[6] * point[2] + matrix[0] * point[0] + translation[0];

    projected[0] = transformed_x * 65536.0f / transformed_z + 40960.0f;
    projected[1] = transformed_y * 65536.0f / transformed_z + 25600.0f;
    projected[2] = transformed_z;
}

/* Origine : 0x0045F150 NoOpBeforeRendererResourceStateReset. */
void ft_render_no_op_before_renderer_resource_state_reset(void)
{
}

/* Origine : 0x0045F160 BuildRendererBucketsFromResource. */
/* Append visible source faces to depth buckets and emit their UV payload.
 * Parameters: source address, two unread ABI slots, projected vertex base.
 * Returns: nothing; advances the command, node and payload cursors. */
void ft_render_build_renderer_buckets_from_resource(
    FtAddress32 source_address,
    unsigned long unread_camera_payload,
    unsigned long unread_render_target,
    FtAddress32 vertex_table_address)
{
    FtRendererBucketSourcePartial *source;
    FtRendererFaceIndexRecordPartial *face;
    FtRendererVertexPartial *vertex0;
    FtRendererVertexPartial *vertex1;
    FtRendererVertexPartial *vertex2;
    FtRendererVertexPartial *vertices;
    FtCopiedResourceRecordPartial resource_record;
    FtRendererResourceDescriptorPartial descriptor;
    FtRendererBucketNodePartial *node;
    unsigned long resource_offset;
    unsigned long face_offset;
    long coordinate_offset;
    long remaining_faces;
    long x1;
    long y1;
    long cross_a;
    long cross_b;
    long depth_key;
    unsigned long table_offset;
    unsigned long packed;
    unsigned long red;
    unsigned long green;
    unsigned long blue;
    const float *uv;
    unsigned long *workspace;

    source = (FtRendererBucketSourcePartial *)source_address;
    face_offset = 0;
    if (source->face_count_0c <= 0) {
        return;
    }

    coordinate_offset = 0;
    resource_offset = 0;
    remaining_faces = source->face_count_0c;
    vertices = (FtRendererVertexPartial *)vertex_table_address;

    do {
        face = (FtRendererFaceIndexRecordPartial *)(source->face_records_10 + face_offset);
        vertex0 = vertices + face->index0_04;
        vertex1 = vertices + face->index1_08;
        vertex2 = vertices + face->index2_0c;

        /* Back-face test on the screen coordinates (1/8 pixel). */
        x1 = vertex1->x_00 >> 3;
        y1 = vertex1->y_04 >> 3;
        cross_a = ((vertex0->y_04 >> 3) - y1) * ((vertex2->x_00 >> 3) - x1);
        cross_b = ((vertex2->y_04 >> 3) - y1) * ((vertex0->x_00 >> 3) - x1);

        if (cross_a <= cross_b &&
            vertex0->depth_08 > 0 && vertex1->depth_08 > 0 && vertex2->depth_08 > 0 &&
            source->resource_index_table_1c != 0) {
            ft_render_copy_resource_record_deep_by_index(&resource_record,
                *(long *)(source->resource_index_table_1c + resource_offset));

            if (resource_record.payload_21 != 0 &&
                *(long *)(resource_record.payload_21 + 4) == 1) {
                /* The copy may change the face records: read them again. */
                table_offset = g_render_resource_table_offset;
                face = (FtRendererFaceIndexRecordPartial *)(source->face_records_10 + face_offset);
                (&g_render_command_source)[table_offset + 0] = (unsigned long)(vertices + face->index0_04);
                (&g_render_command_source)[table_offset + 1] = (unsigned long)(vertices + face->index1_08);
                (&g_render_command_source)[table_offset + 2] = (unsigned long)(vertices + face->index2_0c);

                depth_key = ((vertices + face->index1_08)->depth_08 +
                             (vertices + face->index0_04)->depth_08 +
                             (vertices + face->index2_0c)->depth_08) >> 7;
                if ((depth_key & (long)0xFFFFFE00u) != 0) {
                    if (depth_key < 0) {
                        depth_key = 0;
                    } else {
                        depth_key = 1023;
                    }
                }

                node = (FtRendererBucketNodePartial *)
                    (g_FtObservedAbsoluteData_0051FEF0 + (g_render_resource_entry_count << 3));
                node->next_00 = g_render_shared_record_pointer_table[depth_key];
                ++g_render_resource_entry_count;
                node->source_dword_offset_04 = g_render_resource_table_offset;
                g_render_resource_table_offset += 4;
                g_render_shared_record_pointer_table[depth_key] = (FtAddress32)node;
                (&g_render_command_source_field3)[table_offset] = g_render_workspace_cursor_b;

                ft_render_copy_renderer_resource_descriptor_by_index(&descriptor,
                    *(long *)(resource_record.payload_21 + 8));

                /* One packed DWORD supplies the three color components. */
                packed = descriptor.pixels_or_color;
                red = (packed & 0x000000FFu) << 8;
                green = packed & 0x0000FF00u;
                blue = packed & 0xFFFF0000u;

                uv = (const float *)(source->float_values_14 + coordinate_offset);
                workspace = (unsigned long *)g_render_workspace_cursor_b;
                workspace[0] = blue;
                workspace[1] = 0;
                workspace[2] = (long)(uv[0] * descriptor.scale_x_04 * 256.0f) + red;
                workspace[3] = (long)(uv[1] * descriptor.scale_y_08 * 256.0f) + green;
                workspace[4] = (long)(uv[2] * descriptor.scale_x_04 * 256.0f) + red;
                workspace[5] = (long)(uv[3] * descriptor.scale_y_08 * 256.0f) + green;
                workspace[6] = (long)(uv[4] * descriptor.scale_x_04 * 256.0f) + red;
                workspace[7] = (long)(uv[5] * descriptor.scale_y_08 * 256.0f) + green;
                g_render_workspace_cursor_b += 32;
            }
            ft_render_release_copied_resource_record_allocations(&resource_record);
        }

        resource_offset += 4;
        coordinate_offset += 24;
        face_offset += 16;
    } while (--remaining_faces != 0);
}

/* Origine : 0x0045F4C0 InitializeRendererResourceWorkspace. */
void ft_render_initialize_renderer_resource_workspace(void)
{
    unsigned int index;

    g_render_shared_record_field0 = 0u;
    g_render_shared_record_field4 = 0u;
    for (index = 0; index < 1024u; ++index) {
        g_render_shared_record_pointer_table[index] = (FtAddress32)&g_render_shared_record_field0;
    }
    g_render_resource_table_offset = 0u;
    g_render_workspace_cursor_b = (FtAddress32)&g_render_workspace_b;
    g_render_workspace_cursor_a = (FtAddress32)&g_render_workspace_a;
    g_render_resource_entry_count = 0u;
}

/* Origine : 0x0045F510 SubmitRendererBucketLinks. */
void ft_render_submit_renderer_bucket_links(void)
{
    FtRendererDispatchCommand command;
    FtRendererBucketLink *link;
    FtAddress32 *bucket;
    int32_t output_offset;

    command.state_00 = (FtAddress32)&command.state_word;
    command.data_04 = (FtAddress32)&g_render_command_buffer;
    command.parameter_a = 0u;
    command.parameter_b = 0u;
    command.state_word = 0u;

    /* Walk the depth buckets from the farthest to the nearest. */
    output_offset = 0;
    bucket = g_render_shared_record_pointer_table_last;
    do {
        link = (FtRendererBucketLink *)*bucket;
        while (link->next_00 != 0u) {
            (&g_render_command_buffer)[output_offset + 0] =
                (&g_render_command_source)[link->source_dword_offset_04];
            (&g_render_command_buffer)[output_offset + 1] =
                (&g_render_command_source_field1)[link->source_dword_offset_04];
            (&g_render_command_buffer)[output_offset + 2] =
                (&g_render_command_source_field2)[link->source_dword_offset_04];
            (&g_render_command_buffer)[output_offset + 3] =
                (&g_render_command_source_field3)[link->source_dword_offset_04];
            output_offset += 4;
            link = (FtRendererBucketLink *)link->next_00;
        }
        --bucket;
    } while (bucket >= &g_render_shared_record_pointer_table[0]);

    (&g_render_command_buffer)[output_offset] = 0u;
    ++output_offset;
    if (output_offset <= 2) {
        return;
    }

    ft_render_software_renderer_dispatch18((uint32_t)&command);
}

/* Origine : 0x0045F5C0 InitializeRendererStateByOffset51FC20. */
void ft_render_initialize_spare_hash_table(void)
{
    ft_render_initialize_state_record_with128_byte_buffer(g_FtRendererStateByOffset51FC20);
}

/* Origine : 0x0051FD00 g_51FD00. */
FtPointerTableState g_render_empty_pointer_table;

/* Origine : 0x005203A0 g_FtRendererStateByOffset5203A0. */
FtPointerTableState g_render_unused_pointer_table;

/* ---- Allocation tables and resource payload variants, 0x0045F5D0..0x00460850. */

#include <stdlib.h>
extern void free(void *allocation);

/* Repeated views of external owner blocks; no storage is defined here. */
#define FT_RENDERER_RECORD_TABLE \
    ((FtRendererPointerTableView *)&g_FtRendererStateByOffset51FE30)

/* Origine : 0x0051FBC8 g_FtDefaultResourceLookupRecord. */
FtResourceLookupRecord g_render_default_resource_lookup_record;


/* Origine : 0x0045F5D0 AllocateMemoryIfNonzero. */
FtAddress32 ft_render_allocate_memory_if_nonzero(unsigned long size)
{
    if (size == 0) {
        return 0;
    }

    return (FtAddress32)malloc(size);
}


/* Origine : 0x0045F5F0 AllocatePointerTableMemory. */
FtAddress32 ft_render_allocate_pointer_table_memory(unsigned long size)
{
    long slot;
    long entry_offset;
    FtAddress32 *entry;

    if (size == 0) {
        return 0;
    }

    slot = (*(long *)&g_FtPointerTableFreeCursorByOffset51FC88.free_slot_hint);
    if (slot >= g_FtPointerTableFreeCursorByOffset51FC88.capacity) {
        ft_render_grow_pointer_table_capacity((&g_FtPointerTableFreeCursorByOffset51FC88));
        return ft_render_allocate_memory_if_nonzero(size);
    }

    if ((*(int32_t *)&g_FtPointerTableFreeCursorByOffset51FC88.scan_hint) < (*(long *)&g_FtPointerTableFreeCursorByOffset51FC88.free_slot_hint)) {
        (*(int32_t *)&g_FtPointerTableFreeCursorByOffset51FC88.scan_hint) = (*(long *)&g_FtPointerTableFreeCursorByOffset51FC88.free_slot_hint) - 1;
    }

    entry_offset = slot * 4;
    /* Keep the byte offset separate: array indexing changes MSVC's addressing. */
    *(FtAddress32 *)((unsigned char *)g_FtPointerTableFreeCursorByOffset51FC88.entries + entry_offset) =
        (FtAddress32)malloc(size);

    if (slot < g_FtPointerTableFreeCursorByOffset51FC88.capacity) {
        entry = (FtAddress32 *)((unsigned char *)g_FtPointerTableFreeCursorByOffset51FC88.entries + entry_offset);
        while (*entry != 0) {
            ++entry;
            ++slot;
            if (slot >= g_FtPointerTableFreeCursorByOffset51FC88.capacity) {
                break;
            }
        }
    }

    (*(long *)&g_FtPointerTableFreeCursorByOffset51FC88.free_slot_hint) = slot;
    return *(FtAddress32 *)((unsigned char *)g_FtPointerTableFreeCursorByOffset51FC88.entries + entry_offset);
}

/* Origine : 0x0045F690 GrowPointerTableCapacity. */
void ft_render_grow_pointer_table_capacity(FtPointerTableState *table)
{
    FtAddress32 *old_entries;
    long index;

    old_entries = table->entries;
    table->entries = (FtAddress32 *)malloc(
        (unsigned long)(table->capacity + 1000) * sizeof(FtAddress32));
    for (index = 0; index < table->capacity; ++index) {
        table->entries[index] = old_entries[index];
    }

    for (index = table->capacity; index < table->capacity + 1000; ++index) {
        table->entries[index] = 0;
    }

    table->capacity += 1000;
    free(old_entries);
}

/* Origine : 0x0045F720 ReleasePointerTableAllocation. */
void ft_render_release_pointer_table_allocation(FtAddress32 allocation)
{
    FtAddress32 *entry;
    long *capacity;
    long index;

    if (allocation == 0) {
        return;
    }

    index = 0;
    capacity = &g_FtPointerTableFreeCursorByOffset51FC88.capacity;
    if (*capacity <= index) {
        return;
    }

    entry = g_FtPointerTableFreeCursorByOffset51FC88.entries;
    while (*entry != allocation) {
        ++entry;
        ++index;
        if (index >= *capacity) {
            return;
        }
    }

    g_FtPointerTableFreeCursorByOffset51FC88.entries[index] = 0;
    free((void *)allocation);
    if (index < (*(long *)&g_FtPointerTableFreeCursorByOffset51FC88.free_slot_hint)) {
        (*(long *)&g_FtPointerTableFreeCursorByOffset51FC88.free_slot_hint) = index;
    }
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
    (&g_FtResourceLookupStateByOffset520360)->free_slot_hint = 1;
    g_render_default_resource_lookup_record.extra_word = 0;
}

/* Origine : 0x0045F7C0 GetResourceLookupRecordByIndex. */
void ft_render_get_resource_lookup_record_by_index(
    FtResourceLookupRecord *destination,
    long index)
{
    const FtStoredResourceLookupRecord *source;

    if (index < g_FtResourceLookupStateByOffset520360.capacity && index > 0) {
        source = (const FtStoredResourceLookupRecord *)
            g_FtResourceLookupStateByOffset520360.entries[index];
        if (source == 0) {
            *destination = g_render_default_resource_lookup_record;
            return;
        }

        ft_render_load_resource_lookup_record(destination, source);
        return;
    }

    *destination = g_render_default_resource_lookup_record;
}

/* Origine : 0x0045F820 FindNextOccupiedResourceLookupSlot. */
long ft_render_find_next_occupied_resource_lookup_slot(long current_index)
{
    return ft_render_find_next_occupied_pointer_table_slot(
        current_index,
        (&g_FtResourceLookupStateByOffset520360));
}

/* Origine : 0x0045F840 FindNextOccupiedRendererStateSlot. */
long ft_render_find_next_occupied_renderer_state_slot(long current_index)
{
    return ft_render_find_next_occupied_pointer_table_slot(
        current_index,
        (&g_FtRendererStateByOffset51FE30));
}

/* Origine : 0x0045F860 FindNextOccupiedResourceRecordSlot. */
long ft_render_find_next_occupied_resource_record_slot(long current_index)
{
    return ft_render_find_next_occupied_pointer_table_slot(
        current_index,
        (&g_FtResourceRecordStateByOffset5203B8));
}

/* Origine : 0x0045F880 FindNextOccupiedRendererResourceSlot. */
long ft_render_find_next_occupied_renderer_resource_slot(long current_index)
{
    return ft_render_find_next_occupied_pointer_table_slot(
        current_index,
        (&g_render_resource_next_slot));
}


/* Origine : 0x0045F8A0 FindNextOccupiedPointerTableSlot. */
long ft_render_find_next_occupied_pointer_table_slot(
    long current_index,
    const FtPointerTableState *table)
{
    FtAddress32 *entry;

    if (current_index >= table->capacity) {
        return -1;
    }
    if (current_index < 0) {
        return -1;
    }

    /* Shared exhausted exit. Tested early returns also regress exact neighbors. */
    ++current_index;
    if (current_index >= table->capacity) {
        goto exhausted;
    }

    entry = &table->entries[current_index];
    while (*entry == 0) {
        ++entry;
        ++current_index;
        if (current_index >= table->capacity) {
            goto exhausted;
        }
    }

    return current_index;

exhausted:
    return -1;
}


/* Origine : 0x0045F8E0 UpdateResourceLookupRecordSlot. */
/*
 * Parameters:
 *   record: lookup fields to store; NULL releases the selected slot.
 *   index: zero selects a free slot for a non-NULL record, otherwise an
 *          explicit slot index, strictly between zero and capacity.
 * Returns: the stored slot index, or zero for deletion or an invalid index.
 */
long ft_render_update_resource_lookup_record_slot(
    const FtResourceLookupRecord *record,
    long index)
{
    long next_index;
    long entry_offset;
    FtAddress32 *entry;

    /* Keep the null-first nesting: a combined retry condition changes MSVC's
     * branch layout and repeats the record test after table growth. */
    for (;;) {
        if (record == 0) {
            if (index > 0 && index < g_FtResourceLookupStateByOffset520360.capacity) {
                ft_render_free_memory_if_nonzero(g_FtResourceLookupStateByOffset520360.entries[index]);
                g_FtResourceLookupStateByOffset520360.entries[index] = 0;
                if (index < (long)g_FtResourceLookupStateByOffset520360.free_slot_hint) {
                    g_FtResourceLookupStateByOffset520360.free_slot_hint = (unsigned long)index;
                }
            }
            return 0;
        } else {
            if (index == 0) {
                if ((long)g_FtResourceLookupStateByOffset520360.free_slot_hint >= g_FtResourceLookupStateByOffset520360.capacity) {
                    ft_render_grow_pointer_table_capacity(&g_FtResourceLookupStateByOffset520360);
                    continue;
                }

                index = (long)g_FtResourceLookupStateByOffset520360.free_slot_hint;
                next_index = index + 1;
                if (next_index < g_FtResourceLookupStateByOffset520360.capacity) {
                    entry = &g_FtResourceLookupStateByOffset520360.entries[next_index];
                    while (*entry != 0) {
                        ++entry;
                        ++next_index;
                        if (next_index >= g_FtResourceLookupStateByOffset520360.capacity) {
                            break;
                        }
                    }
                }
                g_FtResourceLookupStateByOffset520360.free_slot_hint = (unsigned long)next_index;
            } else {
                if (index < 0 || index >= g_FtResourceLookupStateByOffset520360.capacity) {
                    return 0;
                }
            }

            /* Separate byte offset preserves the original SIB operands. */
            entry_offset = index * (long)sizeof(FtAddress32);
            entry = (FtAddress32 *)((unsigned char *)g_FtResourceLookupStateByOffset520360.entries +
                                   entry_offset);
            if (*entry == 0) {
                *entry = ft_render_allocate_memory_if_nonzero(
                    (unsigned long)sizeof(FtStoredResourceLookupRecord));
            }
            ft_render_store_resource_lookup_record(
                (FtStoredResourceLookupRecord *)
                    *(FtAddress32 *)((unsigned char *)g_FtResourceLookupStateByOffset520360.entries +
                                    entry_offset),
                record);
            return index;
        }
    }
}

/* Origine : 0x0045F9E0 FreeMemoryIfNonzero. */
void ft_render_free_memory_if_nonzero(FtAddress32 allocation)
{
    if (allocation != 0) {
        free((void *)allocation);
    }
}

/* Origine : 0x0045FA00 StoreResourceLookupRecord. */
void ft_render_store_resource_lookup_record(
    FtStoredResourceLookupRecord *destination,
    const FtResourceLookupRecord *source)
{
    destination->lookup.position = source->position;
    destination->lookup.secondary = source->secondary;
    destination->lookup.resource_index = source->resource_index;
    destination->lookup.extra_word = source->extra_word;
}

/* Origine : 0x0045FA40 LoadResourceLookupRecord. */
void ft_render_load_resource_lookup_record(
    FtResourceLookupRecord *destination,
    const FtStoredResourceLookupRecord *source)
{
    destination->position = source->lookup.position;
    destination->secondary = source->lookup.secondary;
    destination->resource_index = source->lookup.resource_index;
    destination->extra_word = source->lookup.extra_word;
}

/* Origine : 0x0045FA80 ClearResourceLookupSlotSelectedByFlag. */
void ft_render_clear_resource_lookup_slot_selected_by_flag(long select_free_slot)
{
    /* Shared scan/growth cleanup preserves the unit context; structured trials
     * regress the exact variant dispatcher and linked-allocation copy. */
    long index;
    long scan_index;
    long copy_index;
    long clear_index;
    FtAddress32 *scan_entry;
    FtAddress32 new_entries_address;
    FtAddress32 *new_entries;
    FtAddress32 allocation;

    index = select_free_slot;
    if (index != 0) {
        index = (*(long *)&g_FtResourceLookupStateByOffset520360.scan_hint);
        scan_index = index;
        if (index < g_FtResourceLookupStateByOffset520360.capacity) {
            scan_entry = &g_FtResourceLookupStateByOffset520360.entries[index];
scan_next_entry:
            if (*scan_entry == 0) {
                (*(long *)&g_FtResourceLookupStateByOffset520360.scan_hint) = scan_index;
                goto scan_complete;
            }
            ++scan_entry;
            ++scan_index;
            if (scan_index < g_FtResourceLookupStateByOffset520360.capacity) goto scan_next_entry;
        }
scan_complete:
        if (scan_index != g_FtResourceLookupStateByOffset520360.capacity) goto release_slot;
        {
            /* Initialize before allocation: MSVC 4.2 then clears EDI before
             * forming the allocation size, matching the original scheduling. */
            copy_index = 0;
            new_entries_address = ft_render_allocate_memory_if_nonzero((unsigned long)(g_FtResourceLookupStateByOffset520360.capacity + 1000) * (unsigned long)sizeof(FtAddress32));
            new_entries = (FtAddress32 *)new_entries_address;
            if (g_FtResourceLookupStateByOffset520360.capacity > 0) {
copy_next_entry:
                new_entries[copy_index] = g_FtResourceLookupStateByOffset520360.entries[copy_index];
                ++copy_index;
                if (copy_index < g_FtResourceLookupStateByOffset520360.capacity) goto copy_next_entry;
            }
copy_complete:
            clear_index = g_FtResourceLookupStateByOffset520360.capacity;
            while (clear_index < g_FtResourceLookupStateByOffset520360.capacity + 1000) {
                new_entries[clear_index] = 0;
                ++clear_index;
            }
            scan_index = g_FtResourceLookupStateByOffset520360.capacity;
            g_FtResourceLookupStateByOffset520360.capacity += 1000;
            (*(long *)&g_FtResourceLookupStateByOffset520360.scan_hint) = scan_index;
        }
    }
release_slot:
    allocation = g_FtResourceLookupStateByOffset520360.entries[index];
    if (allocation != 0) ft_render_free_memory_if_nonzero(allocation);
    g_FtResourceLookupStateByOffset520360.entries[index] = 0;
}

/* Origine : 0x0045FB80 InitializeRendererStateByOffset51FE30. */
void ft_render_reserve_builtin_resource_record_slots(void)
{
    (*(int32_t *)&g_FtRendererStateByOffset51FE30.free_slot_hint) = 8;
}

/* Origine : 0x0045FB90 InitializeResourceRecordVariant1. */
void ft_render_initialize_resource_record_variant1(unsigned long *record)
{
    /* Constant locals preserve the following exact initializers in MSVC 4.2.
     * Replacing them with direct zeros regresses FE30 and the chain copy. */
    unsigned long *target;
    unsigned long zero;
    FtResourceRecordVariant1Payload *payload;
    unsigned long alias;

    target = record;
    zero = 0;
    target[0] = zero;
    ((float *)target)[1] = 1.0f;
    target[13] = 1;
    ((float *)target)[2] = 0.0f;

    payload = (FtResourceRecordVariant1Payload *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtResourceRecordVariant1Payload));
    payload->fields_00_to_20[0] = zero;
    payload->fields_00_to_20[1] = zero;
    payload->fields_00_to_20[2] = zero;
    payload->fields_00_to_20[3] = zero;
    payload->fields_00_to_20[4] = zero;
    payload->fields_00_to_20[5] = zero;
    payload->fields_00_to_20[6] = zero;
    payload->fields_00_to_20[7] = zero;
    payload->fields_00_to_20[8] = zero;

    alias = target[0];
    target[14] = (unsigned long)payload;
    target[3] = alias;
    target[4] = target[14];
    payload = (FtResourceRecordVariant1Payload *)target[14];
    target[5] = payload->fields_00_to_20[1];
    payload = (FtResourceRecordVariant1Payload *)target[14];
    target[6] = payload->fields_00_to_20[2];
    payload = (FtResourceRecordVariant1Payload *)target[14];
    target[7] = payload->fields_00_to_20[4];
    payload = (FtResourceRecordVariant1Payload *)target[14];
    target[8] = payload->fields_00_to_20[5];
    payload = (FtResourceRecordVariant1Payload *)target[14];
    target[9] = payload->fields_00_to_20[6];
    payload = (FtResourceRecordVariant1Payload *)target[14];
    target[10] = payload->fields_00_to_20[7];
}

/* Origine : 0x0045FC20 InitializeResourceRecordVariant2. */
void ft_render_initialize_resource_record_variant2(unsigned long *record)
{
    unsigned long *target;
    unsigned long zero;
    FtResourceRecordVariant2Payload *payload;
    long fixed_dimension;
    double angle;

    target = record;
    zero = 0;
    target[0] = zero;
    ((float *)target)[1] = 1.0f;
    target[13] = 2;
    ((float *)target)[2] = 0.0f;

    payload = (FtResourceRecordVariant2Payload *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtResourceRecordVariant2Payload));
    payload->horizontal_angle_00 = 45.0;
    payload->vertical_angle_04 = 45.0;
    payload->center_x = 320.0f;
    payload->center_y = 240.0f;
    payload->width_14 = 640;
    payload->height_18 = 480;
    payload->zeroed_words[0] = zero;
    payload->zeroed_words[1] = zero;
    payload->zeroed_words[2] = zero;
    payload->allocation_chain_38 = zero;
    target[14] = (unsigned long)payload;

    /* Degrees to radians in separate steps: MSVC 4.2 keeps the three
     * multiplications (2.0f, 3.141596, 1/360) and their constants. */
    fixed_dimension = payload->height_18 << 8;
    angle = payload->vertical_angle_04 * 2.0f;
    angle = angle * 3.141596;
    angle = angle / 360.0;
    payload->vertical_projection_scale_28 =
        (float)((double)fixed_dimension / (tan(angle) * 2.0));

    fixed_dimension = payload->width_14 << 8;
    angle = payload->horizontal_angle_00 * 2.0f;
    angle = angle * 3.141596;
    angle = angle / 360.0;
    payload->horizontal_projection_scale_2c =
        (float)((double)fixed_dimension / (tan(angle) * 2.0));

    payload->half_width_fixed_30 = (payload->width_14 << 8) / 2;
    payload->half_height_fixed_34 = (payload->height_18 << 8) / 2;
    target[3] = target[0];
    target[4] = target[14];
}

/* Origine : 0x0045FD10 InitializeResourceRecordVariant3. */
void ft_render_initialize_resource_record_variant3(unsigned long *record)
{
    unsigned long *target;
    FtResourceRecordVariant3Payload *payload;
    unsigned long scale;
    unsigned long alias;

    target = record;
    ((float *)target)[1] = 1.0f;
    ((float *)target)[2] = 0.0f;
    target[13] = 3;
    target[0] = 0;

    payload = (FtResourceRecordVariant3Payload *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtResourceRecordVariant3Payload));
    scale = 256;
    payload->header_word = 0;
    payload->fields_04_to_0c[0] = scale;
    payload->fields_04_to_0c[1] = scale;
    payload->fields_04_to_0c[2] = scale;
    payload->unused_10 = 0;
    payload->intensity = 100.0f;
    payload->allocation_chain = 0;

    alias = target[0];
    target[14] = (unsigned long)payload;
    target[3] = alias;
    target[4] = target[14];
}

/* Origine : 0x0045FD80 InitializeResourceRecordVariant4. */
void ft_render_initialize_resource_record_variant4(unsigned long *record)
{
    unsigned long *target;
    unsigned long zero;
    FtResourceRecordVariant4Payload *payload;
    unsigned long alias;

    target = record;
    zero = 0;
    target[0] = zero;
    ((float *)target)[1] = 1.0f;
    target[13] = 4;
    ((float *)target)[2] = 0.0f;

    payload = (FtResourceRecordVariant4Payload *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtResourceRecordVariant4Payload));
    payload->fields_00_to_20[0] = zero;
    payload->fields_00_to_20[1] = zero;
    payload->fields_00_to_20[2] = zero;
    payload->fields_00_to_20[3] = zero;
    payload->fields_00_to_20[4] = zero;
    payload->fields_00_to_20[5] = zero;
    payload->fields_00_to_20[6] = zero;
    payload->fields_00_to_20[7] = zero;
    payload->fields_00_to_20[8] = zero;
    payload->flag_24 = (unsigned char)zero;
    payload->word_after_flag = zero;
    payload->allocation_chain_29 = zero;

    alias = target[0];
    target[14] = (unsigned long)payload;
    target[3] = alias;
    target[4] = target[14];
}

/* Origine : 0x0045FDE0 InitializeResourceRecordVariant5. */
void ft_render_initialize_resource_record_variant5(unsigned long *record)
{
    unsigned long *target;
    unsigned long zero;
    unsigned long *payload;
    unsigned long alias;

    target = record;
    zero = 0;
    target[0] = zero;
    ((float *)target)[1] = 1.0f;
    target[13] = 5;
    ((float *)target)[2] = 0.0f;

    payload = (unsigned long *)ft_render_allocate_memory_if_nonzero(20);
    payload[0] = zero;
    payload[1] = zero;
    payload[2] = zero;
    payload[3] = zero;
    payload[4] = zero;

    alias = target[0];
    target[14] = (unsigned long)payload;
    target[3] = alias;
    target[4] = target[14];
    payload = (unsigned long *)target[14];
    target[5] = payload[4];
}

/* Origine : 0x0045FE30 InitializeSizedResourceRecordVariant1. */
void ft_render_initialize_sized_resource_record_variant1(
    unsigned long *record,
    long count)
{
    unsigned long *target;
    long zero;
    FtResourceRecordVariant1SizedPayload *payload;
    FtResourceRecordVariant1SizedEntry *entry;
    unsigned long *values;
    long index;
    unsigned long alias;

    target = record;
    target[0] = (zero = 0);
    ((float *)target)[1] = 1.0f;
    target[13] = 1;
    ((float *)target)[2] = 0.0f;

    payload = (FtResourceRecordVariant1SizedPayload *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtResourceRecordVariant1SizedPayload));
    payload->entry_count_00 = count;
    payload->entries_04_stride_0c =
        ft_render_allocate_memory_if_nonzero((unsigned long)count * 0x0cu);
    payload->transient_08 =
        ft_render_allocate_memory_if_nonzero((unsigned long)payload->entry_count_00 * 8);
    payload->group_count_0c = count;
    payload->compact_groups_10 =
        ft_render_allocate_memory_if_nonzero((unsigned long)count * 16);
    payload->group_pairs_14 =
        ft_render_allocate_memory_if_nonzero((unsigned long)payload->group_count_0c * 16);
    payload->transient_18 =
        ft_render_allocate_memory_if_nonzero((unsigned long)payload->group_count_0c * 8);
    payload->group_values_1c =
        ft_render_allocate_memory_if_nonzero((unsigned long)payload->group_count_0c * 4);
    payload->allocation_chain_20 = zero;

    entry = (FtResourceRecordVariant1SizedEntry *)
        payload->compact_groups_10;
    while (zero < payload->group_count_0c) {
        entry->kind = 3;
        entry->fields_04_to_0c[0] = 0;
        entry->fields_04_to_0c[1] = 0;
        entry->fields_04_to_0c[2] = 0;
        ++entry;
        ++zero;
    }

    values = (unsigned long *)payload->group_values_1c;
    index = 0;
    while (index < payload->group_count_0c) {
        *values = 0;
        ++values;
        ++index;
    }

    alias = target[0];
    target[14] = (unsigned long)payload;
    target[3] = alias;
    target[4] = target[14];
    payload = (FtResourceRecordVariant1SizedPayload *)target[14];
    target[5] = payload->entries_04_stride_0c;
    payload = (FtResourceRecordVariant1SizedPayload *)target[14];
    target[6] = payload->transient_08;
    payload = (FtResourceRecordVariant1SizedPayload *)target[14];
    target[7] = payload->compact_groups_10;
    payload = (FtResourceRecordVariant1SizedPayload *)target[14];
    target[8] = payload->group_pairs_14;
    payload = (FtResourceRecordVariant1SizedPayload *)target[14];
    target[9] = payload->transient_18;
    payload = (FtResourceRecordVariant1SizedPayload *)target[14];
    target[10] = payload->group_values_1c;
}

/* Origine : 0x0045FF60 InitializeResourceRecordByVariant. */
void ft_render_initialize_resource_record_by_variant(
    FtResourceRecordPayloadOwners *record,
    long variant)
{
    FtResourceRecordPayloadOwners *source;
    long payload_count;
    FtAddress32 *payload_out;

    if (variant > 7 && g_FtRendererStateByOffset51FE30.capacity <= variant) {
        variant = 0;
    }
    if (variant < 0) {
        variant = 0;
    }

    if (variant >= 0 && variant <= 7) {
        switch (variant) {
        case 0:
            ft_render_initialize_resource_record_variant1((unsigned long *)record);
            return;
        case 1:
            ft_render_initialize_resource_record_variant2((unsigned long *)record);
            return;
        case 2:
            ft_render_initialize_resource_record_variant3((unsigned long *)record);
            return;
        case 3:
            ft_render_initialize_resource_record_variant4((unsigned long *)record);
            return;
        case 4:
            ft_render_initialize_resource_record_variant5((unsigned long *)record);
            return;
        case 5:
            ft_render_initialize_sized_resource_record_variant1((unsigned long *)record, 100);
            return;
        case 6:
            ft_render_initialize_sized_resource_record_variant1((unsigned long *)record, 10000);
            return;
        case 7:
            ft_render_initialize_sized_resource_record_variant1((unsigned long *)record, 100000);
            return;
        default:
            return;
        }
    } else {

        source = (FtResourceRecordPayloadOwners *)
            ((FtAddress32 *)(*(FtAddress32 *)&g_FtRendererStateByOffset51FE30.entries))[variant];
        *record = *source;
        ft_render_duplicate_string_allocation(
            (const char *)source->name_00,
            (char **)&record->name_00);
        payload_count = 1;
        record->fields_04_to_30[2] = record->name_00;

        if (source->variant_34 == 1) {
            ft_render_copy_sized_resource_record_variant1_payload_deep(
                (const void *)source->payload_38,
                (FtResourceRecordVariant1SizedPayload **)&record->payload_38);
            payload_out = &record->payload_38;
            /* Reload the owner after each output store, as in the original. */
            record->fields_04_to_30[3] = *payload_out;
            record->fields_04_to_30[4] = ((unsigned long *)*payload_out)[1];
            record->fields_04_to_30[5] = ((unsigned long *)*payload_out)[2];
            record->fields_04_to_30[6] = ((unsigned long *)*payload_out)[4];
            record->fields_04_to_30[7] = ((unsigned long *)*payload_out)[5];
            record->fields_04_to_30[8] = ((unsigned long *)*payload_out)[6];
            record->fields_04_to_30[9] = ((unsigned long *)*payload_out)[7];
            payload_count = 8;
        }
        if (source->variant_34 == 2) {
            ft_render_copy_resource_record_variant2_payload_deep(
                (const void *)source->payload_38,
                (FtAddress32 *)&record->payload_38);
            /* Postincrement keeps the original increment inside call setup. */
            ((unsigned long *)record)[payload_count++ + 3] = record->payload_38;
        }
        if (source->variant_34 == 3) {
            ft_render_copy_nine_dword_resource_record_deep(
                (const void *)source->payload_38,
                (FtNineDwordResourceRecord **)&source->payload_38);
            /* Postincrement keeps the original increment inside call setup. */
            ((unsigned long *)record)[payload_count++ + 3] = record->payload_38;
        }
        if (source->variant_34 == 4) {
            ft_render_copy_resource_record_variant4_payload_deep(
                (const void *)source->payload_38,
                (FtResourceRecordVariant4Payload **)&record->payload_38);
            ((unsigned long *)record)[payload_count + 3] = record->payload_38;
        }
    }
}

/* Origine : 0x00460130 ReleaseResourceRecordPayloadAllocations. */
void ft_render_release_resource_record_payload_allocations(
    FtResourceRecordPayloadAllocationView *record)
{
    FtAddress32 *allocation;
    long remaining;

    ft_render_free_memory_if_nonzero(record->common_allocation_0c);
    ft_render_free_memory_if_nonzero(record->common_allocation_10);

    switch (record->variant) {
    case 1:
        allocation = record->variant_allocations_14_to_28;
        remaining = 6;
        do {
            ft_render_free_memory_if_nonzero(*allocation);
            ++allocation;
        } while (--remaining != 0);
        return;

    case 5:
        ft_render_free_memory_if_nonzero(record->variant_allocations_14_to_28[0]);
        return;
    }
}

/* Origine : 0x00460190 ReleaseResourceRecordAllocationsByVariant. */
void ft_render_release_resource_record_allocations_by_variant(
    FtResourceRecordReleaseState *record)
{
    ft_render_free_memory_if_nonzero(record->common_allocation_00);

    switch (record->variant) {
    case 1:
        ft_render_free_memory_if_nonzero(
            ((FtAddress32 *)record->payload)[1]);
        ft_render_free_memory_if_nonzero(
            ((FtAddress32 *)record->payload)[2]);
        ft_render_free_memory_if_nonzero(
            ((FtAddress32 *)record->payload)[4]);
        ft_render_free_memory_if_nonzero(
            ((FtAddress32 *)record->payload)[5]);
        ft_render_free_memory_if_nonzero(
            ((FtAddress32 *)record->payload)[6]);
        ft_render_free_memory_if_nonzero(
            ((FtAddress32 *)record->payload)[7]);
        ft_render_free_memory_if_nonzero(record->payload);
        return;

    case 2:
        ft_render_free_memory_if_nonzero(record->payload);
        return;

    case 3:
        ft_render_free_memory_if_nonzero(record->payload);
        return;

    case 4:
        ft_render_free_memory_if_nonzero(record->payload);
        return;

    case 5:
        ft_render_free_memory_if_nonzero(
            ((FtAddress32 *)record->payload)[3]);
        ft_render_free_memory_if_nonzero(record->payload);
        return;
    }
}

/* Origine : 0x00460280 StoreRendererResourceRecord. */
long ft_render_store_renderer_resource_record(
    FtAddress32 source_address,
    long slot)
{
    FtRendererResourceRecord *target;
    FtAddress32 *scan;
    long next_slot;

    for (;;) {
        if (source_address == 0) {
            if (slot > 7 &&
                slot < FT_RENDERER_RECORD_TABLE->capacity_08) {
                target = (FtRendererResourceRecord *)
                    ((FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c)[slot];
                if (target != 0) {
                    ft_render_release_resource_record_allocations_by_variant((FtResourceRecordReleaseState *)target);
                }
                ft_render_free_memory_if_nonzero(((FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c)[slot]);
                ((FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c)[slot] = 0;
                if (slot < FT_RENDERER_RECORD_TABLE->cursor_00) {
                    FT_RENDERER_RECORD_TABLE->cursor_00 = slot;
                }
            }
            return 0;
        }
        /* Automatic selection bypasses the explicit-index range check. */
        if (slot == 0) {
            if (FT_RENDERER_RECORD_TABLE->cursor_00 >= FT_RENDERER_RECORD_TABLE->capacity_08) {
                ft_render_grow_pointer_table_capacity(&g_FtRendererStateByOffset51FE30);
                slot = 0;
                continue;
            }
            slot = FT_RENDERER_RECORD_TABLE->cursor_00;
            next_slot = slot + 1;
            if (next_slot < FT_RENDERER_RECORD_TABLE->capacity_08) {
                scan = (FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c + next_slot;
                while (*scan != 0) {
                    ++scan;
                    ++next_slot;
                    if (next_slot >= FT_RENDERER_RECORD_TABLE->capacity_08) {
                        break;
                    }
                }
            }
            FT_RENDERER_RECORD_TABLE->cursor_00 = next_slot;
        } else if (slot < 0 || slot >= FT_RENDERER_RECORD_TABLE->capacity_08) {
            return 0;
        }
        break;
    }
    target = (FtRendererResourceRecord *)
        ((FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c)[slot];
    if (target != 0) {
        ft_render_release_resource_record_allocations_by_variant((FtResourceRecordReleaseState *)target);
    }

    if (((FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c)[slot] == 0) {
        ((FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c)[slot] = ft_render_allocate_memory_if_nonzero(
            sizeof(FtRendererResourceRecord));
    }

    target = (FtRendererResourceRecord *)
        ((FtAddress32 *)FT_RENDERER_RECORD_TABLE->entries_0c)[slot];
    *target = *((const FtRendererResourceRecord *)source_address);
    ft_render_duplicate_string_allocation(
        (const char *)((const FtRendererResourceRecord *)source_address)->name_00,
        (char **)&target->name_00);

    if (target->variant_34 == 1) {
        ft_render_copy_sized_resource_record_variant1_payload_deep(
            (const void *)((const FtRendererResourceRecord *)source_address)->payload_38,
            (FtResourceRecordVariant1SizedPayload **)&target->payload_38);
    }
    if (target->variant_34 == 2) {
        ft_render_copy_resource_record_variant2_payload_deep(
            (const void *)((const FtRendererResourceRecord *)source_address)->payload_38,
            (FtAddress32 *)&target->payload_38);
    }
    if (target->variant_34 == 3) {
        ft_render_copy_nine_dword_resource_record_deep(
            (const void *)((const FtRendererResourceRecord *)source_address)->payload_38,
            (FtNineDwordResourceRecord **)&target->payload_38);
    }
    if (target->variant_34 == 4) {
        ft_render_copy_resource_record_variant4_payload_deep(
            (const void *)((const FtRendererResourceRecord *)source_address)->payload_38,
            (FtResourceRecordVariant4Payload **)&target->payload_38);
    }
    return slot;
}

/* Origine : 0x00460430 CopyResourceRecordVariant2PayloadDeep. */
void ft_render_copy_resource_record_variant2_payload_deep(
    const FtResourceRecordVariant2Payload *source,
    FtAddress32 *copy_out)
{
    FtResourceRecordVariant2Payload *copy;
    long fixed_dimension;
    double angle;

    if (source != 0) {
        *copy_out = ft_render_allocate_memory_if_nonzero(
            sizeof(FtResourceRecordVariant2Payload));
        *(FtResourceRecordVariant2Payload *)*copy_out = *source;
        copy = (FtResourceRecordVariant2Payload *)*copy_out;

        fixed_dimension = copy->height_18 << 8;
        angle = copy->vertical_angle_04 * 2.0f;
        angle = angle * 3.141596;
        angle = angle / 360.0;
        copy->vertical_projection_scale_28 =
            (float)((double)fixed_dimension / (tan(angle) * 2.0));

        fixed_dimension = copy->width_14 << 8;
        angle = copy->horizontal_angle_00 * 2.0f;
        angle = angle * 3.141596;
        angle = angle / 360.0;
        copy->horizontal_projection_scale_2c =
            (float)((double)fixed_dimension / (tan(angle) * 2.0));

        copy->half_width_fixed_30 = (copy->width_14 << 8) / 2;
        copy->half_height_fixed_34 = (copy->height_18 << 8) / 2;
        ft_render_copy_linked_sized_allocations(
            source->allocation_chain_38,
            &((FtResourceRecordVariant2Payload *)*copy_out)
                 ->allocation_chain_38);
    } else {
        *copy_out = 0;
    }
}

/* Origine : 0x00460510 CopyNineDwordResourceRecordDeep. */
void ft_render_copy_nine_dword_resource_record_deep(
    const FtNineDwordResourceRecord *source,
    FtNineDwordResourceRecord **copy_out)
{
    FtNineDwordResourceRecord *copy;

    if (source != 0) {
        copy = (FtNineDwordResourceRecord *)
            ft_render_allocate_memory_if_nonzero(sizeof(FtNineDwordResourceRecord));
        *copy_out = copy;
        *copy = *source;
        ft_render_copy_linked_sized_allocations(
            source->allocation_chain,
            &(*copy_out)->allocation_chain);
    } else {
        *copy_out = 0;
    }
}

/* Origine : 0x00460560 CopyResourceRecordVariant4PayloadDeep. */
void ft_render_copy_resource_record_variant4_payload_deep(
    const FtResourceRecordVariant4Payload *source,
    FtResourceRecordVariant4Payload **copy_out)
{
    FtResourceRecordVariant4Payload *copy;

    if (source != 0) {
        copy = (FtResourceRecordVariant4Payload *)
            ft_render_allocate_memory_if_nonzero(sizeof(FtResourceRecordVariant4Payload));
        *copy_out = copy;
        *copy = *source;
        ft_render_copy_linked_sized_allocations(
            source->allocation_chain_29,
            &(*copy_out)->allocation_chain_29);
    } else {
        *copy_out = 0;
    }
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

    *copy_out = (char *)ft_render_allocate_memory_if_nonzero((unsigned long)length);
    copy = *copy_out;

    for (index = 0; index < length; ++index) {
        copy[index] = source[index];
    }
}

/* Origine : 0x00460600 CopySizedResourceRecordVariant1PayloadDeep. */
/*
 * Deep-copy the sized variant-1 payload and its allocation chain. Rebuild the
 * entry, compact-group, pair and value arrays; clear both transient pointers.
 * A missing value array still receives a newly allocated, zeroed copy.
 * Parameters: source may be null; copy_out receives the allocated copy or null.
 * Returns: nothing. Allocation failures are unchecked, as in the original.
 */
void ft_render_copy_sized_resource_record_variant1_payload_deep(
    const FtResourceRecordVariant1SizedPayload *source,
    FtResourceRecordVariant1SizedPayload **copy_out)
{
    long byte_offset;
    long group_count;
    long expanded_count;
    long remaining;
    long index;

    if (source != 0) {
        *copy_out = (FtResourceRecordVariant1SizedPayload *)
            ft_render_allocate_memory_if_nonzero(
                sizeof(FtResourceRecordVariant1SizedPayload));
        **copy_out = *source;

        remaining = source->entry_count_00;
        if (source->entries_04_stride_0c != 0) {
            (*copy_out)->entries_04_stride_0c = ft_render_allocate_memory_if_nonzero(
                (unsigned long)remaining * sizeof(FtThreeDwordEntry));
            if (remaining > 0) {
                byte_offset = 0;
                do {
                    FtThreeDwordEntry *source_entry = (FtThreeDwordEntry *)((unsigned char *)
                        source->entries_04_stride_0c + byte_offset);
                    FtThreeDwordEntry *copy_entry = (FtThreeDwordEntry *)((unsigned char *)
                        (*copy_out)->entries_04_stride_0c +
                        byte_offset);
                    /* La copie du record de 12 octets garde les registres ASM. */
                    *copy_entry = *source_entry;
                    byte_offset += 12;
                } while (--remaining != 0);
            }
        }

        if (source->transient_08 != 0) {
            (*copy_out)->transient_08 = 0;
        }

        group_count = source->group_count_0c;
        /* Reuse the finished entry offset for the compact-table address.
         * MSVC 4.2 then saves group_count before loading that address. */
        byte_offset = (long)source->compact_groups_10;
        if (byte_offset != 0) {
            expanded_count = 0;
            if (group_count > 0) {
                remaining = group_count;
                do {
                    expanded_count += (long)((unsigned long *)
                        byte_offset)[expanded_count];
                    ++expanded_count;
                } while (--remaining != 0);
            }

            (*copy_out)->compact_groups_10 = ft_render_allocate_memory_if_nonzero(
                (unsigned long)expanded_count * sizeof(unsigned long));
            if (expanded_count > 0) {
                byte_offset = 0;
                index = expanded_count;
                do {
                    *(unsigned long *)((unsigned char *)
                        (*copy_out)->compact_groups_10 + byte_offset) =
                        *(unsigned long *)((unsigned char *)
                            source->compact_groups_10 + byte_offset);
                    byte_offset += 4;
                } while (--index != 0);
            }

            if (source->group_pairs_14 != 0) {
                (*copy_out)->group_pairs_14 = ft_render_allocate_memory_if_nonzero(
                    (unsigned long)(expanded_count - source->group_count_0c) *
                    sizeof(FtTwoDwordEntry));
                index = 0;
                byte_offset = 0;
                if (expanded_count - source->group_count_0c > 0) {
                    do {
                        /* Integer byte addresses keep the second store before
                         * the next bound calculation under MSVC 4.2. */
                        *(unsigned long *)((*copy_out)->group_pairs_14 +
                            byte_offset) =
                            *(unsigned long *)(source->group_pairs_14 +
                                byte_offset);
                        byte_offset += 8;
                        ++index;
                        *(unsigned long *)((*copy_out)->group_pairs_14 +
                            byte_offset - 4) =
                            *(unsigned long *)(source->group_pairs_14 +
                                byte_offset - 4);
                    } while (index <
                             expanded_count - source->group_count_0c);
                }
            }
        }

        if (source->transient_18 != 0) {
            (*copy_out)->transient_18 = 0;
        }

        if (source->group_values_1c != 0) {
            (*copy_out)->group_values_1c = ft_render_allocate_memory_if_nonzero(
                (unsigned long)group_count * sizeof(unsigned long));
            if (group_count > 0) {
                byte_offset = 0;
                remaining = group_count;
                do {
                    *(unsigned long *)((unsigned char *)
                        (*copy_out)->group_values_1c + byte_offset) =
                        *(unsigned long *)((unsigned char *)
                            source->group_values_1c + byte_offset);
                    byte_offset += 4;
                } while (--remaining != 0);
            }
        } else {
            (*copy_out)->group_values_1c = ft_render_allocate_memory_if_nonzero(
                (unsigned long)group_count * sizeof(unsigned long));
            if (group_count > 0) {
                /* The finished copy counter now carries the byte offset;
                 * byte_offset counts down, preserving the original EDX/ECX. */
                remaining = 0;
                byte_offset = group_count;
                do {
                    *(unsigned long *)((unsigned char *)
                        (*copy_out)->group_values_1c + remaining) = 0;
                    remaining += 4;
                } while (--byte_offset != 0);
            }
        }

        ft_render_copy_linked_sized_allocations(
            source->allocation_chain_20,
            &(*copy_out)->allocation_chain_20);
    } else {
        *copy_out = 0;
    }
}


/* Origine : 0x00460800 CopyLinkedSizedAllocations. */
/*
 * Copy size_00 bytes from each node, including its leading header bytes.
 * Parameters:
 *   source: address of the first source node, or zero for an empty chain.
 *   copy_out: writable eight-byte slots, including a final null-address slot.
 * Returns: nothing. The second word of every output slot is left untouched.
 */
void ft_render_copy_linked_sized_allocations(FtAddress32 source, FtAddress32 *copy_out)
{
    FtSizedAllocationCopySlotPartial *copy_cursor;
    unsigned char *copy;
    long size;
    long index;
    FtLinkedSizedAllocationPartial *source_node;

    source_node = (FtLinkedSizedAllocationPartial *)source;
    copy_cursor = (FtSizedAllocationCopySlotPartial *)copy_out;
    /* This jump keeps the empty-chain epilogue after the traversal in MSVC. */
    if (source_node != 0) goto copy_node;
    copy_cursor->allocation_00 = 0;
    return;
copy_node:
    {
        do {
            size = source_node->size_00;
            /* Publish before reloading: the original keeps the copy in ECX. */
            copy_cursor->allocation_00 = ft_render_allocate_memory_if_nonzero((unsigned long)size);
            copy = (unsigned char *)copy_cursor->allocation_00;
            index = 0;
            if (size > 0) {
                do {
                    copy[index] = ((unsigned char *)source_node)[index];
                    ++index;
                } while (index < size);
            }
            ++copy_cursor;
            source_node = (FtLinkedSizedAllocationPartial *)source_node->next_08;
        } while (source_node != 0);

        copy_cursor->allocation_00 = 0;
    }
}

/* Origine : 0x00460850 FreeMemoryIfNonzeroForwarder. */
void ft_render_free_memory_if_nonzero_forwarder(FtAddress32 allocation)
{
    if (allocation != 0) {
        ft_render_free_memory_if_nonzero(allocation);
    }
}

/* ---- Packed-angle sine table, 0x00460870..0x004608D0. */

/* Origine : 0x0051BB5C g_FtPackedAngleSineWriteBias. */
long g_render_packed_angle_sine_write_bias;

/* Origine : 0x0051BB60 g_FtPackedAngleSineTable. */
long g_render_packed_angle_sine_table[4096];


// LIBRARY: FUNWIN 0x0046963c
// __ftol

/* Origine : 0x00460870 InitializePackedAngleSineTable. */
/* Fill 4096 signed sine samples from the packed-angle phase.
 * Parameters: none. Returns: nothing.
 */
void ft_render_initialize_packed_angle_sine_table(void)
{
    long index;
    double angle;

    /* Separate steps keep the 1/4096 and 6.283192 multiplications apart. */
    for (index = 0; index < 4096; ++index) {
        angle = index / 4096.0;
        angle = angle * 6.283192;
        g_render_packed_angle_sine_table[index] = (long)(sin(angle) * 2147418112.0);
    }
}

/* Origine : 0x004608B0 LookupTable51BB60ByPackedIndex. */
/* Read a signed sample at the packed byte offset.
 * Parameters: packed_index: angle bits; low fractional bits are masked.
 * Returns: the signed table sample.
 */
long ft_render_lookup_packed_angle_sine(unsigned long packed_index)
{
    packed_index &= 0xfff3ffffu;
    packed_index >>= 18;
    return *(const long *)(
        (const unsigned char *)g_render_packed_angle_sine_table + packed_index);
}

/* Origine : 0x004608D0 LookupTable51BB60ByOffsetPackedIndex. */
/* Read a signed sample after adding a quarter turn.
 * Parameters: packed_index: angle bits; low fractional bits are masked.
 * Returns: the signed table sample.
 */
long ft_render_lookup_packed_angle_cosine(unsigned long packed_index)
{
    packed_index += 0x40000000u;
    packed_index &= 0xfff3ffffu;
    packed_index >>= 18;
    return *(const long *)(
        (const unsigned char *)g_render_packed_angle_sine_table + packed_index);
}

/* ---- Resource names as zero-terminated chains of record indices, 0x004608F0..0x00460C20. */


/* Address ABI matches the existing owners; storage is not moved here. */
#define FT_RESOURCE_INDEX_CHAIN_STATE (&g_FtRendererStateByOffset51FE98)
#define FT_RESOURCE_INDEX_CHAIN_CURSOR (*(int32_t *)&g_FtRendererStateByOffset51FE98.free_slot_hint)
#define FT_RESOURCE_INDEX_CHAIN_CAPACITY g_FtRendererStateByOffset51FE98.capacity
#define FT_RESOURCE_INDEX_CHAIN_ENTRIES ((unsigned long *)(*(unsigned long *)&g_FtRendererStateByOffset51FE98.entries))
#define FT_RESOURCE_RECORD_CAPACITY g_FtResourceRecordStateByOffset5203B8.capacity
#define FT_RESOURCE_RECORD_ENTRIES ((unsigned long *)(*(unsigned long *)&g_FtResourceRecordStateByOffset5203B8.entries))

/* Origine : 0x004608F0 InitializeRendererStateByOffset51FE98. */
/* Start automatic chain slot selection at index one.
 * Parameters: none. Returns: nothing.
 */
void ft_render_reset_resource_index_chain_cursor(void)
{
    (*(int32_t *)&g_FtRendererStateByOffset51FE98.free_slot_hint) = 1;
}


/* Origine : 0x00460900 BuildResourceIndexChainName. */
/* Build a dotted name from the selected chain.
 * Parameters: destination: output buffer; chain_index: positive table slot.
 * Returns: nothing.
 */
void ft_render_build_resource_index_chain_name(
    char *destination,
    long chain_index)
{
    /* Original +0x1B tests an uninitialized stack slot, not the loaded chain.
     * Preserve this observed defect; a null-chain test would change behavior.
     */
    long original_uninitialized_guard;
    const FtAddress32 *chain;
    const FtResourceRecordReferenceHeader *record;
    const char *name;
    long output_index;
    char character;

    if (chain_index >= FT_RESOURCE_INDEX_CHAIN_CAPACITY ||
        chain_index <= 0) {
        destination[0] = '\0';
        return;
    }

    chain = (const FtAddress32 *)
        FT_RESOURCE_INDEX_CHAIN_ENTRIES[chain_index];
    if (original_uninitialized_guard == 0) {
        destination[0] = '\0';
        return;
    }

    output_index = 0;
    destination[0] = '\0';
    for (;;) {
        record = (const FtResourceRecordReferenceHeader *)
            FT_RESOURCE_RECORD_ENTRIES[*chain];
        name = record->name;

        if (output_index < 255) {
            do {
                character = name[output_index];
                if (character == '\0') {
                    break;
                }
                destination[output_index] = character;
                ++output_index;
            } while (output_index < 255);
        }

        ++chain;
        if (*chain == 0) {
            break;
        }
        destination[output_index] = '.';
        ++output_index;
    }
    destination[output_index] = '\0';
}


/* Origine : 0x00460990 StoreOrRemoveResourceIndexChainByName. */
/* Select, remove or replace a chain and acquire its record references.
 * Parameters: name: writable dotted name, or null to remove; index: slot, zero for automatic selection.
 * Returns: the selected slot, or zero for removal or invalid bounds.
 */
long ft_render_store_or_remove_resource_index_chain_by_name(
    char *name,
    long index)
{
    int component_count = 0;
    /* These declaration positions retain the slot bounds and record-name
     * character load order in MSVC 4.2. */
    long next_index;
    const char *record_name;
    FtDefaultResourceRecord copied_record;
    long component_indices[100];
    FtDefaultResourceRecord *record;
    FtAddress32 *slot;
    int record_index;
    long character_index;
    long component_length;
    char *component_end;
    char saved_character;
    FtAddress32 allocation;

    /* select or remove the destination chain slot. */
    /* Shared exits retain the measured branch layout and matching prefix. */
retry_selection:
    if (name == 0) {
        if (index < 0 ||
            (FT_RESOURCE_INDEX_CHAIN_CAPACITY <= index) != 0) {
            goto return_zero;
        }
        ft_render_free_memory_if_nonzero(FT_RESOURCE_INDEX_CHAIN_ENTRIES[index]);
        FT_RESOURCE_INDEX_CHAIN_ENTRIES[index] = 0;
        if ((FT_RESOURCE_INDEX_CHAIN_CURSOR <= index) == 0) {
            FT_RESOURCE_INDEX_CHAIN_CURSOR = index;
        }
return_zero:
        return 0;
    }

    if (index == 0) {
        if (FT_RESOURCE_INDEX_CHAIN_CAPACITY <=
            FT_RESOURCE_INDEX_CHAIN_CURSOR) {
            ft_render_grow_pointer_table_capacity(FT_RESOURCE_INDEX_CHAIN_STATE);
            index = 0;
            goto retry_selection;
        }

        index = FT_RESOURCE_INDEX_CHAIN_CURSOR;
        next_index = index + 1;
        /* Memory-first comparison retained by MSVC 4.2 with this form. */
        if (FT_RESOURCE_INDEX_CHAIN_CAPACITY > next_index) {
            slot = &FT_RESOURCE_INDEX_CHAIN_ENTRIES[next_index];
            while (*slot != 0) {
                ++slot;
                ++next_index;
                if (next_index >= FT_RESOURCE_INDEX_CHAIN_CAPACITY) {
                    break;
                }
            }
        }
        FT_RESOURCE_INDEX_CHAIN_CURSOR = next_index;
    } else if (index < 0 ||
               (FT_RESOURCE_INDEX_CHAIN_CAPACITY <= index) != 0) {
        return 0;
    }

    if (name == 0) {
        ft_render_free_memory_if_nonzero(FT_RESOURCE_INDEX_CHAIN_ENTRIES[index]);
        FT_RESOURCE_INDEX_CHAIN_ENTRIES[index] = 0;
        goto return_index;
    }

    /* resolve each dot-separated component to a resource index. */
    for (;;) {
        component_length = 0;
        if (*name != '\0') {
            while (name[component_length] != '.') {
                ++component_length;
                if (name[component_length] == '\0') {
                    break;
                }
            }
        }

        record_index = 0;
        while (record_index < FT_RESOURCE_RECORD_CAPACITY) {
            record = (FtDefaultResourceRecord *)
                FT_RESOURCE_RECORD_ENTRIES[record_index];
            if (record != 0) {
                record_name = record->name;
                if (record_name != 0) {
                    character_index = 0;
                    if (component_length > 0) {
                        for (;;) {
                            saved_character = record_name[character_index];
                            if (name[character_index] != saved_character) {
                                break;
                            }
                            ++character_index;
                            if (character_index >= component_length) {
                                break;
                            }
                        }
                    }
                    if (record_name[character_index] == '\0') {
                        record = (FtDefaultResourceRecord *)
                            FT_RESOURCE_RECORD_ENTRIES[record_index];
                        component_indices[component_count++] = record_index;
                        ++record->reference_count;
                        break;
                    }
                }
            }
            ++record_index;
        }

        /* materialize a missing component from the default record. */
        if (record_index == FT_RESOURCE_RECORD_CAPACITY) {
            ft_render_copy_resource_record_deep_by_index(&copied_record, 0);
            ++copied_record.reference_count;
            component_end = name + component_length;
            saved_character = *component_end;
            *component_end = '\0';
            copied_record.name = name;
            *component_end = saved_character;
            record_index = ft_render_store_or_remove_resource_record_by_index(
                &copied_record, 0);
            ft_render_release_copied_resource_record_allocations(&copied_record);
            component_indices[component_count] = record_index;
            ++component_count;
        }

        name += component_length;
        if (*name == '\0') {
            break;
        }
        ++name;
    }

    /* publish a zero-terminated index chain. */
    allocation = ft_render_allocate_memory_if_nonzero(
        (unsigned long)(component_count + 1) * sizeof(long));
    slot = (FtAddress32 *)allocation;
    if (component_count > 0) {
        memcpy(slot, component_indices,
               (unsigned long)component_count * sizeof(long));
    }
    slot[component_count] = 0;
    ft_render_free_memory_if_nonzero(FT_RESOURCE_INDEX_CHAIN_ENTRIES[index]);
    FT_RESOURCE_INDEX_CHAIN_ENTRIES[index] = allocation;

return_index:
    return index;
}

/* Origine : 0x00460C20 ReleaseLeadingUnchainedResourceReferences. */
/* Release record references while leading chain table slots remain empty.
 * Parameters: unused: original argument is not read.
 * Returns: nothing.
 */
void ft_render_release_leading_unchained_resource_references(long unused)
{
    long index;
    FtResourceRecordReferenceHeader *record;

    (void)unused;
    if (FT_RESOURCE_INDEX_CHAIN_ENTRIES[0] != 0) {
        return;
    }

    index = 0;
    do {
        record = (FtResourceRecordReferenceHeader *)
            FT_RESOURCE_RECORD_ENTRIES[index];
        --record->reference_count;
        record = (FtResourceRecordReferenceHeader *)
            FT_RESOURCE_RECORD_ENTRIES[index];
        if (record->delete_when_unreferenced == 1 &&
            record->reference_count == 0) {
            ft_render_store_or_remove_resource_record_by_index(0, index);
        }
        ++index;
    } while (FT_RESOURCE_INDEX_CHAIN_ENTRIES[index] == 0);
}


/* ---- Resource records, renderer descriptors and their registry, 0x00460C80..0x00461B90. */

#define FT_RECORD_STATE ((FtRendererPointerTableView *)&g_FtResourceRecordStateByOffset5203B8)
#define FT_RECORD_ENTRIES ((unsigned long *)(*(unsigned long *)&g_FtResourceRecordStateByOffset5203B8.entries))
#define FT_RENDERER_STATE ((FtRendererResourceTableState *)&g_render_resource_next_slot)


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
        long *serialized_block = (long *)ft_render_allocate_memory_if_nonzero(16);

        record->serialized_block = serialized_block;
        serialized_block[0] = 12;
        serialized_block[1] = 0;
        serialized_block[2] = 4095;
        serialized_block[3] = 0;
    }
    g_FtResourceRecordStateByOffset5203B8.free_slot_hint = 1;
}

/* Origine : 0x00460D10 CopyResourceRecordByBaseName. */
/* Copy matching records using the input name prefix before a period.
 * Parameters: destination record, input name.
 * Returns: nothing.
 */
void ft_render_copy_resource_record_by_base_name(
    FtDefaultResourceRecord *destination,
    const char *name)
{
    const char *selected_name;
    long name_length;
    long index;
    const FtResourceRecordNameView *record;
    long offset;
    char current;

    selected_name = name;
    if (selected_name == 0) {
        ft_render_initialize_default_resource_record(destination);
        return;
    }

    name_length = 0;
    for (;;) {
        current = selected_name[name_length];
        if (current == '\0' || current == '.') {
            break;
        }
        ++name_length;
        if (name_length >= 256) {
            break;
        }
    }

    if (name_length == 0) {
        ft_render_initialize_default_resource_record(destination);
        return;
    }

    index = 0;
    if (g_FtResourceRecordStateByOffset5203B8.capacity <= index) {
        return;
    }
    do {
        record = (const FtResourceRecordNameView *)
            FT_RECORD_ENTRIES[index];
        offset = 0;
        if (name_length > 0) {
            const char *record_name;

            record_name = (const char *)record->name;
            do {
                current = selected_name[offset];
                if (record_name[offset] != current) {
                    break;
                }
                ++offset;
            } while (offset < name_length);
        }

        if (offset == name_length &&
            ((const char *)record->name)[offset] == '\0') {
            ft_render_copy_resource_record_deep_by_index(destination, index);
        }
        ++index;
    } while (g_FtResourceRecordStateByOffset5203B8.capacity > index);
}

/* Origine : 0x00460DB0 FindResourceRecordByName. */
/* Find a resource record through the name hash table.
 * Parameters: resource name.
 * Returns: the stored table value, or zero.
 */
unsigned long ft_render_find_resource_record_by_name(const char *name)
{
    unsigned long hash = ft_render_compute_string_hash(name);
    long slot;
    return ft_render_find_hash_table_value(hash, &g_render_resource_name_hash_table, &slot);
}

/* Origine : 0x00460DE0 InitializeDefaultResourceRecord. */
/* Copy the default record and duplicate its owned name and block.
 * Parameters: destination record.
 * Returns: nothing.
 */
void ft_render_initialize_default_resource_record(FtDefaultResourceRecord *record)
{
    *record = g_render_default_resource_record;
    ft_render_duplicate_string_allocation(
        record->name,
        (char **)&record->name);
    ft_render_duplicate_serialized_resource_block(
        (const unsigned char *)record->serialized_block,
        (unsigned char **)&record->serialized_block);
    record->owned_name_copy = record->name;
    record->owned_blob_copy = record->serialized_block;
}

/* Origine : 0x00460E20 CopyResourceRecordDeepByIndex. */
/* Copy a record by index, falling back to the default record.
 * Parameters: destination record, table index.
 * Returns: nothing.
 */
void ft_render_copy_resource_record_deep_by_index(
    FtDefaultResourceRecord *destination,
    long index)
{
    const FtDefaultResourceRecord *source;

    if (index > 0 && g_FtResourceRecordStateByOffset5203B8.capacity > index) {
        source = (const FtDefaultResourceRecord *)
            FT_RECORD_ENTRIES[index];
        if (source == 0) {
            ft_render_initialize_default_resource_record(destination);
            return;
        }

        *destination = *source;
        ft_render_duplicate_string_allocation(
            destination->name,
            (char **)&destination->name);
        ft_render_duplicate_serialized_resource_block(
            (const unsigned char *)destination->serialized_block,
            (unsigned char **)&destination->serialized_block);
        destination->owned_name_copy = destination->name;
        destination->owned_blob_copy = destination->serialized_block;
    } else {
        ft_render_initialize_default_resource_record(destination);
    }
}


/* Origine : 0x00460EA0 DuplicateSerializedResourceBlock. */
/* Validate encoded spans and duplicate the serialized byte block.
 * Parameters: source bytes, output allocation pointer.
 * Returns: last scanned span or copied byte count; callers ignore it.
 */
long ft_render_duplicate_serialized_resource_block(const unsigned char *source, unsigned char **out_copy)
{
    unsigned char *copy;
    long span;
    long total;
    span = 1;
    if (source != 0) {
        total = 0;
        while (span != 0) {
            span = *(const long *)(source + total);
            total += span;
            if (span > 30 || span < 0) { *out_copy = 0; return span; }
        }
        total += 4;
        copy = (*out_copy = (unsigned char *)ft_render_allocate_memory_if_nonzero((unsigned long)total));
        span = 0;
        if (total > 0) {
            do {
                unsigned char ch;
                ch = source[span];
                ++span;
                copy[span - 1] = ch;
            } while (span < total);
        }
    } else { *out_copy = 0; }
    return span;
}

/* Origine : 0x00460F10 StoreOrRemoveResourceRecordByIndex. */
/* Store or remove a record and update the name hash table.
 * Parameters: source record or null, index; zero selects a free slot.
 * Returns: selected index, or zero.
 */
long ft_render_store_or_remove_resource_record_by_index(
    const FtStoredResourceRecord *source,
    long index)
{
    FtStoredResourceRecord *record;
    long next_index;
    unsigned long *slot;
    unsigned long hash;

    /* Keep forward exits: fully nesting these paths changes the exact 419 bytes. */
    for (;;) {
        if (source == 0) {
            break;
        }
        if (index == 0) {
            next_index = FT_RECORD_STATE->cursor_00;
            /* The owner view preserves this CMP after the CU declaration reorder. */
            if (next_index < FT_RECORD_STATE->capacity_08) {
                goto choose_automatic_slot;
            }
            ft_render_grow_pointer_table_capacity(FT_RECORD_STATE);
            continue;
        }
        if (index < 0 || index >= FT_RECORD_STATE->capacity_08) {
            return 0;
        }
        goto store_record;
    }

    if (index > 0 && index < FT_RECORD_STATE->capacity_08) {
        record = (FtStoredResourceRecord *)
            FT_RECORD_ENTRIES[index];
        if (record != 0) {
            hash = ft_render_compute_string_hash(record->name);
            ft_render_remove_hash_table_value_and_compact_cluster(
                hash, (unsigned long)index, &g_render_resource_name_hash_table);
            ft_render_free_memory_if_nonzero((unsigned long)record->name);
            ft_render_free_memory_if_nonzero((unsigned long)record->serialized_block);
        }
        ft_render_free_memory_if_nonzero(FT_RECORD_ENTRIES[index]);
        FT_RECORD_ENTRIES[index] = 0;
        if (FT_RECORD_STATE->cursor_00 > index) {
            FT_RECORD_STATE->cursor_00 = index;
        }
    }
    return 0;

choose_automatic_slot:
    index = FT_RECORD_STATE->cursor_00;
    next_index = index + 1;
    if (next_index < g_FtResourceRecordStateByOffset5203B8.capacity) {
        slot = &FT_RECORD_ENTRIES[next_index];
        while (*slot != 0) {
            ++slot;
            ++next_index;
            if (next_index >= g_FtResourceRecordStateByOffset5203B8.capacity) {
                break;
            }
        }
    }
    FT_RECORD_STATE->cursor_00 = next_index;

store_record:
    slot = &FT_RECORD_ENTRIES[index];
    record = (FtStoredResourceRecord *)*slot;
    if (record == 0) {
        *slot = ft_render_allocate_memory_if_nonzero(sizeof(FtStoredResourceRecord));
    } else {
        hash = ft_render_compute_string_hash(record->name);
        ft_render_remove_hash_table_value_and_compact_cluster(
            hash, (unsigned long)index, &g_render_resource_name_hash_table);
        ft_render_free_memory_if_nonzero((unsigned long)record->name);
        ft_render_free_memory_if_nonzero((unsigned long)record->serialized_block);
    }

    record = (FtStoredResourceRecord *)
        FT_RECORD_ENTRIES[index];
    *record = *source;
    ft_render_duplicate_string_allocation(
        record->name,
        (char **)&record->name);
    hash = ft_render_compute_string_hash(record->name);
    ft_render_insert_hash_table_entry(
        hash, (unsigned long)index, &g_render_resource_name_hash_table);
    ft_render_duplicate_serialized_resource_block(
        record->serialized_block,
        &record->serialized_block);
    return index;
}


/* Origine : 0x004610C0 StoreResourceRecordByNameOrIndex. */
/* Store a record by name or index, or release its allocations.
 * Parameters: source record or null, requested index.
 * Returns: selected index, or zero.
 */
long ft_render_store_resource_record_by_name_or_index(
    const FtNamedResourceRecord *source,
    long index)
{
    FtNamedResourceRecord *record;
    unsigned long *slot;
    const unsigned char *name;
    long found;
    long scan;
    long length;
    long character;
    const unsigned char *existing_name;
    long next_index;

    if (source == 0) {
        if (index > 0 || FT_RECORD_STATE->capacity_08 > index) {
            record = (FtNamedResourceRecord *)
                ((unsigned long *)FT_RECORD_STATE->entries_0c)[index];
            ft_render_free_memory_if_nonzero((unsigned long)record->name_00);
            ft_render_free_memory_if_nonzero((unsigned long)record->serialized_block_21);
            record = (FtNamedResourceRecord *)
                ((unsigned long *)FT_RECORD_STATE->entries_0c)[index];
            ft_render_free_memory_if_nonzero((unsigned long)record);
            FT_RECORD_STATE->entries_0c = 0;
            if (FT_RECORD_STATE->cursor_00 > index) {
                FT_RECORD_STATE->cursor_00 = index;
            }
        }
        return 0;
    }

    if (index == 0) {
        if (FT_RECORD_STATE->capacity_08
            <= FT_RECORD_STATE->cursor_00) {
            ft_render_grow_pointer_table_capacity(FT_RECORD_STATE);
            return ft_render_store_or_remove_resource_record_by_index((const FtStoredResourceRecord *)source, index);
        }

        name = (const unsigned char *)source->name_00;
        length = 0;
        found = 0;
        if (name != 0) {
            do {
                if (name[length] == 0) {
                    break;
                }
                ++length;
            } while (length < 128);
            if (length != 0) {
                scan = 0;
                if (FT_RECORD_STATE->capacity_08 > 0) {
                    slot = ((unsigned long *)FT_RECORD_STATE->entries_0c);
                    do {
                        record = (FtNamedResourceRecord *)
                            *slot;
                        if (record != 0) {
                            existing_name = (const unsigned char *)record->name_00;
                            if (existing_name != 0) {
                                character = 0;
                                while (character < length) {
                                    if (name[character] != existing_name[character]) {
                                        break;
                                    }
                                    ++character;
                                }
                                if (length != 0) {
                                    found = 1;
                                    index = scan;
                                    break;
                                }
                            }
                        }
                        ++slot;
                        ++scan;
                    } while (scan < FT_RECORD_STATE->capacity_08);
                }
            }
        }

        if (!found) {
            index = FT_RECORD_STATE->cursor_00;
            next_index = index + 1;
            while (next_index < FT_RECORD_STATE->capacity_08
                   && ((unsigned long *)FT_RECORD_STATE->entries_0c)[next_index] != 0) {
                ++next_index;
            }
            FT_RECORD_STATE->cursor_00 = next_index;
        }
    } else if (index < 0 || index >= FT_RECORD_STATE->capacity_08) {
        return 0;
    }

    slot = ((unsigned long *)FT_RECORD_STATE->entries_0c);
    slot += index;
    record = (FtNamedResourceRecord *)*slot;
    if (record == 0) {
        *slot = ft_render_allocate_memory_if_nonzero(sizeof(FtNamedResourceRecord));
    } else {
        ft_render_free_memory_if_nonzero((unsigned long)record->name_00);
        record->name_00 = 0;
        ft_render_free_memory_if_nonzero((unsigned long)record->serialized_block_21);
        record->serialized_block_21 = 0;
    }

    record = (FtNamedResourceRecord *)
        ((unsigned long *)FT_RECORD_STATE->entries_0c)[index];
    *record = *source;
    ft_render_duplicate_string_allocation(
        record->name_00,
        (char **)&record->name_00);
    ft_render_duplicate_serialized_resource_block(
        (const unsigned char *)record->serialized_block_21,
        &record->serialized_block_21);
    return index;
}

/* Origine : 0x004612E0 ReleaseCopiedResourceRecordAllocations. */
/* Release the two allocations owned by a copied record.
 * Parameters: copied record.
 * Returns: nothing.
 */
void ft_render_release_copied_resource_record_allocations(FtDefaultResourceRecord *record)
{
    ft_render_free_memory_if_nonzero((unsigned long)record->owned_name_copy);
    ft_render_free_memory_if_nonzero((unsigned long)record->owned_blob_copy);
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
    (*(long *)&g_render_resource_next_slot.free_slot_hint) = 1;
}


/* Origine : 0x00461340 CopyRendererResourceDescriptorDeepByIndex. */
/* Copy a renderer descriptor and duplicate its name and pixels.
 * Parameters: destination descriptor, table index.
 * Returns: nothing.
 */
void ft_render_copy_renderer_resource_descriptor_deep_by_index(
    FtCopiedRendererResourceDescriptor *destination,
    long index)
{
    const FtCopiedRendererResourceDescriptor *source;

    if (index >= 0 && index < g_render_resource_next_slot.capacity) {
        if ((*(unsigned long * *)&g_render_resource_next_slot.entries)[index] == 0)
            index = 0;
        source = (const FtCopiedRendererResourceDescriptor *)
            (*(unsigned long * *)&g_render_resource_next_slot.entries)[index];
    } else {
        index = 0;
    }
    if (index == 0)
        source = ((const FtCopiedRendererResourceDescriptor *)&g_render_default_renderer_resource_name_pointer);

    *destination = *source;
    ft_render_duplicate_string_allocation(
        source->name,
        (char **)&destination->name);
    destination->owned_name_copy = destination->name;
    destination->data = (unsigned char *)ft_render_allocate_memory_if_nonzero(
        (unsigned long)(destination->row_count * destination->row_bytes));
    destination->row_stride = destination->row_bytes;
    ft_render_copy_renderer_resource_descriptor_data(source, destination);
    destination->owned_data_copy = destination->data;
}


/* Origine : 0x004613D0 CopyRendererResourceDescriptorData. */
/* Copy descriptor pixels row by row using each row stride.
 * Parameters: source and destination descriptors.
 * Returns: nothing.
 */
void ft_render_copy_renderer_resource_descriptor_data(const FtCopiedRendererResourceDescriptor *source, FtCopiedRendererResourceDescriptor *destination)
{
    long column;
    long row;
    unsigned char *source_row;
    unsigned char *destination_row;

    source_row = (unsigned char *)source->data;
    destination_row = (unsigned char *)destination->data;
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
    long index)
{
    const FtRendererResourceDescriptor *source;

    if (index == 0) {
        *destination = (*(const FtRendererResourceDescriptor *)&g_render_default_renderer_resource_name_pointer);
        return;
    }
    if (index < 0 || index >= g_render_resource_next_slot.capacity) {
        *destination = (*(const FtRendererResourceDescriptor *)&g_render_default_renderer_resource_name_pointer);
        return;
    }

    source = (const FtRendererResourceDescriptor *)
        (*(unsigned long * *)&g_render_resource_next_slot.entries)[index];
    if (source == 0) {
        *destination = (*(const FtRendererResourceDescriptor *)&g_render_default_renderer_resource_name_pointer);
        return;
    }

    *destination = *source;
    destination->fields[6] = 0;
    destination->fields[7] = 0;
}

/* Origine : 0x00461490 ManageRendererResourceDescriptor. */
/* Store or remove a renderer descriptor and its allocations.
 * Parameters: source descriptor or null, requested index.
 * Returns: selected index, or zero.
 */
long ft_render_manage_renderer_resource_descriptor(
    const FtRendererResourceDescriptor *descriptor,
    long index)
{
    FtRendererResourceDescriptor *destination;
    long next;
    FtRendererResourceDescriptor **slot;

    for (;;) {
        if (descriptor == 0) {
            if (index > 0 && index < g_render_resource_next_slot.capacity) {
                if ((*(unsigned long * *)&g_render_resource_next_slot.entries)[index] != 0) {
                    ft_render_free_memory_if_nonzero((unsigned long)
                        ((FtRendererResourceDescriptor *)
                            (*(unsigned long * *)&g_render_resource_next_slot.entries)[index])->fields[0]);
                    ft_render_release_renderer_registry_allocation(
                        (FtRendererResourceDescriptor *)
                            (*(unsigned long * *)&g_render_resource_next_slot.entries)[index]);
                }
                if ((*(long *)&g_render_resource_next_slot.free_slot_hint) > index) {
                    (*(long *)&g_render_resource_next_slot.free_slot_hint) = index;
                }
                ft_render_free_memory_if_nonzero((*(unsigned long * *)&g_render_resource_next_slot.entries)[index]);
                (*(unsigned long * *)&g_render_resource_next_slot.entries)[index] = 0;
            }
            return 0;
        }
        /* Keep selection inside the retry loop; a second index test changes
         * MSVC block order and duplicates the null-descriptor exit. */
        if (index == 0) {
            next = FT_RENDERER_STATE->next_slot_00;
            if (next >= g_render_resource_next_slot.capacity) {
                ft_render_grow_pointer_table_capacity(FT_RENDERER_STATE);
                continue;
            }
            index = (*(long *)&g_render_resource_next_slot.free_slot_hint);
            next = index + 1;
            if (next < FT_RENDERER_STATE->capacity_08) {
                slot = (FtRendererResourceDescriptor **)((*(unsigned long * *)&g_render_resource_next_slot.entries) + next);
                while (*slot != 0) {
                    ++slot;
                    ++next;
                    if (next >= FT_RENDERER_STATE->capacity_08) {
                        break;
                    }
                }
            }
            (*(long *)&g_render_resource_next_slot.free_slot_hint) = next;
        } else if (index < 0 || index >= g_render_resource_next_slot.capacity) {
            return 0;
        }
        break;
    }
    slot = (FtRendererResourceDescriptor **)
        &(*(unsigned long * *)&g_render_resource_next_slot.entries)[index];
    if (*slot == 0) {
        *slot = (FtRendererResourceDescriptor *)
            ft_render_allocate_memory_if_nonzero(sizeof(FtRendererResourceDescriptor));
    } else {
        /* Capture the replaced descriptor before releasing its owned fields. */
        destination = *slot;
        ft_render_free_memory_if_nonzero(destination->fields[0]);
        ft_render_release_renderer_registry_allocation(
            (FtRendererResourceDescriptor *)
                (*(unsigned long * *)&g_render_resource_next_slot.entries)[index]);
    }

    destination = (FtRendererResourceDescriptor *)
        (*(unsigned long * *)&g_render_resource_next_slot.entries)[index];
    /* Sixteen forward DWORD copies; duplicate the name read from that copy. */
    *destination = *descriptor;
    ft_render_duplicate_string_allocation(
        (const char *)destination->fields[0],
        (char **)&destination->fields[0]);
    ft_render_allocate_renderer_descriptor_storage(destination);
    return index;
}


/* Origine : 0x004615E0 ReleaseCopiedRendererResourceDescriptorAllocations. */
/* Release the name and pixels owned by a copied descriptor.
 * Parameters: copied descriptor.
 * Returns: nothing.
 */
void ft_render_release_copied_renderer_resource_descriptor_allocations(FtCopiedRendererResourceDescriptor *descriptor)
{
    ft_render_free_memory_if_nonzero((unsigned long)descriptor->owned_name_copy);
    ft_render_free_memory_if_nonzero((unsigned long)descriptor->owned_data_copy);
}


/* Registry storage views; external data retain their existing owners. */

/* Origine : 0x00461600 InitializeRendererRegistryState. */
/* Clear the six-word registry template, lookup table and list head. */
void ft_render_initialize_renderer_registry_state(void)
{
    g_FtRendererRegistryStateByOffset51FC00.previous = 0;
    g_FtRendererRegistryStateByOffset51FC00.next = 0;
    g_FtRendererRegistryStateByOffset51FC00.entries = 0;
    g_FtRendererRegistryStateByOffset51FC00.range_start = 0;
    g_FtRendererRegistryStateByOffset51FC00.range_end = 0;
    g_FtRendererRegistryStateByOffset51FC00.aligned_storage = 0;
    memset(g_render_registry_row_buckets, 0, FT_RENDER_REGISTRY_ROW_BUCKETS * sizeof(unsigned long));
    g_FtRendererRegistryHeadByOffset51FE40 = 0;
}

/* Origine : 0x00461640 ReturnZeroRendererRegistryArguments. */
/* Registry callback: both arguments are unused; returns zero. */
long ft_render_return_zero_renderer_registry_arguments(unsigned long unused_first, unsigned long unused_second)
{
    (void)unused_first;
    (void)unused_second;
    return 0;
}

/* Origine : 0x00461650 NoOpRendererRegistryArguments. */
/* Registry callback: both arguments are unused; returns nothing. */
void ft_render_no_op_renderer_registry_arguments(unsigned long unused_first, unsigned long unused_second)
{
    (void)unused_first;
    (void)unused_second;
}

/* Origine : 0x00461660 AllocateRendererDescriptorStorage. */
/* Allocate pixel storage for a descriptor, then copy its original rows.
 * Parameter: descriptor storage; Returns: nothing.
 */
void ft_render_allocate_renderer_descriptor_storage(
    FtRendererResourceDescriptor *storage)
{
    /* Interpret the shared descriptor storage through its proven field layout. */
    FtCopiedRendererResourceDescriptor *descriptor = (FtCopiedRendererResourceDescriptor *)storage;
    FtCopiedRendererResourceDescriptor source;
    FtRendererRegistryBucketNode *bucket;
    FtRendererRegistryBlock *outer_block;
    FtRendererRegistryBlock *insertion;
    FtRendererRegistryBlock *block;

    /* Deux chemins creent le bucket puis recommencent la validation.
     * Le test en tete du parcours suit le saut arriere de l'ASM. */
    while (descriptor->row_count > 0) {
        if (descriptor->row_count > 256 ||
            descriptor->row_bytes <= 0 || descriptor->row_bytes > 256) {
            return;
        }
        bucket = ((FtRendererRegistryBucketNode **)g_render_registry_row_buckets)[descriptor->row_count];
        if (bucket == 0) {
            ft_render_ensure_renderer_registry_row_bucket(
                descriptor->row_count,
                (FtRendererRegistryBlock *)g_FtRendererRegistryHeadByOffset51FE40);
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
                if (insertion == (FtRendererRegistryBlock *)-1) {
                    block = (FtRendererRegistryBlock *)
                        ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
                    *block = g_FtRendererRegistryStateByOffset51FC00;
                    block->range_end = descriptor->row_bytes;
                    block->aligned_storage =
                        outer_block->aligned_storage + block->range_start;
                    block->next = outer_block->entries;
                    if (block->next != 0) {
                        block->next->previous = block;
                    }
                    outer_block->entries = block;
                } else {
                    block = (FtRendererRegistryBlock *)
                        ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
                    *block = g_FtRendererRegistryStateByOffset51FC00;
                    block->range_start = insertion->range_end;
                    block->range_end = insertion->range_end + descriptor->row_bytes;
                    block->aligned_storage =
                        outer_block->aligned_storage + block->range_start;
                    ft_render_link_renderer_registry_block_between(
                        insertion, block,
                        insertion->next);
                }
                source = *descriptor;
                descriptor->data = block->aligned_storage;
                descriptor->row_stride = 256;
                ft_render_copy_renderer_resource_descriptor_data(&source, descriptor);
                return;
            }
            bucket = bucket->next;
        }

        ft_render_ensure_renderer_registry_row_bucket(
            descriptor->row_count,
            (FtRendererRegistryBlock *)g_FtRendererRegistryHeadByOffset51FE40);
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
    long row_count,
    FtRendererRegistryBlock *head)
{
    FtRendererRegistryBucketNode *bucket;
    FtRendererRegistryBlock *insertion;
    FtRendererRegistryBlock *block;

    for (;;) {
        if (head == 0) {
            ft_render_create_renderer_registry_block();
            head = (FtRendererRegistryBlock *)
                g_FtRendererRegistryHeadByOffset51FE40;
            continue;
        }
        /* Keep the scan test separate from the initial creation test. */
        for (;;) {
            if (head == 0) {
                break;
            }
            insertion = ft_render_find_renderer_registry_range_insertion(
                row_count,
                head->entries);
            if (insertion == 0) {
                head = head->next;
                continue;
            }

            if (insertion == (FtRendererRegistryBlock *)-1) {
                block = (FtRendererRegistryBlock *)
                    ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
                *block = g_FtRendererRegistryStateByOffset51FC00;
                block->range_end = row_count;
                /* Rows are 256 bytes wide. */
                block->aligned_storage =
                    head->aligned_storage + (block->range_start << 8);
                block->next = head->entries;
                if (block->next != 0) {
                    block->next->previous = block;
                }
                head->entries = block;
            } else {
                block = (FtRendererRegistryBlock *)
                    ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
                *block = g_FtRendererRegistryStateByOffset51FC00;
                block->range_start = insertion->range_end;
                block->range_end = insertion->range_end + row_count;
                block->aligned_storage =
                    head->aligned_storage + (block->range_start << 8);
                ft_render_link_renderer_registry_block_between(
                    insertion,
                    block,
                    insertion->next);
            }
            goto link_bucket;
        }

        ft_render_create_renderer_registry_block();
        head = (FtRendererRegistryBlock *)g_FtRendererRegistryHeadByOffset51FE40;
    }

link_bucket:
    bucket = (FtRendererRegistryBucketNode *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBucketNode));
    bucket->next = ((FtRendererRegistryBucketNode **)g_render_registry_row_buckets)[row_count];
    bucket->block = block;
    ((FtRendererRegistryBucketNode **)g_render_registry_row_buckets)[row_count] = bucket;
}

/* Origine : 0x00461910 CreateRendererRegistryBlock. */
/* Create a storage block and attach it to the registry head.
 * Parameters: none; Returns: nothing.
 */
void ft_render_create_renderer_registry_block(void)
{
    FtRendererRegistryBlock *block = (FtRendererRegistryBlock *)
        ft_render_allocate_memory_if_nonzero(sizeof(FtRendererRegistryBlock));
    *block = g_FtRendererRegistryStateByOffset51FC00;
    block->next = g_FtRendererRegistryHeadByOffset51FE40;
    block->aligned_storage = (unsigned char *)ft_render_allocate_aligned_memory(65536, 65536);
    if (g_FtRendererRegistryHeadByOffset51FE40 != 0) {
        ((FtRendererRegistryBlock *)g_FtRendererRegistryHeadByOffset51FE40)
            ->previous = block;
    }
    g_FtRendererRegistryHeadByOffset51FE40 = (unsigned long)block;
}

/* Origine : 0x00461970 AllocateAlignedMemory. */
/* Allocate aligned storage; keep the raw allocation in the preceding word. */
unsigned long ft_render_allocate_aligned_memory(unsigned long size, unsigned long alignment)
{
    unsigned long raw_allocation;
    unsigned long result;

    raw_allocation = ft_render_allocate_memory_if_nonzero(size + alignment + 4);
    result = raw_allocation + alignment + 4;
    result -= (raw_allocation + 4) % alignment;
    *(unsigned long *)(result - 4) = raw_allocation;
    return result;
}

/* Origine : 0x004619A0 FindRendererRegistryRangeInsertion. */
/* Find a gap of the requested width in the ordered block list.
 * Parameters: width, first block.
 * Returns: insertion block, -1 for the leading gap, or null when full.
 */
FtRendererRegistryBlock *ft_render_find_renderer_registry_range_insertion(
    long width,
    FtRendererRegistryBlock *block)
{
    FtRendererRegistryBlock *next;
    long next_start;

    if (block == 0) {
        return (FtRendererRegistryBlock *)-1;
    }
    if (block->range_start >= width) {
        return (FtRendererRegistryBlock *)-1;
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
/* Release a descriptor allocation and unlink empty registry blocks.
 * Parameter: descriptor storage; Returns: nothing.
 */
void ft_render_release_renderer_registry_allocation(
    FtRendererResourceDescriptor *storage)
{
    /* Interpret the shared descriptor storage through its proven field layout. */
    FtCopiedRendererResourceDescriptor *allocation = (FtCopiedRendererResourceDescriptor *)storage;
    FtRendererRegistryNode *outer;
    FtRendererRegistryNode *middle;
    FtRendererRegistryNode *leaf;
    long address;
    FtRendererRegistryBucketLink *link;
    FtRendererRegistryBucketLink *previous_link;
    long outer_key;
    long middle_key;
    long bucket_index;
    long range_width;

    bucket_index = allocation->row_count;
    if (bucket_index <= 0 || bucket_index > 256) {
        return;
    }
    range_width = allocation->row_bytes;
    if (range_width <= 0 || range_width > 256) {
        return;
    }

    address = (long)allocation->data;
    outer = (FtRendererRegistryNode *)g_FtRendererRegistryHeadByOffset51FE40;
    outer_key = address & 0xFFFF0000;
    middle_key = address & 0xFFFFFF00;
    if (outer == 0) {
        return;
    }
    while (outer->key_08 != outer_key) {
        outer = outer->next_14;
        if (outer == 0) {
            return;
        }
    }

    middle = outer->child_0c;
    while (middle->key_08 != middle_key) {
        middle = middle->next_14;
        if (middle == 0) {
            return;
        }
    }

    leaf = middle->child_0c;
    while (leaf->key_08 != address) {
        leaf = leaf->next_14;
        if (leaf == 0) {
            return;
        }
    }

    previous_link = 0;
    link = ((FtRendererRegistryBucketLink **)g_render_registry_row_buckets)[bucket_index];
    while (link->node_04 != middle) {
        previous_link = link;
        link = link->next_00;
        if (link == 0) {
            return;
        }
    }

    if (leaf->next_14 == 0 && leaf->previous_10 == 0) {
        if (middle->next_14 == 0 && middle->previous_10 == 0) {
            ft_render_free_aligned_memory(outer->key_08);
            if (outer->previous_10 != 0) {
                outer->previous_10
                    ->next_14 = outer->next_14;
            } else {
                g_FtRendererRegistryHeadByOffset51FE40 = (unsigned long)outer->next_14;
            }
            if (outer->next_14 != 0) {
                outer->next_14
                    ->previous_10 = outer->previous_10;
            }
            ft_render_free_memory_if_nonzero((unsigned long)outer);
        } else {
            if (middle->previous_10 != 0) {
                middle->previous_10
                    ->next_14 = middle->next_14;
            } else {
                outer->child_0c = middle->next_14;
            }
            if (middle->next_14 != 0) {
                middle->next_14
                    ->previous_10 = middle->previous_10;
            }
        }

        if (previous_link != 0) {
            previous_link->next_00 = link->next_00;
        } else {
            /* Reload after the free calls, as in the original. */
            ((FtRendererRegistryBucketLink **)g_render_registry_row_buckets)[allocation->row_count] = link->next_00;
        }
        ft_render_free_memory_if_nonzero((unsigned long)link);
        ft_render_free_memory_if_nonzero((unsigned long)middle);
    } else {
        if (leaf->previous_10 != 0) {
            leaf->previous_10
                ->next_14 = leaf->next_14;
        } else {
            middle->child_0c = leaf->next_14;
        }
        if (leaf->next_14 != 0) {
            leaf->next_14
                ->previous_10 = leaf->previous_10;
        }
    }

    ft_render_free_memory_if_nonzero((unsigned long)leaf);
}

/* Origine : 0x0051FF58 g_FtRendererRegistryLookupByOffset51FF58. */
FtAddress32 g_render_registry_row_buckets[FT_RENDER_REGISTRY_ROW_BUCKETS];

/* Origine : 0x00520370 g_FtResourceNameHashTableByOffset520370. */
FtHashTableState g_render_resource_name_hash_table;

/* Origine : 0x004BACE4 g_FtSignedSquareLookupCenterPointer. */
FtAddress32 g_render_signed_square_lookup_center_pointer = 0;
/* Origine : 0x004BACE8 g_FtQuantizedPaletteInitializationPending. */
int32_t g_render_quantized_palette_initialization_pending = 1;
/* Origine : 0x004BACEC g_FtRendererResourceConversionPending. */
int32_t g_render_resource_conversion_pending = 0;

/* Origine : 0x0051AAE0 g_FtDefaultResourceRecord. */
FtDefaultResourceRecord g_render_default_resource_record;

/* Default renderer descriptor (index 0); the block keeps the name of its
 * first word. */
/* Origine : 0x0051FB88 g_FtDefaultRendererResourceNamePointer. */
FtCopiedRendererResourceDescriptor g_render_default_renderer_resource_name_pointer;

/* Check all remaining record and table offsets with the historical compiler. */


/* Origine : 0x00461B90 FreeAlignedMemory. */
/* Free the allocation base stored immediately before the aligned pointer. */
void ft_render_free_aligned_memory(unsigned long aligned_allocation)
{
    unsigned long *allocation = (unsigned long *)aligned_allocation;
    ft_render_free_memory_if_nonzero(allocation[-1]);
}

/* Origine : 0x00461BB0 RendererResourceCallbackImplByOffset461BB0. */
long ft_render_resource_callback_returns_zero(unsigned long value)
{
    (void)value;
    return 0;
}

/* ---- Resource file selection and parsers, 0x00461BC0..0x00462240. */

/* Origine : 0x00461BC0 LoadRendererResourceFileByExtension. */
/*
 * Loads a renderer resource file, selects a parser from the filename
 * extension, copies the five resulting allocation handles to the caller, and
 * releases the loaded file buffer.
 *
 * Parameters:
 *   out_allocations: destination for five renderer allocation handles.
 *   file_name: resource path whose extension selects the parser.
 *   renderer_arg_a: forwarded parser argument.
 *   renderer_arg_b: forwarded parser argument.
 *   renderer_arg_c: forwarded parser argument.
 * Returns: out_allocations.
 */
FtFiveAllocationRecord *ft_render_load_renderer_resource_file_by_extension(
    FtFiveAllocationRecord *out_allocations,
    const char *file_name,
    unsigned long renderer_arg_a,
    unsigned long renderer_arg_b,
    unsigned long renderer_arg_c)
{
    FtAddress32 loaded_file;
    FtFiveAllocationRecord result;
    FtFiveAllocationRecord fallback;
    FtFiveAllocationRecord parsed;
    unsigned long format;
    long index;
    long extension_offset;
    const char *extension;

    format = 0;
    ft_render_load_file_with_path_prefix(file_name, "", &loaded_file);

    for (index = 0; index < 512; ++index) {
        if (file_name[index] == '\0') {
            break;
        }
        if (file_name[index] == '.') {
            extension_offset = index + 1;
        }
    }

    extension = file_name + extension_offset;
    if (strcmpi("geo", extension) == 0) {
        format = 1;
    }
    if (strcmpi("tmp", extension) == 0) {
        format = 3;
    }
    if (strcmpi("3ds", extension) == 0) {
        format = 4;
    }
    if (strcmpi("l3d", extension) == 0) {
        format = 5;
    }

    if (format != 0) {
        result = *ft_render_parse_renderer_resource_by_format(&parsed, format, loaded_file,
                                                renderer_arg_a, renderer_arg_b, renderer_arg_c);
    } else {
        ft_render_initialize_five_allocation_records(&result, &fallback);
    }

    ft_render_free_memory_if_nonzero(loaded_file);
    *out_allocations = result;
    return out_allocations;
}

/* Origine : 0x00461CD0 ParseRendererResourceByFormat. */
/* Parse formats 1/3/4/5; other formats return the initialized empty result.
 * Parameters: output 20-byte record, format, source and three forwarded DWORDs.
 * Returns: output pointer. Transform receives arg_a and arg_b in every case. */
FtFiveAllocationRecord *ft_render_parse_renderer_resource_by_format(
    FtFiveAllocationRecord *out_allocations,
    unsigned long format,
    unsigned long source,
    unsigned long arg_a,
    unsigned long arg_b,
    unsigned long arg_c)
{
    FtFiveAllocationRecord allocations;
    FtFiveAllocationRecord counts;

    ft_render_initialize_five_allocation_records(&allocations, &counts);
    switch (format) {
    case 1:
        allocations = ft_render_parse_renderer_resource_text_block((char *)source, arg_a, arg_b);
        ft_render_transform_resource_lookup_index_lists((FtResourceIndexArraySet *)&allocations, (FtResourceIndexCountSet *)&counts, (const FtDoubleVector3 *)arg_a, (const FtIntVector3 *)arg_b);
        *out_allocations = allocations;
        return out_allocations;
    case 3:
        allocations = ft_render_deserialize_indexed_mesh_resources((void *)source, arg_a, arg_b, arg_c);
        ft_render_transform_resource_lookup_index_lists((FtResourceIndexArraySet *)&allocations, (FtResourceIndexCountSet *)&counts, (const FtDoubleVector3 *)arg_a, (const FtIntVector3 *)arg_b);
        *out_allocations = allocations;
        return out_allocations;
    case 4:
        allocations = ft_render_parse_ds_chunk_stream(source, arg_c, arg_a, arg_b);
        ft_render_transform_resource_lookup_index_lists((FtResourceIndexArraySet *)&allocations, (FtResourceIndexCountSet *)&counts, (const FtDoubleVector3 *)arg_a, (const FtIntVector3 *)arg_b);
        *out_allocations = allocations;
        return out_allocations;
    case 5:
        allocations = ft_l3d_parse_l3d_resource_file(source, arg_c, arg_a, arg_b);
        ft_render_transform_resource_lookup_index_lists((FtResourceIndexArraySet *)&allocations, (FtResourceIndexCountSet *)&counts, (const FtDoubleVector3 *)arg_a, (const FtIntVector3 *)arg_b);
        *out_allocations = allocations;
        return out_allocations;
    default:
        *out_allocations = allocations;
        return out_allocations;
    }
}

/* Origine : 0x00461E90 TransformResourceLookupIndexLists. */
/* Offset the lookup records listed in the primary index list, or create one
 * record per secondary index when there is no primary list. */
void ft_render_transform_resource_lookup_index_lists(
    FtResourceIndexArraySet *array_set,
    FtResourceIndexCountSet *count_set,
    const FtDoubleVector3 *double_offset,
    const FtIntVector3 *integer_offset)
{
    long *primary_indices;
    long *secondary_indices;
    FtResourceLookupRecord record;
    FtIntVector3 *record_position;
    FtDoubleVector3 *record_origin;
    long new_index;

    primary_indices = (long *)array_set->arrays[2];
    secondary_indices = (long *)array_set->arrays[3];
    if (double_offset == 0) return;

    /* The record holds three doubles at +0 and three integers at +0x18. */
    record_origin = (FtDoubleVector3 *)&record.position;
    record_position = (FtIntVector3 *)&record.secondary;

    if (primary_indices == 0) {
        if (secondary_indices != 0 && *secondary_indices != 0) {
            do {
                ft_render_get_resource_lookup_record_by_index(&record, 0);
                record.resource_index = (uint32_t)*secondary_indices++;
                *record_position = *integer_offset;
                *record_origin = *double_offset;
                new_index = ft_render_update_resource_lookup_record_slot(&record, 0);
                ft_render_append_dword_to_growable_array(&array_set->arrays[2], &count_set->counts[2],
                                           (uint32_t)new_index);
            } while (*secondary_indices != 0);
        }
        /* The terminator is appended even when the secondary list is empty. */
        ft_render_append_dword_to_growable_array(&array_set->arrays[2], &count_set->counts[2], 0);
        return;
    }

    while (*primary_indices != 0) {
        ft_render_get_resource_lookup_record_by_index(&record, *primary_indices);
        record_position->x += integer_offset->x;
        record_position->y += integer_offset->y;
        record_position->z += integer_offset->z;
        record_origin->x += double_offset->x;
        record_origin->y += double_offset->y;
        record_origin->z += double_offset->z;
        ft_render_update_resource_lookup_record_slot(&record, *primary_indices);
        ++primary_indices;
    }
}

/* Origine : 0x00461FD0 ParseRendererResourceTextBlock. */
/* Parse a text mesh: a vertex count, the vertices (scaled by 1000) and the
 * triangle lines, then store the resulting renderer record. */
FtFiveAllocationRecord ft_render_parse_renderer_resource_text_block(
    char *text,
    uint32_t unused3,
    uint32_t unused4)
{
    int32_t triple_count;
    float f0;
    float f1;
    float f2;
    int32_t entry_a;
    int32_t entry_b;
    int32_t entry_c;
    FtFiveAllocationRecord allocations;
    int32_t ignored_entry_id;
    FtFiveAllocationRecord counts;
    FtRendererResourceRecord record;
    char *line;
    FtSizedPayload *payload;
    int32_t renderer_slot;
    int32_t index;

    ft_render_initialize_five_allocation_records(&allocations, &counts);

    line = ft_render_find_next_text_line(text);
    sscanf(line, "%d", &triple_count);
    line = ft_render_find_next_text_line(line);

    if (triple_count < 100) {
        ft_render_initialize_resource_record_by_variant(&record, 5);
    } else if (triple_count < 10000) {
        ft_render_initialize_resource_record_by_variant(&record, 6);
    } else if (triple_count < 100000) {
        ft_render_initialize_resource_record_by_variant(&record, 7);
    } else {
        return allocations;
    }

    payload = (FtSizedPayload *)record.payload_38;

    index = 0;
    while (index < triple_count) {
        if (line == 0) {
            ft_render_release_resource_record_payload_allocations(&record);
            return allocations;
        }
        sscanf(line, "%f %f %f", &f0, &f1, &f2);
        line = ft_render_find_next_text_line(line);
        payload->float_triples_04[index].x = f0 * 1000.0f;
        payload->float_triples_04[index].y = f1 * 1000.0f;
        payload->float_triples_04[index].z = f2 * 1000.0f;
        ++index;
    }

    payload->count_00 = triple_count;

    index = 0;
    while (line != 0) {
        sscanf(line, "%d %d %d %d", &ignored_entry_id, &entry_a, &entry_b, &entry_c);
        line = ft_render_find_next_text_line(line);
        payload->entries_10[index].kind = 3;
        payload->entries_10[index].a = entry_a;
        payload->entries_10[index].b = entry_b;
        payload->entries_10[index].c = entry_c;
        ++index;
    }

    payload->count_0c = index + 1;

    renderer_slot = ft_render_store_renderer_resource_record((FtAddress32)&record, 0);
    if (renderer_slot != 0) {
        ft_render_append_dword_to_growable_array(&allocations.allocations[3], (long *)&counts.allocations[3],
                                   (uint32_t)renderer_slot);
    }
    ft_render_append_dword_to_growable_array(&allocations.allocations[3], (long *)&counts.allocations[3], 0);

    ft_render_release_resource_record_payload_allocations(&record);
    return allocations;
}

/* Origine : 0x00462200 FindNextTextLine. */
/* Returns the start of the next non-empty line, or zero at the end. */
char *ft_render_find_next_text_line(char *text)
{
    int32_t offset;
    uint8_t character;

    offset = 0;
    do {
        character = (uint8_t)text[offset];
        ++offset;
    } while (character != '\n' && character != '\r');
    if (character == '\0') {
        return 0;
    }
    --offset;
    do {
        ++offset;
        character = (uint8_t)text[offset];
        if (character == '\0') {
            return 0;
        }
    } while (character == '\n' || character == '\r');
    return text + offset;
}

/* Origine : 0x00462240 DeserializeIndexedMeshResources. */
/* Read the binary mesh records of a resource stream: per object a vertex
 * count, a face count, the vertices with their texture coordinates, then the
 * faces with their texture name. Returns the five allocation lists. */
FtFiveAllocationRecord ft_render_deserialize_indexed_mesh_resources(void *input, unsigned long arg3, unsigned long arg4, unsigned long context)
{
    FtFiveAllocationRecord allocations;
    FtFiveAllocationRecord counts;
    FtRendererResourceRecord resource;
    FtSizedPayload *mesh;
    FtUvPair *uv_pairs;
    FtUvPair *uv_entry;
    float *face_uv;
    const unsigned char *stream;
    long object_count;
    long object_index;
    long vertex_count;
    long face_count;
    long index;
    long first;
    long second;
    long third;
    long handle;

    stream = (const unsigned char *)input;
    ft_render_initialize_five_allocation_records(&allocations, &counts);
    object_count = *(const long *)stream;
    stream += 4;

    for (object_index = 0; object_index < object_count; ++object_index) {
        vertex_count = *(const long *)stream;
        stream += 4;
        face_count = *(const long *)stream;
        stream += 4;

        if (vertex_count < 50) {
            ft_render_initialize_resource_record_by_variant(&resource, 5);
        } else if (vertex_count < 5000) {
            ft_render_initialize_resource_record_by_variant(&resource, 6);
        } else if (vertex_count < 50000) {
            ft_render_initialize_resource_record_by_variant(&resource, 7);
        } else {
            return allocations;
        }

        mesh = (FtSizedPayload *)resource.payload_38;
        uv_pairs = (FtUvPair *)ft_render_allocate_memory_if_nonzero(vertex_count << 3);

        /* Vertices: three integer coordinates, then U and V (V flipped),
         * kept as 16.16 fixed point until the faces are read. */
        for (index = 0; index < vertex_count; ++index) {
            mesh->float_triples_04[index].x = (float)*(const long *)stream;
            stream += 4;
            mesh->float_triples_04[index].y = (float)*(const long *)stream;
            stream += 4;
            mesh->float_triples_04[index].z = (float)*(const long *)stream;
            stream += 4;
            uv_pairs[index].u = (long)(*(const float *)stream * 65535.0f);
            stream += 4;
            uv_pairs[index].v = (long)((1.0f - *(const float *)stream) * 65535.0f);
            stream += 4;
        }

        mesh->count_00 = vertex_count;
        for (index = 0; index < face_count; ++index) {
            first = *(const long *)stream;
            second = *(const long *)(stream + 4);
            third = *(const long *)(stream + 8);
            stream += 12;

            mesh->entries_10[index].kind = 3;
            mesh->entries_10[index].a = first;
            mesh->entries_10[index].b = second;
            mesh->entries_10[index].c = third;

            face_uv = (float *)mesh->array_14 + index * 6;
            uv_entry = &uv_pairs[first];
            face_uv[0] = (float)uv_entry->u * (1.0f / 65536.0f);
            face_uv[1] = (float)uv_entry->v * (1.0f / 65536.0f);
            uv_entry = &uv_pairs[second];
            face_uv[2] = (float)uv_entry->u * (1.0f / 65536.0f);
            face_uv[3] = (float)uv_entry->v * (1.0f / 65536.0f);
            uv_entry = &uv_pairs[third];
            face_uv[4] = (float)uv_entry->u * (1.0f / 65536.0f);
            face_uv[5] = (float)uv_entry->v * (1.0f / 65536.0f);

            /* Texture name, NUL-terminated. */
            handle = ft_render_find_resource_record_by_name((const char *)stream);
            if (handle == 0) {
                handle = ft_render_load_and_register_texture_resource((const char *)stream, (void *)context,
                                                        &allocations, &counts);
            }
            ((long *)mesh->array_1c)[index] = handle;
            while (*stream != 0) ++stream;
            ++stream;
        }

        ft_render_free_memory_if_nonzero((FtAddress32)uv_pairs);
        mesh->count_0c = face_count;
        handle = ft_render_store_renderer_resource_record((FtAddress32)&resource, 0);
        if (handle != 0) {
            ft_render_append_dword_to_growable_array(&allocations.allocations[3], (long *)&counts.allocations[3], handle);
        }
        ft_render_release_resource_record_payload_allocations(&resource);
    }

    ft_render_append_dword_to_growable_array(&allocations.allocations[1], (long *)&counts.allocations[1], 0);
    ft_render_append_dword_to_growable_array(&allocations.allocations[4], (long *)&counts.allocations[4], 0);
    ft_render_append_dword_to_growable_array(&allocations.allocations[3], (long *)&counts.allocations[3], 0);
    return allocations;
}

/* ---- 3DS stream parsing, texture registration and file loading, 0x00462570..0x004636B0. */

/* État du lecteur de fichiers 3DS (ft_render_parse_ds_chunks), variables statiques à l'origine :
 * instance en cours (bloc 0xB013), indice de boucle, matrice 3x3 du maillage en cours (bloc 0x4160,
 * mesh_matrix_<ligne><colonne>), ressource courante (maillage, texture ou nœud), coordonnée y du
 * pivot, dernière valeur lue, nom lu, parcours des listes de maillages et de matériaux, résultat
 * de l'enregistrement de l'instance. */

/* Origine : 0x0051AAA8 g_FtObservedAbsoluteData_0051AAA8. */
Ft3dsInstanceLookup g_fmt_ds_instance_lookup;


/* Origine : 0x0051AAD8 g_FtObservedAbsoluteData_0051AAD8. */
long g_fmt_ds_loop_index;

/* Origine : 0x0051AB3C g_FtObservedAbsoluteData_0051AB3C. */
float g_fmt_ds_mesh_matrix_21;
/* Origine : 0x0051AB40 g_FtObservedAbsoluteData_0051AB3C. */
long g_fmt_ds_lookup_result;

/* Origine : 0x0051FB68 g_FtObservedAbsoluteData_0051FB68. */
float g_fmt_ds_mesh_matrix_20;

/* Origine : 0x0051FB78 g_FtObservedAbsoluteData_0051FB78. */
long g_fmt_ds_current_handle;

/* Origine : 0x0051FB80 g_FtObservedAbsoluteData_0051FB80. */
float g_fmt_ds_pivot_y;

/* Origine : 0x0051FBF4 g_FtObservedAbsoluteData_0051FBF4. */
float g_fmt_ds_mesh_matrix_02;
/* Origine : 0x0051FBF8 g_FtObservedAbsoluteData_0051FBF4. */
long g_fmt_ds_read_value;

/* Origine : 0x0051FCD4 g_Ft3dsChunkCursor. */
FtAddress32 g_render_ds_chunk_cursor;

/* Origine : 0x0051FD28 g_FtOpaqueZeroFillRegion_0051FD28. */
uint8_t g_fmt_ds_name_buffer[256];

/* Origine : 0x0051FE4C g_FtObservedAbsoluteData_0051FE4C. */
float g_fmt_ds_mesh_matrix_00;

/* Origine : 0x0051FE94 g_FtObservedAbsoluteData_0051FE94. */
float g_fmt_ds_mesh_matrix_22;

/* Origine : 0x0051FEA8 g_FtObservedAbsoluteData_0051FEA8. */
float g_fmt_ds_mesh_matrix_11;

/* Origine : 0x0052035C g_FtObservedAbsoluteData_0052035C. */
Ft3dsMeshNode *g_fmt_ds_mesh_list_walk;

/* Origine : 0x0052039C g_FtObservedAbsoluteData_0052039C. */
Ft3dsMaterialNode *g_fmt_ds_material_list_walk;

/* Origine : 0x005203B0 g_FtObservedAbsoluteData_005203B0. */
float g_fmt_ds_mesh_matrix_12;

extern uint32_t g_fmt_ds_parse_result_values[219];
extern FtAddress32 g_fmt_ds_primary_list_insert_cursor;
extern FtAddress32 g_fmt_ds_secondary_list_insert_cursor;
extern uint32_t g_fmt_ds_parser_scratch_values[22];
extern FtAddress32 g_fmt_ds_chunk_end;

extern FtAddress32 g_fmt_ds_primary_list_head;
extern FtAddress32 g_fmt_ds_secondary_list_head;
#define FT_3DS_RESULT g_fmt_ds_parse_result_values
#define FT_3DS_PRIMARY_CURSOR g_fmt_ds_primary_list_insert_cursor
#define FT_3DS_SECONDARY_CURSOR g_fmt_ds_secondary_list_insert_cursor
#define FT_3DS_SCRATCH g_fmt_ds_parser_scratch_values
#define FT_3DS_CHUNK_CURSOR g_render_ds_chunk_cursor
#define FT_3DS_CHUNK_END g_fmt_ds_chunk_end
#define FT_3DS_RESOURCE_SCRATCH g_fmt_ds_parser_resource_scratch
#define FT_3DS_PRIMARY_HEAD g_fmt_ds_primary_list_head
#define FT_3DS_SECONDARY_HEAD g_fmt_ds_secondary_list_head



void ft_render_parse_ds_chunks(void);

/* Origine : 0x00462570 Parse3dsChunkStream. */
FtFiveAllocationRecord ft_render_parse_ds_chunk_stream(
    FtAddress32 chunk_cursor, FtAddress32 chunk_end,
    uint32_t unused_08, uint32_t unused_0c)
{
    Ft3dsMeshAllocationNode *primary;
    Ft3dsMaterialAllocationNode *secondary;
    FtAddress32 next;
    FtAddress32 zero;

    (void)unused_08;
    (void)unused_0c;
    zero = 0;
    FT_3DS_RESULT[0] = zero;
    FT_3DS_RESULT[1] = zero;
    FT_3DS_RESULT[2] = zero;
    FT_3DS_RESULT[3] = zero;
    FT_3DS_RESULT[4] = zero;
    FT_3DS_SCRATCH[0] = zero;
    FT_3DS_SCRATCH[1] = zero;
    FT_3DS_SCRATCH[2] = zero;
    FT_3DS_SCRATCH[3] = zero;
    FT_3DS_SCRATCH[4] = zero;
    FT_3DS_CHUNK_CURSOR = chunk_cursor;
    FT_3DS_CHUNK_END = chunk_end;
    FT_3DS_PRIMARY_HEAD = zero;
    FT_3DS_SECONDARY_HEAD = zero;
    FT_3DS_PRIMARY_CURSOR = (FtAddress32)(uintptr_t)&FT_3DS_PRIMARY_HEAD;
    FT_3DS_SECONDARY_CURSOR = (FtAddress32)(uintptr_t)&FT_3DS_SECONDARY_HEAD;

    ft_render_initialize_resource_record_by_variant(&FT_3DS_RESOURCE_SCRATCH, 7);
    ft_render_parse_ds_chunks();
    ft_render_release_resource_record_payload_allocations(&FT_3DS_RESOURCE_SCRATCH);

    if ((primary = (Ft3dsMeshAllocationNode *)(uintptr_t)FT_3DS_PRIMARY_HEAD) !=
            (Ft3dsMeshAllocationNode *)(uintptr_t)zero) {
        do {
        free((void *)(uintptr_t)primary->allocation);
        next = primary->next;
        free(primary);
        primary = (Ft3dsMeshAllocationNode *)(uintptr_t)next;
        } while (next != 0);
    }
    secondary = (Ft3dsMaterialAllocationNode *)(uintptr_t)FT_3DS_SECONDARY_HEAD;
    if (secondary != 0) {
        do {
        free((void *)(uintptr_t)secondary->allocation);
        next = secondary->next;
        free(secondary);
        secondary = (Ft3dsMaterialAllocationNode *)(uintptr_t)next;
        } while (next != 0);
    }
    return *(FtFiveAllocationRecord *)(void *)FT_3DS_RESULT;
}


extern FtAddress32 g_render_ds_chunk_cursor;
extern FtAddress32 g_fmt_ds_chunk_end;
extern long g_fmt_ds_loop_index;
extern float g_fmt_ds_mesh_matrix_02;
extern long g_fmt_ds_read_value;
extern long g_fmt_ds_current_handle;
extern FtAddress32 g_fmt_ds_primary_list_insert_cursor;
extern FtAddress32 g_fmt_ds_secondary_list_insert_cursor;
extern FtAddress32 g_fmt_ds_primary_list_head;
extern FtAddress32 g_fmt_ds_secondary_list_head;
extern Ft3dsMeshNode *g_fmt_ds_mesh_list_walk;
extern Ft3dsMaterialNode *g_fmt_ds_material_list_walk;
extern uint8_t g_FtObservedAbsoluteData_0051FEF0[];
extern Ft3dsName g_fmt_ds_name_buffer;
extern Ft3dsResourceScratch g_fmt_ds_parser_resource_scratch;


extern float g_fmt_ds_mesh_matrix_00;
extern float g_fmt_ds_mesh_matrix_11;
extern float g_fmt_ds_mesh_matrix_12;
extern float g_fmt_ds_mesh_matrix_20;
extern float g_fmt_ds_mesh_matrix_21;
extern long g_fmt_ds_lookup_result;
extern float g_fmt_ds_mesh_matrix_22;
extern float g_fmt_ds_pivot_y;
extern uint8_t g_FtObservedAbsoluteData_0051AA80[36];
extern Ft3dsInstanceLookup g_fmt_ds_instance_lookup;

#define FT_CURSOR (*(unsigned char * *)(void *)((unsigned char *)&g_render_ds_chunk_cursor + 0))
#define FT_CHUNK_END (*(char * *)(void *)((unsigned char *)&g_fmt_ds_chunk_end + 0))
#define FT_INDEX (g_fmt_ds_loop_index)
#define FT_BYTE_VALUE (g_fmt_ds_read_value)
#define FT_HANDLE (g_fmt_ds_current_handle)
#define FT_PRIMARY_CURSOR (*(Ft3dsMeshNode ** *)(void *)((unsigned char *)&g_fmt_ds_primary_list_insert_cursor + 0))
#define FT_SECONDARY_CURSOR (*(Ft3dsMaterialNode ** *)(void *)((unsigned char *)&g_fmt_ds_secondary_list_insert_cursor + 0))
#define FT_PRIMARY_HEAD (*(Ft3dsMeshNode * *)(void *)((unsigned char *)&g_fmt_ds_primary_list_head + 0))
#define FT_SECONDARY_HEAD (*(Ft3dsMaterialNode * *)(void *)((unsigned char *)&g_fmt_ds_secondary_list_head + 0))
#define FT_PRIMARY_WALK (g_fmt_ds_mesh_list_walk)
#define FT_SECONDARY_WALK (g_fmt_ds_material_list_walk)
/* Native pointer at command-buffer +16; storage remains in its existing owner. */
extern Ft3dsMesh *g_gfx_ds_current_mesh;
#define FT_MESH g_gfx_ds_current_mesh
#define FT_TEXCOORDS (*(unsigned long * *)(void *)((unsigned char *)&g_render_command_buffer + 48))
#define FT_FACTOR (*(float *)(void *)((unsigned char *)&g_render_command_buffer + 20))
#define FT_MATERIAL (*(long *)(void *)((unsigned char *)&g_FtObservedAbsoluteData_0051FEF0 + 92))
#define FT_FACE_INDEX (*(long *)(void *)((unsigned char *)&g_FtObservedAbsoluteData_0051FEF0 + 100))
#define FT_NAME (g_fmt_ds_name_buffer)
#define FT_RESOURCE (*(Ft3dsResourceScratch *)(void *)((unsigned char *)&g_fmt_ds_parser_resource_scratch + 0))
#define FT_RESULT (*(Ft3dsWords5 *)(void *)((unsigned char *)&g_fmt_ds_parse_result_values + 0))
#define FT_COUNTS (*(Ft3dsWords5 *)(void *)((unsigned char *)&g_fmt_ds_parser_scratch_values + 0))
#define FT_MATRIX_00 (g_fmt_ds_mesh_matrix_00)
#define FT_MATRIX_01 (*(float *)(void *)((unsigned char *)&g_FtObservedAbsoluteData_0051FEF0 + 88))
#define FT_MATRIX_02 (g_fmt_ds_mesh_matrix_02)
#define FT_MATRIX_10 (*(float *)(void *)((unsigned char *)&g_render_command_buffer + 52))
#define FT_MATRIX_11 (g_fmt_ds_mesh_matrix_11)
#define FT_MATRIX_12 (g_fmt_ds_mesh_matrix_12)
#define FT_MATRIX_20 (g_fmt_ds_mesh_matrix_20)
#define FT_MATRIX_21 (g_fmt_ds_mesh_matrix_21)
#define FT_MATRIX_22 (g_fmt_ds_mesh_matrix_22)
#define FT_X (*(float *)(void *)((unsigned char *)&g_FtObservedAbsoluteData_0051FEF0 + 96))
#define FT_Y (g_fmt_ds_pivot_y)
#define FT_Z (*(float *)(void *)((unsigned char *)&g_FtObservedAbsoluteData_0051AA80 + 32))
#define FT_LOOKUP_X (g_fmt_ds_instance_lookup.record.position.x)
#define FT_LOOKUP_Y (g_fmt_ds_instance_lookup.record.position.y)
#define FT_LOOKUP_Z (g_fmt_ds_instance_lookup.record.position.z)
#define FT_LOOKUP_18 (g_fmt_ds_instance_lookup.record.secondary.values[0])
#define FT_LOOKUP_1C (g_fmt_ds_instance_lookup.record.secondary.values[1])
#define FT_LOOKUP_20 (g_fmt_ds_instance_lookup.record.secondary.values[2])
#define FT_LOOKUP_HANDLE (g_fmt_ds_instance_lookup.record.resource_index)
#define FT_LOOKUP_RESULT (g_fmt_ds_lookup_result)

extern unsigned char ft_render_read_next_ds_byte(void);
extern unsigned short ft_render_read_next_ds_word(void);
extern unsigned long ft_render_read_next_ds_dword(void);
extern float ft_render_read_next_ds_float(void);
extern long ft_render_store_renderer_resource_record(FtAddress32 source, long slot);
extern void ft_render_append_dword_to_growable_array(FtAddress32 *allocation,long *count,unsigned long value);
extern long ft_render_load_and_register_indexed_texture_resource(const char *name,const char *prefix,FtAddress32 *allocations,long *counts);

/* Origine : 0x00462670 Parse3dsChunks. */
/* Parameters: none. Consumes one chunk and leaves the shared cursor at its end.
 * Mesh, material and node chunks recurse through the same shared scratch state.
 */
void ft_render_parse_ds_chunks(void)
{
    /* Local order preserves EDI=start and ESI=size in the original prologue.
     * Inline chunk bounds keep the container cases after the mesh/name cases. */
    unsigned long size;
    unsigned char *start;
    unsigned char *texture_name;
    unsigned short kind;
    /* Retained declaration preserves the following texture-loader codegen. */
    char byte_value;
    long converted;

    start=FT_CURSOR;
    kind=ft_render_read_next_ds_word();
    size=ft_render_read_next_ds_dword();
    switch (kind) {
    case 0x4000:
        FT_INDEX=0;
        do {
            FT_BYTE_VALUE=(char)(FT_NAME[FT_INDEX++]=ft_render_read_next_ds_byte());
        } while (FT_BYTE_VALUE!=0);
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    case 0x4100:
        FT_RESOURCE.words[1]=0;
        FT_RESOURCE.words[2]=0;
        FT_MESH=(Ft3dsMesh *)(uintptr_t)FT_RESOURCE.words[14];
        FT_MESH->face_count=0;
        FT_MESH->vertex_count=0;
        *(unsigned long *)(void *)&FT_MATRIX_00=0x3F800000UL;
        *(unsigned long *)(void *)&FT_MATRIX_01=0;
        *(unsigned long *)(void *)&FT_MATRIX_02=0;
        *(unsigned long *)(void *)&FT_MATRIX_10=0;
        *(unsigned long *)(void *)&FT_MATRIX_11=0x3F800000UL;
        *(unsigned long *)(void *)&FT_MATRIX_12=0;
        *(unsigned long *)(void *)&FT_MATRIX_20=0;
        *(unsigned long *)(void *)&FT_MATRIX_21=0;
        *(unsigned long *)(void *)&FT_MATRIX_22=0x3F800000UL;
        FT_TEXCOORDS=0;
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        if (FT_MESH->face_count==0 || FT_MESH->vertex_count==0) break;
        FT_HANDLE=ft_render_store_renderer_resource_record((FtAddress32)(uintptr_t)&FT_RESOURCE,0);
        if (FT_HANDLE==0) break;
        ft_render_append_dword_to_growable_array(&FT_RESULT[3],(long *)&FT_COUNTS[3],FT_HANDLE);
        *FT_PRIMARY_CURSOR=(Ft3dsMeshNode *)calloc(48,1);
        FT_INDEX=0;
        while (FT_NAME[FT_INDEX]!=0) ++FT_INDEX;
        (*FT_PRIMARY_CURSOR)->name=(char *)calloc(FT_INDEX+1,1);
        while (FT_INDEX>=0) {
            (*FT_PRIMARY_CURSOR)->name[FT_INDEX]=FT_NAME[FT_INDEX];
            --FT_INDEX;
        }
        (*FT_PRIMARY_CURSOR)->handle=FT_HANDLE;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[0]=*(unsigned long *)(void *)&FT_MATRIX_00;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[1]=*(unsigned long *)(void *)&FT_MATRIX_01;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[2]=*(unsigned long *)(void *)&FT_MATRIX_02;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[3]=*(unsigned long *)(void *)&FT_MATRIX_10;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[4]=*(unsigned long *)(void *)&FT_MATRIX_11;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[5]=*(unsigned long *)(void *)&FT_MATRIX_12;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[6]=*(unsigned long *)(void *)&FT_MATRIX_20;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[7]=*(unsigned long *)(void *)&FT_MATRIX_21;
        *(unsigned long *)(void *)&(*FT_PRIMARY_CURSOR)->matrix[8]=*(unsigned long *)(void *)&FT_MATRIX_22;
        (*FT_PRIMARY_CURSOR)->next=0;
        FT_PRIMARY_CURSOR=&(*FT_PRIMARY_CURSOR)->next;
        break;
    case 0x4110:
        FT_MESH->vertex_count=ft_render_read_next_ds_word();
        FT_INDEX=0;
        while (FT_MESH->vertex_count>FT_INDEX) {
            FT_MESH->materials[FT_INDEX]=0;
            FT_MESH->vertices[3*FT_INDEX]=ft_render_read_next_ds_float();
            FT_MESH->vertices[3*FT_INDEX+1]=ft_render_read_next_ds_float();
            FT_MESH->vertices[3*FT_INDEX+2]=ft_render_read_next_ds_float();
            ++FT_INDEX;
        }
        FT_MATERIAL=0;
        break;
    case 0x4120:
        FT_MESH->face_count=ft_render_read_next_ds_word();
        FT_INDEX=0;
        while (FT_MESH->face_count>FT_INDEX) {
            FT_MESH->faces[FT_INDEX].count=3;
            FT_MESH->faces[FT_INDEX].vertices[0]=ft_render_read_next_ds_word();
            FT_MESH->faces[FT_INDEX].vertices[1]=ft_render_read_next_ds_word();
            FT_MESH->faces[FT_INDEX].vertices[2]=ft_render_read_next_ds_word();
            FT_FACE_INDEX=ft_render_read_next_ds_word();
            if (FT_TEXCOORDS==0) {
                ((float *)FT_MESH->texcoords)[6*FT_INDEX+0]=0.999998987f;
                ((float *)FT_MESH->texcoords)[6*FT_INDEX+1]=0.999998987f;
                ((float *)FT_MESH->texcoords)[6*FT_INDEX+2]=0.0f;
                ((float *)FT_MESH->texcoords)[6*FT_INDEX+3]=0.999998987f;
                ((float *)FT_MESH->texcoords)[6*FT_INDEX+4]=0.0f;
                ((float *)FT_MESH->texcoords)[6*FT_INDEX+5]=0.0f;
            } else {
                FT_MESH->texcoords[6*FT_INDEX+0]=FT_TEXCOORDS[2*FT_MESH->faces[FT_INDEX].vertices[0]+0];
                FT_MESH->texcoords[6*FT_INDEX+1]=FT_TEXCOORDS[2*FT_MESH->faces[FT_INDEX].vertices[0]+1];
                FT_MESH->texcoords[6*FT_INDEX+2]=FT_TEXCOORDS[2*FT_MESH->faces[FT_INDEX].vertices[1]+0];
                FT_MESH->texcoords[6*FT_INDEX+3]=FT_TEXCOORDS[2*FT_MESH->faces[FT_INDEX].vertices[1]+1];
                FT_MESH->texcoords[6*FT_INDEX+4]=FT_TEXCOORDS[2*FT_MESH->faces[FT_INDEX].vertices[2]+0];
                FT_MESH->texcoords[6*FT_INDEX+5]=FT_TEXCOORDS[2*FT_MESH->faces[FT_INDEX].vertices[2]+1];
            }
            ++FT_INDEX;
        }
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    case 0x4130:
        FT_SECONDARY_WALK=FT_SECONDARY_HEAD;
        while (FT_SECONDARY_WALK!=0) {
            if (strcmp(FT_SECONDARY_WALK->name,(char *)FT_CURSOR)==0) {
                FT_MATERIAL=FT_SECONDARY_WALK->handle;
                *(unsigned long *)(void *)&FT_FACTOR=*(unsigned long *)(void *)&FT_SECONDARY_WALK->factor;
                break;
            }
            FT_SECONDARY_WALK=FT_SECONDARY_WALK->next;
        }
        while (*FT_CURSOR!=0) ++FT_CURSOR;
        ++FT_CURSOR;
        FT_BYTE_VALUE=ft_render_read_next_ds_word();
        FT_INDEX=0;
        if (FT_INDEX<FT_BYTE_VALUE) do {
            FT_FACE_INDEX=ft_render_read_next_ds_word();
            FT_MESH->materials[FT_FACE_INDEX]=FT_MATERIAL;
            ++FT_INDEX;
        } while (FT_INDEX<FT_BYTE_VALUE);
        break;
    case 0x4140:
        ft_render_read_next_ds_word();
        FT_TEXCOORDS=(unsigned long *)FT_CURSOR;
        break;
    case 0x4160:
        FT_MATRIX_00=ft_render_read_next_ds_float();
        FT_MATRIX_01=ft_render_read_next_ds_float();
        FT_MATRIX_02=ft_render_read_next_ds_float();
        FT_MATRIX_10=ft_render_read_next_ds_float();
        FT_MATRIX_11=ft_render_read_next_ds_float();
        FT_MATRIX_12=ft_render_read_next_ds_float();
        FT_MATRIX_20=ft_render_read_next_ds_float();
        FT_MATRIX_21=ft_render_read_next_ds_float();
        FT_MATRIX_22=ft_render_read_next_ds_float();
        break;
    case 0xA000:
        FT_INDEX=0;
        do {
            FT_BYTE_VALUE=(char)(FT_NAME[FT_INDEX++]=ft_render_read_next_ds_byte());
        } while (FT_BYTE_VALUE!=0);
        break;
    case 0xA100:
        FT_INDEX=ft_render_read_next_ds_word();
        break;
    case 0xA300:
        /* Original keeps this base across the scans for the last two writes. */
        texture_name=FT_CURSOR;
        FT_INDEX=0;
        while (FT_CURSOR[FT_INDEX]!=0) ++FT_INDEX;
        /* Preserve the original backward search, including its assumed dot. */
        while (FT_CURSOR[FT_INDEX]!='.' || FT_INDEX<=0) --FT_INDEX;
        if (FT_INDEX==0) break;
        FT_CURSOR[FT_INDEX+1]='T';
        texture_name[FT_INDEX+2]='G';
        texture_name[FT_INDEX+3]='A';
        FT_HANDLE=ft_render_load_and_register_indexed_texture_resource((char *)FT_CURSOR,FT_CHUNK_END,FT_RESULT,(long *)FT_COUNTS);
        break;
    case 0xA35C:
        FT_FACTOR=(float)(ft_render_read_next_ds_float()*3.14159265/180.0);
        break;
    case 0xAFFF:
        *(unsigned long *)(void *)&FT_FACTOR=0;
        FT_HANDLE=0;
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        if (FT_HANDLE==0) break;
        *FT_SECONDARY_CURSOR=(Ft3dsMaterialNode *)calloc(20,1);
        FT_INDEX=0;
        while (FT_NAME[FT_INDEX]!=0) ++FT_INDEX;
        (*FT_SECONDARY_CURSOR)->name=(char *)calloc(FT_INDEX+1,1);
        while (FT_INDEX>=0) {
            (*FT_SECONDARY_CURSOR)->name[FT_INDEX]=FT_NAME[FT_INDEX];
            --FT_INDEX;
        }
        (*FT_SECONDARY_CURSOR)->handle=FT_HANDLE;
        *(unsigned long *)(void *)&(*FT_SECONDARY_CURSOR)->factor=*(unsigned long *)(void *)&FT_FACTOR;
        (*FT_SECONDARY_CURSOR)->next=0;
        FT_SECONDARY_CURSOR=&(*FT_SECONDARY_CURSOR)->next;
        break;
    case 0xB002:
        FT_HANDLE=0;
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    case 0xB010:
        FT_INDEX=0;
        do {
            FT_BYTE_VALUE=ft_render_read_next_ds_byte();
            FT_NAME[FT_INDEX++]=(unsigned char)FT_BYTE_VALUE;
        } while (FT_BYTE_VALUE!=0);
        FT_PRIMARY_WALK=FT_PRIMARY_HEAD;
        while (FT_PRIMARY_WALK!=0) {
            if (strcmp(FT_PRIMARY_WALK->name,(char *)FT_NAME)==0) {
                FT_HANDLE=FT_PRIMARY_WALK->handle;
                break;
            }
            FT_PRIMARY_WALK=FT_PRIMARY_WALK->next;
        }
        break;
    case 0xB013:
        if (FT_HANDLE==0) break;
        FT_X=ft_render_read_next_ds_float();
        FT_Y=ft_render_read_next_ds_float();
        FT_Z=ft_render_read_next_ds_float();
        ft_render_get_resource_lookup_record_by_index(&g_fmt_ds_instance_lookup.record,0);
        FT_LOOKUP_HANDLE=FT_HANDLE;
        converted=(long)-(FT_PRIMARY_WALK->matrix[2]*FT_Z+FT_PRIMARY_WALK->matrix[0]*FT_X+FT_PRIMARY_WALK->matrix[1]*FT_Y);
        FT_LOOKUP_X=(double)converted;
        converted=(long)-(FT_PRIMARY_WALK->matrix[3]*FT_X+FT_PRIMARY_WALK->matrix[4]*FT_Y+FT_PRIMARY_WALK->matrix[5]*FT_Z);
        FT_LOOKUP_Y=(double)converted;
        converted=(long)-(FT_PRIMARY_WALK->matrix[6]*FT_X+FT_PRIMARY_WALK->matrix[7]*FT_Y+FT_PRIMARY_WALK->matrix[8]*FT_Z);
        FT_LOOKUP_18=0;
        FT_LOOKUP_1C=0;
        FT_LOOKUP_20=0;
        FT_LOOKUP_Z=(double)converted;
        FT_LOOKUP_RESULT=ft_render_update_resource_lookup_record_slot(&g_fmt_ds_instance_lookup.record,0);
        if (FT_LOOKUP_RESULT!=0)
            ft_render_append_dword_to_growable_array(&FT_RESULT[2],(long *)&FT_COUNTS[2],FT_LOOKUP_RESULT);
        break;
    case 0x3D3D:
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    case 0x4700:
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    case 0x4D4D:
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    case 0xA200:
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    case 0xB000:
        while (FT_CURSOR<start+size) ft_render_parse_ds_chunks();
        break;
    }
    FT_CURSOR=start+size;
}

/* Origine : 0x00463340 ReadNext3dsByte. */
uint8_t ft_render_read_next_ds_byte(void)
{
    uint8_t value;

    value = *(uint8_t *)(uintptr_t)FT_3DS_CHUNK_CURSOR;
    ++FT_3DS_CHUNK_CURSOR;

    return value;
}

/* Origine : 0x00463350 ReadNext3dsWord. */
uint16_t ft_render_read_next_ds_word(void)
{
    uint16_t value;

    value = *(uint16_t *)(uintptr_t)FT_3DS_CHUNK_CURSOR;
    FT_3DS_CHUNK_CURSOR += 2;
    return value;
}

/* Origine : 0x00463360 ReadNext3dsDword. */
uint32_t ft_render_read_next_ds_dword(void)
{
    uint32_t value;

    value = *(uint32_t *)(uintptr_t)FT_3DS_CHUNK_CURSOR;
    FT_3DS_CHUNK_CURSOR += 4;
    return value;
}

/* Origine : 0x00463370 ReadNext3dsFloat. */
float ft_render_read_next_ds_float(void)
{
    float value;

    value = *(float *)(uintptr_t)FT_3DS_CHUNK_CURSOR;
    FT_3DS_CHUNK_CURSOR += 4;
    return value;
}

extern FtAddress32 ft_render_allocate_memory_if_nonzero(uint32_t size);
extern void ft_render_free_memory_if_nonzero(FtAddress32 allocation);
extern uint32_t ft_render_load_file_with_path_prefix(
    const char *file_name,
    const char *path_prefix,
    FtAddress32 *allocation_out);
extern void ft_render_append_dword_to_growable_array(
    FtAddress32 *allocation,
    int32_t *count,
    uint32_t value);

/* Origine : 0x00463380 LoadAndRegisterTextureResource. */
int32_t ft_render_load_and_register_texture_resource(
    const char *file_name,
    const char *path_prefix,
    FtAddress32 *array_allocations,
    int32_t *array_counts)
{
    int8_t *file_data;
    FtTextureRendererDescriptorView descriptor;
    FtCopiedResourceRecord resource_record;
    int32_t renderer_resource_index;
    int32_t resource_index;

    (void)ft_render_load_file_with_path_prefix(
        file_name, path_prefix, (FtAddress32 *)&file_data);

    ft_render_copy_resource_record_deep_by_index(&resource_record, 0);
    ft_render_copy_renderer_resource_descriptor_deep_by_index(&descriptor, 0);

    descriptor.name = (FtAddress32)(uintptr_t)file_name;
    descriptor.row_bytes =
        ((int32_t)file_data[7] << 8) + (int32_t)file_data[6];
    descriptor.row_count =
        ((int32_t)file_data[9] << 8) + (int32_t)file_data[8];
    descriptor.row_stride = descriptor.row_bytes;
    descriptor.data = (FtAddress32)(uintptr_t)(file_data + 0x34e);

    renderer_resource_index = ft_render_manage_renderer_resource_descriptor(&descriptor, 0);
    ft_render_release_copied_renderer_resource_descriptor_allocations(&descriptor);
    ft_render_free_memory_if_nonzero((FtAddress32)(uintptr_t)file_data);

    resource_record.serialized_block =
        ft_render_allocate_memory_if_nonzero(sizeof(FtTextureResourceReferenceBlock));
    resource_record.name = (FtAddress32)(uintptr_t)file_name;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
        resource_record.serialized_block)->payload_size = 0x0cu;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
        resource_record.serialized_block)->kind = 1u;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
        resource_record.serialized_block)->renderer_resource_index =
        renderer_resource_index;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
        resource_record.serialized_block)->reserved_0c = 0u;

    resource_index = ft_render_store_or_remove_resource_record_by_index(&resource_record, 0);
    ft_render_release_copied_resource_record_allocations(&resource_record);
    ft_render_free_memory_if_nonzero(resource_record.serialized_block);

    ft_render_append_dword_to_growable_array(
        &array_allocations[1], &array_counts[1], (uint32_t)resource_index);
    ft_render_append_dword_to_growable_array(
        &array_allocations[4], &array_counts[4],
        (uint32_t)renderer_resource_index);
    return resource_index;
}

/* Origine : 0x004634D0 LoadAndRegisterIndexedTextureResource. */
int32_t ft_render_load_and_register_indexed_texture_resource(
    const char *file_name,
    const char *path_prefix,
    FtAddress32 *array_allocations,
    int32_t *array_counts)
{
    int32_t return_value;
    uint8_t *file_data;
    FtTextureRendererDescriptorView descriptor;
    FtCopiedResourceRecord resource_record;
    long header_span;
    int32_t plane_count;
    int32_t packed_row_width;
    int32_t renderer_resource_index;
    int32_t resource_index;

    if (ft_render_load_file_with_path_prefix(
            file_name, path_prefix, (FtAddress32 *)&file_data) == 0) {
        return 0;
    }

    if (file_data[1] != 1 || file_data[0x10] != 8) {
        ft_render_free_memory_if_nonzero((FtAddress32)(uintptr_t)file_data);
        return 0;
    }

    header_span = file_data[0];
    plane_count = file_data[7];
    packed_row_width = ((int32_t)file_data[6] << 8) + file_data[5];

    ft_render_copy_resource_record_deep_by_index(&resource_record, 0);
    ft_render_copy_renderer_resource_descriptor_deep_by_index(&descriptor, 0);

    descriptor.name = (FtAddress32)(uintptr_t)file_name;
    descriptor.row_bytes =
        ((int32_t)file_data[13] << 8) + file_data[12];
    descriptor.row_count =
        ((int32_t)file_data[15] << 8) + file_data[14];
    descriptor.row_stride = descriptor.row_bytes;
    descriptor.data = (FtAddress32)(uintptr_t)(
        file_data + header_span +
        (plane_count * packed_row_width) / 8 + 0x12u);

    renderer_resource_index = ft_render_manage_renderer_resource_descriptor(&descriptor, 0);
    ft_render_release_copied_renderer_resource_descriptor_allocations(&descriptor);
    ft_render_free_memory_if_nonzero((FtAddress32)(uintptr_t)file_data);

    resource_record.serialized_block =
        ft_render_allocate_memory_if_nonzero(sizeof(FtTextureResourceReferenceBlock));
    resource_record.name = (FtAddress32)(uintptr_t)file_name;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
         resource_record.serialized_block)->payload_size = 0x0cu;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
         resource_record.serialized_block)->kind = 1u;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
         resource_record.serialized_block)->renderer_resource_index =
        renderer_resource_index;
    ((FtTextureResourceReferenceBlock *)(uintptr_t)
         resource_record.serialized_block)->reserved_0c = 0u;

    resource_index = ft_render_store_or_remove_resource_record_by_index(&resource_record, 0);
    ft_render_release_copied_resource_record_allocations(&resource_record);
    ft_render_free_memory_if_nonzero(resource_record.serialized_block);

    if (array_allocations != 0) {
        ft_render_append_dword_to_growable_array(
            &array_allocations[1], &array_counts[1], (uint32_t)resource_index);
        ft_render_append_dword_to_growable_array(
            &array_allocations[4], &array_counts[4],
            (uint32_t)renderer_resource_index);
    }
    return_value = resource_index;
    return return_value;
}


extern FtAddress32 ft_render_allocate_memory_if_nonzero(uint32_t size);

/* Origine : 0x004636B0 LoadFileWithPathPrefix. */
uint32_t ft_render_load_file_with_path_prefix(
    const char *file_name,
    const char *path_prefix,
    FtAddress32 *allocation_out)
{
    char path[256];
    int32_t file_handle;
    uint32_t file_size;
    FtAddress32 allocation;

    strcpy(path, path_prefix);
    strncat(path, file_name, 0x40u);
    file_handle = open(path, _O_BINARY);
    if (file_handle <= 0) {
        return 0u;
    }

    file_size = (uint32_t)filelength(file_handle);
    allocation = ft_render_allocate_memory_if_nonzero(file_size);
    *allocation_out = allocation;
    (void)read(file_handle, (void *)allocation, file_size);
    (void)close(file_handle);
    return file_size;
}

/* ---- Five-slot allocation records and growable dword arrays, 0x00463760..0x004637E0. */

extern FtAddress32 ft_render_allocate_memory_if_nonzero(unsigned long size);
extern void ft_render_free_memory_if_nonzero(FtAddress32 allocation);

/* Keep the append body first: placing it after both record helpers changes
 * MSVC 4.2 register allocation in the copy loop (114 instead of 112 bytes). */
/* Origine : 0x00463760 InitializeFiveAllocationRecords. */
/* Clear both five-slot blocks; the second block can hold associated counts.
 * Parameters: first and second are writable 20-byte blocks.
 * Returns: nothing.
 */
void ft_render_initialize_five_allocation_records(
    FtFiveAllocationRecord *first,
    FtFiveAllocationRecord *second)
{
    first->allocations[0] = 0;
    first->allocations[1] = 0;
    first->allocations[2] = 0;
    first->allocations[3] = 0;
    first->allocations[4] = 0;

    second->allocations[0] = 0;
    second->allocations[1] = 0;
    second->allocations[2] = 0;
    second->allocations[3] = 0;
    second->allocations[4] = 0;
}

/* Origine : 0x00463790 ReleaseFiveAllocationRecord. */
/* Free the five stored allocations, then the record itself.
 * Parameters: record is an allocated five-slot record.
 * Returns: nothing.
 */
void ft_render_release_five_allocation_record(FtFiveAllocationRecord *record)
{
    ft_render_free_memory_if_nonzero(record->allocations[0]);
    ft_render_free_memory_if_nonzero(record->allocations[1]);
    ft_render_free_memory_if_nonzero(record->allocations[2]);
    ft_render_free_memory_if_nonzero(record->allocations[3]);
    ft_render_free_memory_if_nonzero(record->allocations[4]);
    ft_render_free_memory_if_nonzero((FtAddress32)(uintptr_t)record);
}


/* Origine : 0x004637E0 AppendDwordToGrowableArray. */
/* Grow by 50 dwords when count is divisible by 50, then append value.
 * Parameters: allocation and count are updated; value is the appended word.
 * Returns: nothing.
 */
void ft_render_append_dword_to_growable_array(
    FtAddress32 *allocation,
    long *count,
    unsigned long value)
{
    FtAddress32 old_allocation;
    FtAddress32 new_allocation;
    long index;
    unsigned long *old_entries;
    unsigned long *new_entries;

    old_allocation = *allocation;
    if ((*count % 50) == 0) {
        new_allocation = ft_render_allocate_memory_if_nonzero(
            (unsigned long)(*count + 50) * sizeof(unsigned long));
        old_entries = (unsigned long *)(uintptr_t)old_allocation;
        new_entries = (unsigned long *)(uintptr_t)new_allocation;
        index = 0;
        while (index < *count) {
            new_entries[index] = old_entries[index];
            ++index;
        }
        ft_render_free_memory_if_nonzero(old_allocation);
        *allocation = new_allocation;
    }

    ((unsigned long *)(uintptr_t)*allocation)[*count] = value;
    ++*count;
}

/* Origine : 0x00463850 NoOpRecordStorageArguments. */
/* Parameters: two unused words. Returns: nothing. Original body is RET. */
void ft_render_no_op_record_storage_arguments(
    unsigned long unused_first,
    unsigned long unused_second)
{
    (void)unused_first;
    (void)unused_second;
}

/* ---- Hash tables and keyed record storage, 0x00463860..0x00463BE0. */

extern unsigned long ft_render_allocate_memory_if_nonzero(unsigned long size);

/* Origine : 0x00463860 FindOrAllocateRecordStorage. */
/*
 * Find a record payload or allocate payload_size plus twelve bytes if absent.
 * Only the new allocation address is written through records here.
 *
 * Parameters:
 *   key: key passed to the record lookup.
 *   records: address of the record-list base address; updated on allocation.
 *   payload_size: requested payload size in bytes.
 *   unused: fourth argument, not read by the original routine.
 * Returns: existing payload address or the new allocation address.
 */
unsigned long ft_render_find_or_allocate_record_storage(
    unsigned long key,
    unsigned long *records,
    unsigned long payload_size,
    unsigned long unused)
{
    unsigned long storage;

    storage = ft_render_find_record_payload_by_key(*records, key);
    if (storage == 0u) {
        storage = ft_render_allocate_memory_if_nonzero(payload_size + 12u);
        *records = storage;
    }
    return storage;
}

/* Origine : 0x00463890 FindRecordPayloadByKey. */
/*
 * Follow the linked records until a matching key is found.
 *
 * Parameters:
 *   records: base address; the first record starts four bytes after it.
 *   key: key compared with each record's first word.
 * Returns: address twelve bytes after the matching record, or zero if absent.
 */
unsigned long ft_render_find_record_payload_by_key(unsigned long records, unsigned long key)
{
    unsigned long *record;

    if (records == 0u) {
        return 0u;
    }
    record = (unsigned long *)(unsigned long)(records + 4u);
    while (record != 0) {
        if (record[0] == key) {
            return (unsigned long)(record + 3);
        }
        record = (unsigned long *)(unsigned long)record[1];
    }
    return 0u;
}
/* Origine : 0x004638C0 ComputeStringHash. */
/*
 * Hash a terminated string, sign-extending each character byte. Characters
 * are mixed by 257, 257 then 33 (plus one), in groups of three.
 *
 * Parameters:
 *   text: zero-terminated input string.
 * Returns: accumulated hash bits, or zero for an empty string.
 */
unsigned long ft_render_compute_string_hash(const char *text)
{
    const signed char *cursor;
    long hash;
    signed char character;

    cursor = (const signed char *)text;
    hash = 0;
    for (;;) {
        character = *cursor;
        if (character == 0) {
            return (unsigned long)hash;
        }
        hash = hash * 257 + character;
        ++cursor;

        character = *cursor;
        if (character == 0) {
            return (unsigned long)hash;
        }
        hash = hash * 257 + character;
        ++cursor;

        character = *cursor;
        if (character == 0) {
            return (unsigned long)hash;
        }
        hash = hash * 33 + character;
        ++cursor;
        ++hash;
    }
}
/* Origine : 0x00463910 FindHashTableValue. */
/*
 * Find a hash in the entry array, wrapping the scan at its end.
 *
 * Parameters:
 *   hash: key to find.
 *   table_data: address of the hash table state.
 *   slot_out: receives the matching slot; unchanged if no match is found.
 * Returns: stored value, or zero when an empty slot ends the search.
 */
unsigned long ft_render_find_hash_table_value(
    unsigned long hash,
    const void *table_data,
    long *slot_out)
{
    const FtHashTableState *table;
    long slot;

    table = (const FtHashTableState *)table_data;
    slot = (long)(hash & table->mask);

    if (slot < table->capacity) {
        while (slot < table->capacity) {
            if (((const FtHashTableEntry *)(unsigned long)table->entries)[slot].hash == hash) {
                *slot_out = slot;
                return ((const FtHashTableEntry *)(unsigned long)table->entries)[slot].value;
            }
            if (((const FtHashTableEntry *)(unsigned long)table->entries)[slot].value == 0) {
                return 0;
            }
            ++slot;
        }
    }

    slot = 0;
    for (;;) {
        if (((const FtHashTableEntry *)(unsigned long)table->entries)[slot].hash == hash) {
            *slot_out = slot;
            return ((const FtHashTableEntry *)(unsigned long)table->entries)[slot].value;
        }
        if (((const FtHashTableEntry *)(unsigned long)table->entries)[slot].value == 0) {
            return 0;
        }
        ++slot;
    }
}

/* Origine : 0x00463990 RemoveHashTableValueAndCompactCluster. */
/*
 * Remove a value and compact the surrounding probe cluster.
 * Shrink the table when its capacity exceeds sixteen and its count is low.
 *
 * Parameters:
 *   hash: supplies the starting slot through the table mask.
 *   value: stored value to remove.
 *   table: table state to update.
 * Returns: nothing.
 */
void ft_render_remove_hash_table_value_and_compact_cluster(
    unsigned long hash,
    unsigned long value,
    FtHashTableState *table)
{
    FtHashTableEntry *entries;
    long mask;
    long hole;
    long slot;

    hole = -1;
    entries = (FtHashTableEntry *)(unsigned long)table->entries;
    mask = (long)table->mask;
    slot = (long)hash;
    slot &= mask;

    if (entries[slot].value != 0) {
        for (;;) {
            if (entries[slot].value == value) {
                hole = slot;
                entries[slot].value = 0;
                entries[slot].hash = 0;
                --table->count;
                break;
            }

            ++slot;
            slot &= mask;
            if (entries[slot].value == 0) {
                break;
            }
        }
    }

    if (hole != -1) {
        long no_move;

        do {
            long ideal;
            long scan;

            no_move = 1;
            mask = (long)table->mask;
            scan = (hole + 1) & mask;
            while (entries[scan].value != 0) {
                ++scan;
                scan &= mask;
            }
            --scan;
            scan &= mask;

            while (hole != scan) {
                if (hole > scan) {
                    ideal = (long)entries[scan].hash;
                    ideal &= mask;
                    if (hole > ideal && scan < ideal) {
                        entries[hole] = entries[scan];
                        entries[scan].hash = 0;
                        entries[scan].value = 0;
                        no_move = 0;
                        hole = scan;
                        break;
                    }
                } else {
                    ideal = (long)entries[scan].hash;
                    ideal &= mask;
                    if (ideal < hole) {
                        entries[hole] = entries[scan];
                        entries[scan].hash = 0;
                        entries[scan].value = 0;
                        no_move = 0;
                        hole = scan;
                        break;
                    }
                }

                --scan;
                scan &= mask;
            }
        } while (no_move != 1);
    }

    if (table->capacity > 16) {
        if (table->count * 8 < table->capacity) {
            ft_render_shrink_hash_table_and_reinsert_entries(table);
        }
    }
}

/* Origine : 0x00463A80 InsertHashTableEntry. */
/*
 * Insert a hash/value pair in the next empty slot and grow a crowded table.
 *
 * Parameters:
 *   hash: key stored in the selected entry.
 *   value: nonzero stored value; zero denotes an empty entry.
 *   table: table state and entry array to update.
 * Returns: nothing.
 */
void ft_render_insert_hash_table_entry(
    unsigned long hash,
    unsigned long value,
    FtHashTableState *table)
{
    unsigned long mask;
    FtHashTableEntry *entries;
    unsigned long slot;

    mask = table->mask;
    slot = hash & mask;
    entries = (FtHashTableEntry *)table->entries;

    if (entries[slot].value != 0) {
        do {
            slot = (slot + 1) & mask;
        } while (entries[slot].value != 0);
    }

    entries[slot].hash = hash;
    entries[slot].value = value;
    ++table->count;

    if (table->count * 2 > table->capacity) {
        ft_render_grow_hash_table_and_reinsert_entries(table);
    }
}

/* Origine : 0x00463AD0 GrowHashTableAndReinsertEntries. */
/*
 * Double the entry capacity, clear the new array and reinsert occupied entries.
 *
 * Parameters:
 *   table: table whose entry array and mask are replaced.
 * Returns: nothing.
 */
void ft_render_grow_hash_table_and_reinsert_entries(FtHashTableState *table)
{
    FtHashTableEntry *old_entries;
    FtHashTableEntry *new_entries;
    long old_slot_count;
    long index;

    old_entries = (FtHashTableEntry *)table->entries;
    old_slot_count = table->capacity;
    new_entries = (FtHashTableEntry *)malloc(old_slot_count * 16);
    table->entries = (unsigned long)new_entries;
    /* Two new entries per old slot. */
    for (index = 0; index < old_slot_count; ++index) {
        new_entries[2 * index].hash = 0;
        new_entries[2 * index].value = 0;
        new_entries[2 * index + 1].hash = 0;
        new_entries[2 * index + 1].value = 0;
    }

    table->capacity <<= 1;
    table->mask = table->mask * 2 + 1;

    for (index = 0; index < old_slot_count; ++index) {
        if (old_entries[index].value != 0) {
            ft_render_insert_hash_table_entry(old_entries[index].hash, old_entries[index].value, table);
        }
    }

    free(old_entries);
}

/* Origine : 0x00463B50 ShrinkHashTableAndReinsertEntries. */
/*
 * Halve the entry capacity, clear the new array and reinsert occupied entries.
 *
 * Parameters:
 *   table: table whose entry array and mask are replaced.
 * Returns: nothing.
 */
void ft_render_shrink_hash_table_and_reinsert_entries(FtHashTableState *table)
{
    FtHashTableEntry *old_entries;
    FtHashTableEntry *new_entries;
    long old_slot_count;
    long index;

    old_entries = (FtHashTableEntry *)table->entries;
    old_slot_count = table->capacity;
    new_entries = (FtHashTableEntry *)malloc(((unsigned long)old_slot_count * 8) / 2);
    table->entries = (unsigned long)new_entries;
    for (index = 0; index < old_slot_count / 2; ++index) {
        new_entries[index].hash = 0;
        new_entries[index].value = 0;
    }

    /* The mask is halved as a signed long. */
    table->mask = (long)table->mask / 2;
    table->capacity /= 2;

    for (index = 0; index < old_slot_count; ++index) {
        if (old_entries[index].value != 0) {
            ft_render_insert_hash_table_entry(old_entries[index].hash, old_entries[index].value, table);
        }
    }

    free(old_entries);
}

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
    long index;

    state->entries = ft_render_allocate_memory_if_nonzero(128u);
    for (index = 0; index < 16; ++index) {
        ((FtHashTableEntry *)state->entries)[index].hash = 0;
        ((FtHashTableEntry *)state->entries)[index].value = 0;
    }

    state->mask = 15;
    state->count = 0;
    state->capacity = 16;
}

/* ---- RGB textures, palettes and mesh geometry preparation, 0x00463C30..0x00465CA0. */

#define FT_PENDING (*(long *)(void *)((unsigned char *)&g_render_resource_conversion_pending + 0))
#define FT_PALETTE (*(unsigned char * *)(void *)((unsigned char *)&g_render_rgb_palette_for_quantized_index_table + 0))
#define FT_QUANTIZED (*(unsigned char * *)(void *)((unsigned char *)&g_render_quantized_rgb_palette_index_table + 0))
#define FT_RGB_SCRATCH (g_render_rgb_scratch)
#define FT_GEOMETRY (g_render_face_geometry_vertices)
#define FT_CORNERS ((FtMeshVertex *)(void *)((unsigned char *)&g_FtObservedAbsoluteData_0051FEF0 + 8))
extern long g_mesh_light_lookup_indices[2];
#define FT_SIGNED_SQUARE_CENTER_POINTER g_render_signed_square_lookup_center_pointer
#define FT_SIGNED_SQUARE_CENTER g_render_signed_square_lookup_table[299]
#define FT_SIGNED_SQUARES ((const long *)(unsigned long)g_render_signed_square_lookup_center_pointer)

/* Arithmetic helpers are expanded into their callers; the original ASM
 * contains these operations directly, without separate helper calls. */

static __inline long FtFixed16ToInteger(long value)
{
    /* Signed division gives the original CDQ/AND/ADD/SAR truncation. */
    return value / 65536;
}

static __inline double ComputeSquaredDistanceVec3d(
    const FtVec3d *left,
    const FtVec3d *right)
{
    return (left->y - right->y) * (left->y - right->y) +
           (left->z - right->z) * (left->z - right->z) +
           (left->x - right->x) * (left->x - right->x);
}

/* Origine : 0x00463C30 BuildQuantizedRgbPaletteIndexTable. */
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
    unsigned char *output)
{
    long rgb[3];
    long red;
    long green;
    long blue;

    ft_render_initialize_signed_square_lookup_table();
    red = 0;
    do {
        rgb[0] = red;
        green = 0;
        do {
            rgb[1] = green;
            blue = 0;
            do {
                rgb[2] = blue;
                *output++ = (unsigned char)ft_render_find_nearest_palette_index(
                    rgb, palette, output);
                blue += 8;
            } while (blue < 256);
            green += 8;
        } while (green < 256);
        red += 8;
    } while (red < 256);
}

/* Origine : 0x00463CA0 InitializeSignedSquareLookupTable. */
/*
 * Initialise la table symetrique des carres autour de son centre global.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_render_initialize_signed_square_lookup_table(void)
{
    unsigned long byte_offset;
    long index;
    unsigned long center_address;

    center_address = (unsigned long)&FT_SIGNED_SQUARE_CENTER;
    if (FT_SIGNED_SQUARE_CENTER_POINTER != center_address) {
        index = 0;
        FT_SIGNED_SQUARE_CENTER_POINTER = center_address;
        do {
            byte_offset = (unsigned long)index * sizeof(long);
            *(long *)(unsigned long)(
                FT_SIGNED_SQUARE_CENTER_POINTER + byte_offset) =
                    index * index;
            *(long *)(unsigned long)(
                FT_SIGNED_SQUARE_CENTER_POINTER - byte_offset) =
                    *(long *)(unsigned long)(
                        FT_SIGNED_SQUARE_CENTER_POINTER + byte_offset);
            ++index;
        } while (index < 300);
    }
}

/* Origine : 0x00463CF0 FindNearestPaletteIndex. */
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
    unsigned char *unused_output_cursor)
{
    long best_index;
    const unsigned char *candidate;
    long best_distance;
    long candidate_index;
    long palette_offset;
    long distance;
    const unsigned char *bytes;

    (void)unused_output_cursor;
    best_distance = 2130706432;
    palette_offset = 0;
    candidate_index = 0;

    do {
        candidate = palette + palette_offset;
        bytes = candidate;
        distance = FT_SIGNED_SQUARES[rgb[0] - bytes[0]];
        if (distance < best_distance) {
            distance += FT_SIGNED_SQUARES[rgb[1] - bytes[1]];
            if (distance < best_distance) {
                distance += FT_SIGNED_SQUARES[rgb[2] - bytes[2]];
                if (distance < best_distance) {
                    best_index = candidate_index;
                    best_distance = distance;
                }
            }
        }
        palette_offset += 3;
        ++candidate_index;
    } while (candidate_index < 256);

    return best_index;
}

/* Origine : 0x00463D90 ConvertRgb24RowsToRgb565. */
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
    const void *unused_table)
{
    long row;
    long column;
    unsigned short *destination_pixel;
    const unsigned char *source_pixel;

    (void)unused_table;
    for (row = 0; row < height; ++row) {
        source_pixel = source;
        destination_pixel = destination;
        for (column = 0; column < width; ++column) {
            *destination_pixel++ =
                (unsigned short)(((unsigned short)(source_pixel[0] & 0xF8u) << 8) +
                           ((unsigned short)(source_pixel[1] & 0xFCu) << 3) +
                           ((unsigned short)source_pixel[2] >> 3));
            source_pixel += 3;
        }
        source += source_stride;
        destination = (unsigned short *)
            ((unsigned char *)destination + destination_stride);
    }
}

/* Origine : 0x00463E00 PrepareRendererResourcesForLookup. */
/*
 * Prepare les ressources, la geometrie et les textures du record selectionne.
 *
 * Parameters:
 *   input: record de recherche fournissant position et indice de ressource.
 * Returns: nothing.
 */
void ft_render_prepare_renderer_resources_for_lookup(FtResourceLookupRecord *input)
{
    FtMeshResourceLocals l;
    FtPreparedMesh *mesh;
    long index;
    long *light_cursor;
    long width,height;
    long multiplier;
    long exponent;
    long remaining;
    unsigned char *segment1,*segment2;
    FtVec3d *direction;
    FtMeshVertex *vertex;
    float *length;
    float *uv;
    long uv_count;
    float delta_x,delta_y,delta_z,delta_u,delta_v;
    float fraction_a,fraction_b;
    double distance;

    l.pixel45=45;
    l.light_count=0;
    if (FT_PENDING!=1) return;
    ft_render_initialize_resource_record_by_variant(&l.resource,input->resource_index);
    if (l.resource.variant_34!=2) return;
    FT_PENDING=0;
    l.control=(float *)l.resource.payload_38;
    l.texture_reference.kind=1;
    l.texture_reference.index=0;
    l.texture_reference.size=12;
    l.texture_reference.reserved_0c=0;
    ft_render_copy_renderer_resource_descriptor_deep_by_index(&l.default_pixel_descriptor,0);
    l.default_pixel_descriptor.width=1;
    l.default_pixel_descriptor.height=1;
    l.default_pixel_descriptor.data=(unsigned char *)&l.pixel45;
    l.default_pixel_descriptor.owned_name=0;
    l.default_descriptor=ft_render_manage_renderer_resource_descriptor(&l.default_pixel_descriptor,0);
    light_cursor=g_mesh_light_lookup_indices;
    /* Continue after the previous slot, as the original ESI loop does.
     * The original tests `index != -1` twice: once to skip the body and
     * once more at the bottom of the loop (do/while form). */
    index=0;
    do {
        index=ft_render_find_next_occupied_resource_lookup_slot(index);
        if (index!=-1) {
            ft_render_get_resource_lookup_record_by_index(&l.lookup,index);
            ft_render_initialize_resource_record_by_variant(&l.resource,l.lookup.resource_index);
            if (l.resource.variant_34==3) {
                *light_cursor++=index;
                ++l.light_count;
            }
            ft_render_release_resource_record_payload_allocations(&l.resource);
        }
    } while (index!=-1);
    l.lookup_index=0;
    for (;;) {
        l.lookup_index=ft_render_find_next_occupied_resource_lookup_slot(l.lookup_index);
        if (l.lookup_index==-1) return;
        if (l.lookup_index==0) continue;
        ft_render_get_resource_lookup_record_by_index(&l.lookup,l.lookup_index);
        if (l.lookup.resource_index==0) continue;
        ft_render_initialize_resource_record_by_variant(&l.resource,l.lookup.resource_index);
        if (l.resource.variant_34==1) {
            mesh=(FtPreparedMesh *)l.resource.payload_38;
            l.face_index=0;
            l.face_count=&mesh->face_count;
            if (*l.face_count>0) {
                l.uv_offset=0;
                l.material_offset=0;
                do {
                    ft_render_compute_triangle_geometry_basis(&l.lookup,mesh,l.face_index);
                    l.point0.x=FT_GEOMETRY[0].x;
                    l.point0.y=FT_GEOMETRY[0].y;
                    l.point0.z=FT_GEOMETRY[0].z;
                    l.point1.x=FT_GEOMETRY[1].x;
                    l.point1.y=FT_GEOMETRY[1].y;
                    l.point1.z=FT_GEOMETRY[1].z;
                    l.point2.x=FT_GEOMETRY[2].x;
                    l.point2.y=FT_GEOMETRY[2].y;
                    l.point2.z=FT_GEOMETRY[2].z;
                    ft_render_compute_normalized_difference_cross_product(&l.point0,&l.point1,&l.point2,&l.normal);
                    ft_render_normalize_vec3d_in_place(&l.normal);
                    l.point0.x=FT_CORNERS[0].x;
                    l.point0.y=FT_CORNERS[0].y;
                    l.point0.z=FT_CORNERS[0].z;
                    l.point1.x=FT_CORNERS[1].x;
                    l.point1.y=FT_CORNERS[1].y;
                    l.point1.z=FT_CORNERS[1].z;
                    l.point2.x=FT_CORNERS[2].x;
                    l.point2.y=FT_CORNERS[2].y;
                    l.point2.z=FT_CORNERS[2].z;
                    l.point3.x=FT_CORNERS[3].x;
                    l.point3.y=FT_CORNERS[3].y;
                    l.point3.z=FT_CORNERS[3].z;
                    l.distance_a.real=(float)ft_render_distance_vec3d(&l.point0,&l.point1);
                    l.distance_b.real=(float)ft_render_distance_vec3d(&l.point0,&l.point3);
                    width=(long)(l.distance_a.real/30.0f+1.0);
                    height=(long)(l.distance_b.real/30.0f+1.0);
                    fraction_a=(width*30.0f)/l.distance_a.real;
                    fraction_b=(height*30.0f)/l.distance_b.real;
                    multiplier=1;
                    if ((height>128)|(width>128)) {
                        do {
                            multiplier+=multiplier;
                            width=(width+1)/2;
                            height=(height+1)/2;
                            fraction_a=((float)multiplier*width*30.0f)/l.distance_a.real;
                            fraction_b=((float)multiplier*height*30.0f)/l.distance_b.real;
                        } while ((height>128)|(width>128));
                    }
                    l.corner_c[0]=(FT_CORNERS[3].x-FT_CORNERS[0].x)*fraction_b+FT_CORNERS[0].x;
                    l.corner_c[1]=(FT_CORNERS[3].y-FT_CORNERS[0].y)*fraction_b+FT_CORNERS[0].y;
                    l.corner_c[2]=(FT_CORNERS[3].z-FT_CORNERS[0].z)*fraction_b+FT_CORNERS[0].z;
                    l.corners[3].x=FT_CORNERS[0].x;
                    l.corners[3].y=FT_CORNERS[0].y;
                    l.corners[3].z=FT_CORNERS[0].z;
                    delta_x=(FT_CORNERS[1].x-FT_CORNERS[0].x)*fraction_a;
                    l.corners[2].x=FT_CORNERS[0].x+delta_x;
                    delta_y=(FT_CORNERS[1].y-FT_CORNERS[0].y)*fraction_a;
                    l.corners[2].y=FT_CORNERS[0].y+delta_y;
                    delta_z=(FT_CORNERS[1].z-FT_CORNERS[0].z)*fraction_a;
                    l.corners[2].z=FT_CORNERS[0].z+delta_z;
                    l.corners[1].x=delta_x+l.corner_c[0];
                    l.corners[1].y=delta_y+l.corner_c[1];
                    l.corners[1].z=delta_z+l.corner_c[2];
                    l.corners[0].x=l.corner_c[0];
                    l.corners[0].y=l.corner_c[1];
                    l.corners[0].z=l.corner_c[2];
                    l.centroid.x=(FT_GEOMETRY[1].x+FT_GEOMETRY[2].x+FT_GEOMETRY[0].x)/3.0f;
                    l.centroid.y=(FT_GEOMETRY[0].y+FT_GEOMETRY[1].y+FT_GEOMETRY[2].y)/3.0f;
                    l.centroid.z=(FT_GEOMETRY[1].z+FT_GEOMETRY[2].z+FT_GEOMETRY[0].z)/3.0f;
                    distance=ft_render_distance_vec3d(&input->position,&l.centroid);
                    l.wide_temp.denominator=l.control[11]/256.0;
                    l.fraction_a.real=(float)(distance/l.wide_temp.denominator);
                    if (l.fraction_a.real>1.0f) {
                        exponent=0;
                        while (l.fraction_a.real>1.0f) {
                            l.fraction_a.real=(float)(l.fraction_a.real/2.0);
                            ++exponent;
                        }
                    } else {
                        exponent=-1;
                        while (l.fraction_a.real<1.0f) {
                            l.fraction_a.real*=2.0f;
                            --exponent;
                        }
                    }
                    l.scale=(float)(pow(2.0,(double)exponent)*l.wide_temp.denominator);
                    l.wide_temp.real=l.control[11]*l.distance_a.real;
                    l.fraction_a.real=l.control[11]*l.distance_b.real;
                    width=(long)(l.wide_temp.real/(l.scale*256.0f)+1.0);
                    height=(long)(l.fraction_a.real/(l.scale*256.0f)+1.0);
                    if (height==0) height=1;
                    if (width==0) width=1;
                    while ((height|width)>=128) {
                        l.scale*=2.0f;
                        width=(long)(l.wide_temp.real/(l.scale*256.0f)+1.0);
                        height=(long)(l.fraction_a.real/(l.scale*256.0f)+1.0);
                    }
                    /* FIDIVR at +0x7AA/+0x7B4 puts the integer extent in the numerator. */
                    fraction_a=(float)width/(l.wide_temp.real/(l.scale*256.0f));
                    fraction_b=(float)height/(l.fraction_a.real/(l.scale*256.0f));
                    *(unsigned long *)(void *)&l.mapping[0].x=*(unsigned long *)(void *)&FT_CORNERS[0].x;
                    *(unsigned long *)(void *)&l.mapping[0].y=*(unsigned long *)(void *)&FT_CORNERS[0].y;
                    *(unsigned long *)(void *)&l.mapping[0].z=*(unsigned long *)(void *)&FT_CORNERS[0].z;
                    *(unsigned long *)(void *)&l.mapping[0].u=*(unsigned long *)(void *)&FT_CORNERS[0].u;
                    *(unsigned long *)(void *)&l.mapping[0].v=*(unsigned long *)(void *)&FT_CORNERS[0].v;
                    delta_x=(FT_CORNERS[1].x-FT_CORNERS[0].x)*fraction_a;
                    l.mapping[1].x=FT_CORNERS[0].x+delta_x;
                    delta_y=(FT_CORNERS[1].y-FT_CORNERS[0].y)*fraction_a;
                    l.mapping[1].y=FT_CORNERS[0].y+delta_y;
                    delta_z=(FT_CORNERS[1].z-FT_CORNERS[0].z)*fraction_a;
                    l.mapping[1].z=FT_CORNERS[0].z+delta_z;
                    delta_u=(FT_CORNERS[1].u-FT_CORNERS[0].u)*fraction_a;
                    l.mapping[1].u=FT_CORNERS[0].u+delta_u;
                    delta_v=(FT_CORNERS[1].v-FT_CORNERS[0].v)*fraction_a;
                    l.mapping[1].v=FT_CORNERS[0].v+delta_v;
                    l.mapping[3].x=(FT_CORNERS[3].x-FT_CORNERS[0].x)*fraction_b+FT_CORNERS[0].x;
                    l.mapping[3].y=(FT_CORNERS[3].y-FT_CORNERS[0].y)*fraction_b+FT_CORNERS[0].y;
                    l.mapping[3].z=(FT_CORNERS[3].z-FT_CORNERS[0].z)*fraction_b+FT_CORNERS[0].z;
                    l.mapping[3].u=(FT_CORNERS[3].u-FT_CORNERS[0].u)*fraction_b+FT_CORNERS[0].u;
                    l.mapping[3].v=(FT_CORNERS[3].v-FT_CORNERS[0].v)*fraction_b+FT_CORNERS[0].v;
                    l.mapping[2].x=delta_x+l.mapping[3].x;
                    l.mapping[2].y=delta_y+l.mapping[3].y;
                    l.mapping[2].z=delta_z+l.mapping[3].z;
                    l.mapping[2].u=delta_u+l.mapping[3].u;
                    l.mapping[2].v=delta_v+l.mapping[3].v;
                    ft_render_copy_resource_record_deep_by_index(&l.material,*(long *)((unsigned char *)mesh->materials+l.material_offset));
                    if (l.material.serialized!=0 && l.material.serialized[1]==1)
                        ft_render_copy_renderer_resource_descriptor_deep_by_index(&l.descriptor,l.material.serialized[2]);
                    else
                        ft_render_copy_renderer_resource_descriptor_deep_by_index(&l.descriptor,l.default_descriptor);
                    ft_render_fill_rgb24_rectangle_with12(FT_RGB_SCRATCH,width,height,768);
                    if (l.light_count>0) {
                        light_cursor=g_mesh_light_lookup_indices;
                        remaining=l.light_count;
                        do {
                            ft_render_get_resource_lookup_record_by_index(&l.light_lookup,*light_cursor++);
                            ft_render_initialize_resource_record_by_variant(&l.light_resource,l.light_lookup.resource_index);
                            ft_render_generate_rgb24_texture_from_geometry(width,height,FT_RGB_SCRATCH,
                                &l.corners[3],&l.corners[2],&l.corners[1],&l.corners[0],
                                &l.normal,&l.light_lookup.position,(const void *)input,(const void *)&l.material);
                            ft_render_release_resource_record_payload_allocations(&l.light_resource);
                        } while (--remaining!=0);
                    }
                    segment1=FT_RGB_SCRATCH+height*768;
                    ft_render_convert_palette_index_rows_to_rgb24(l.descriptor.data,l.descriptor.width,l.descriptor.height,l.descriptor.stride,segment1,768,FT_PALETTE);
                    l.descriptor.data=segment1;
                    l.descriptor.stride=256;
                    segment2=FT_RGB_SCRATCH+(l.descriptor.height+height)*768;
                    ft_render_multiply_wrapped_rgb24_rectangle((long)segment1,0,0,l.descriptor.width,l.descriptor.height,768,
                        FT_RGB_SCRATCH,0,0,width,height,768,segment2,width,height,768,l.mapping,&l.descriptor);
                    l.distance_a.integer=width;
                    l.distance_b.integer=height;
                    width+=height;
                    segment1=FT_RGB_SCRATCH+(l.descriptor.height+width)*768;
                    ft_render_convert_rgb24_rows_to_palette_indices(segment2,l.distance_a.integer,l.distance_b.integer,768,segment1,256,FT_QUANTIZED);
                    ft_render_release_copied_renderer_resource_descriptor_allocations(&l.descriptor);
                    ft_render_copy_renderer_resource_descriptor_deep_by_index(&l.descriptor,0);
                    l.descriptor.data=segment1;
                    l.descriptor.width=l.distance_a.integer;
                    l.descriptor.height=l.distance_b.integer;
                    l.descriptor.stride=256;
                    l.wide_temp.integer=ft_render_manage_renderer_resource_descriptor(&l.descriptor,0);
                    ft_render_release_copied_renderer_resource_descriptor_allocations(&l.descriptor);
                    vertex=FT_GEOMETRY;
                    length=l.lengths;
                    direction=l.directions;
                    do {
                        direction->x=vertex->x-l.mapping[0].x;
                        direction->y=vertex->y-l.mapping[0].y;
                        direction->z=vertex->z-l.mapping[0].z;
                        *length++=(float)ft_render_length_vec3d(direction);
                        vertex++;
                        ft_render_normalize_vec3d_in_place(direction++);
                    } while (direction<l.directions+3);
                    l.edge_a.x=l.mapping[1].x-l.mapping[0].x;
                    l.edge_a.y=l.mapping[1].y-l.mapping[0].y;
                    l.edge_a.z=l.mapping[1].z-l.mapping[0].z;
                    l.edge_b.x=l.mapping[3].x-l.mapping[0].x;
                    l.edge_b.y=l.mapping[3].y-l.mapping[0].y;
                    l.edge_b.z=l.mapping[3].z-l.mapping[0].z;
                    l.fraction_a.real=(float)ft_render_length_vec3d(&l.edge_a);
                    l.distance_a.real=(float)ft_render_length_vec3d(&l.edge_b);
                    ft_render_normalize_vec3d_in_place(&l.edge_a);
                    ft_render_normalize_vec3d_in_place(&l.edge_b);
                    *(float *)((unsigned char *)mesh->uv+l.uv_offset+0)=(float)(ft_render_dot_vec3d(&l.edge_a,&l.directions[0])*l.lengths[0]/l.fraction_a.real);
                    *(float *)((unsigned char *)mesh->uv+l.uv_offset+4)=(float)(ft_render_dot_vec3d(&l.edge_b,&l.directions[0])*l.lengths[0]/l.distance_a.real);
                    *(float *)((unsigned char *)mesh->uv+l.uv_offset+8)=(float)(ft_render_dot_vec3d(&l.edge_a,&l.directions[1])*l.lengths[1]/l.fraction_a.real);
                    *(float *)((unsigned char *)mesh->uv+l.uv_offset+12)=(float)(ft_render_dot_vec3d(&l.edge_b,&l.directions[1])*l.lengths[1]/l.distance_a.real);
                    *(float *)((unsigned char *)mesh->uv+l.uv_offset+16)=(float)(ft_render_dot_vec3d(&l.edge_a,&l.directions[2])*l.lengths[2]/l.fraction_a.real);
                    *(float *)((unsigned char *)mesh->uv+l.uv_offset+20)=(float)(ft_render_dot_vec3d(&l.edge_b,&l.directions[2])*l.lengths[2]/l.distance_a.real);
                    /* Preserve the original two ordered comparisons and exact
                     * replacement bits; the upper test is against the mapped double. */
                    uv=(float *)((unsigned char *)mesh->uv+l.uv_offset);
                    uv_count=6;
                    do {
                        if (*uv>1.0) *uv=0.999999;
                        if (0.0>*uv) *uv=1e-7;
                        ++uv;
                    } while (--uv_count!=0);
                    l.texture_reference.index=l.wide_temp.integer;
                    l.material.serialized=(unsigned long *)&l.texture_reference;
                    *(long *)((unsigned char *)mesh->materials+l.material_offset)=ft_render_store_or_remove_resource_record_by_index(&l.material,0);
                    ft_render_release_copied_resource_record_allocations(&l.material);
                    ++l.face_index;
                    l.uv_offset+=24;
                    l.material_offset+=4;
                } while (*l.face_count>l.face_index);
            }
            l.lookup.resource_index=ft_render_store_renderer_resource_record((unsigned long)&l.resource,0);
            ft_render_update_resource_lookup_record_slot(&l.lookup,l.lookup_index);
        }
        ft_render_release_resource_record_payload_allocations(&l.resource);
    }
}

/* Origine : 0x00464CB0 ConvertRgb24RowsToPaletteIndices. */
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
    const unsigned char *quantized_palette_indices)
{
    long row;
    long column;
    unsigned char *destination_pixel;
    const unsigned char *source_pixel;

    for (row = 0; row < height; ++row) {
        source_pixel = source;
        destination_pixel = destination;
        for (column = 0; column < width; ++column) {
            *destination_pixel++ = quantized_palette_indices[
                ((unsigned long)(source_pixel[0] & 0xF8u) << 7) +
                ((unsigned long)(source_pixel[1] & 0xF8u) << 2) +
                ((unsigned long)source_pixel[2] >> 3)];
            source_pixel += 3;
        }
        source += source_stride;
        destination += destination_stride;
    }
}

/* Origine : 0x00464D30 MultiplyWrappedRgb24Rectangle. */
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
    const FtRgb24ImageDescriptor *mapped_image)
{
    /* The dimensions die before scanning. Reusing their stack words restores
     * the measured MSVC 4.2 homes without adding an artificial context. */
    float product;
    FtScalarTemp width_temp;
    FtScalarTemp height_temp;
    long mapped_width_fixed;
    long mapped_v_dx;
    int mapped_u_dx;
    long mapped_u;
    long mapped_v_dy;
    long mapped_u_dy;
    long source_y_dy;
    long source_x_dx;
    long mapped_height_fixed;
    long mapped_v;
    int mapped_stride;
    int row;
    int current_source_y;
    const unsigned char *mapped_pixels;

    (void)unused_01;
    (void)unused_02;
    (void)unused_03;
    (void)unused_04;
    (void)unused_06;
    (void)unused_05;

    width_temp.real = (float)mapped_image->width_04;
    /* Separate assignments retain the original multiply-before-divide order. */
    product = mapping->u1 - mapping->u0;
    product *= width_temp.real;
    mapped_u_dx = (long)((product / (float)width) * 65536.0f);
    height_temp.real = (float)mapped_image->height_08;
    product = mapping->u3 - mapping->u0;
    product *= height_temp.real;
    mapped_u_dy = (long)((product / (float)height) * 65536.0f);
    product = mapping->v1 - mapping->v0;
    product *= width_temp.real;
    mapped_v_dx = (long)((product / (float)width) * 65536.0f);
    product = mapping->v3 - mapping->v0;
    product *= height_temp.real;
    mapped_v_dy = (long)((product / (float)height) * 65536.0f);

    source_x_dx = ((source_x_end << 16) - source_x) / width;
    source_y_dy = ((source_y_end << 16) - source_y) / height;
    mapped_width_fixed = mapped_image->width_04 << 16;
    mapped_height_fixed = mapped_image->height_08 << 16;

    mapped_stride = mapped_image->row_stride_14;
    while (mapped_u_dx > mapped_width_fixed) {
        mapped_u_dx -= mapped_width_fixed;
    }
    while (mapped_u_dx < 0) {
        mapped_u_dx += mapped_width_fixed;
    }
    while (mapped_v_dx > mapped_height_fixed) {
        mapped_v_dx -= mapped_height_fixed;
    }
    while (mapped_v_dx < 0) {
        mapped_v_dx += mapped_height_fixed;
    }
    while (mapped_u_dy > mapped_width_fixed) {
        mapped_u_dy -= mapped_width_fixed;
    }
    while (mapped_u_dy < 0) {
        mapped_u_dy += mapped_width_fixed;
    }
    while (mapped_v_dy > mapped_height_fixed) {
        mapped_v_dy -= mapped_height_fixed;
    }
    while (mapped_v_dy < 0) {
        mapped_v_dy += mapped_height_fixed;
    }

    mapped_u = (long)(mapping->u0 * width_temp.real *
                         65536.0f);
    mapped_v = (long)(mapping->v0 * height_temp.real *
                         65536.0f);
    while (mapped_u > mapped_width_fixed) {
        mapped_u %= mapped_width_fixed;
    }
    while (mapped_u < 0) {
        mapped_u += mapped_width_fixed;
    }
    while (mapped_v > mapped_height_fixed) {
        mapped_v %= mapped_height_fixed;
    }
    while (mapped_v < 0) {
        mapped_v += mapped_height_fixed;
    }

    current_source_y = source_y;
    mapped_pixels = mapped_image->pixels_10;
    if (0 >= height) {
        return;
    }

    row = height;
    do {
        long current_source_x;
        long current_u;
        long current_v;
        unsigned char *destination;
        long column;

        current_source_x = source_x;
        current_u = mapped_u;
        current_v = mapped_v;
        destination = destination_pixels;
        /* On the original x86 target this word now holds the source row. */
        width_temp.integer = (long)source_pixels +
                             FtFixed16ToInteger(current_source_y) * source_stride;

        if (width > 0) {
            column = width;
            do {
                const unsigned char *source;
                /* This order reduces the measured RGB allocation mismatch. */
                long blue;
                int green;
                long red;
                unsigned long mapped_blue;

                /* The consumed height word successively holds the X byte
                 * offset, mapped pixel address and zero-extended blue byte. */
                height_temp.integer = FtFixed16ToInteger(current_source_x) * 3;
                source = (const unsigned char *)(width_temp.integer +
                                                height_temp.integer);
                /* The mapped stride counts pixels; RGB triples follow the sum. */
                height_temp.integer = (long)mapped_pixels +
                         (FtFixed16ToInteger(current_v) * mapped_stride +
                          FtFixed16ToInteger(current_u)) * 3;

                red = ((unsigned long)source[0] *
                       (unsigned long)((const unsigned char *)height_temp.integer)[0]) >> 7;
                green = ((unsigned long)source[1] *
                         (unsigned long)((const unsigned char *)height_temp.integer)[1]) >> 7;
                mapped_blue = ((const unsigned char *)height_temp.integer)[2];
                height_temp.integer = 0;
                *(unsigned char *)&height_temp.integer = source[2];
                blue = (mapped_blue * (unsigned long)height_temp.integer) >> 7;
                if (red < 256) {
                    destination[0] = (unsigned char)red;
                } else {
                    destination[0] = 255;
                }
                if (green < 256) {
                    destination[1] = (unsigned char)green;
                } else {
                    destination[1] = 255;
                }
                if (blue < 256) {
                    destination[2] = (unsigned char)blue;
                } else {
                    destination[2] = 255;
                }

                destination += 3;
                current_u += mapped_u_dx;
                current_v += mapped_v_dx;
                current_source_x += source_x_dx;
                if (current_v > mapped_height_fixed) {
                    current_v -= mapped_height_fixed;
                }
                if (current_u > mapped_width_fixed) {
                    current_u -= mapped_width_fixed;
                }
            } while (--column != 0);
        }

        current_source_y += source_y_dy;
        mapped_u += mapped_u_dy;
        mapped_v += mapped_v_dy;
        if (mapped_height_fixed < mapped_v) {
            mapped_v -= mapped_height_fixed;
        }
        if (mapped_u > mapped_width_fixed) {
            mapped_u -= mapped_width_fixed;
        }
        destination_pixels += destination_stride;
    } while (--row != 0);
}


/* Origine : 0x00465120 FillRgb24RectangleWith12. */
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
    long row_stride)
{
    long remaining;
    long gap;

    if (height <= 0) {
        return;
    }

    /* Keep the row gap separate and advance the parameter directly:
     * MSVC then loads stride/width/destination in the original order. */
    gap = row_stride;
    gap -= width * 3;
    do {
        if (width > 0) {
            remaining = width;
            do {
                destination[0] = 12;
                destination += 3;
                --remaining;
                destination[-2] = 12;
                destination[-1] = 12;
            } while (remaining != 0);
        }
        destination += gap;
    } while (--height != 0);
}

/* Origine : 0x00465160 ConvertPaletteIndexRowsToRgb24. */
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
    const unsigned char *palette)
{
    unsigned long palette_offset;
    long row;
    long column;
    long source_row_skip;
    long destination_row_skip;

    if (height > 0) {
        source_row_skip = source_stride - width;
        destination_row_skip = destination_stride - width * 3;
        row = height;
        do {
            if (width > 0) {
                column = width;
                do {
                    palette_offset = (unsigned long)*source;
                    destination += 3;
                    ++source;
                    palette_offset *= 3;
                    destination[-3] = palette[palette_offset];
                    destination[-2] = palette[palette_offset + 1];
                    destination[-1] = palette[palette_offset + 2];
                } while (--column != 0);
            }
            source += source_row_skip;
            destination += destination_row_skip;
        } while (--row != 0);
    }
}


/* Origine : 0x004651E0 ComputeTriangleGeometryBasis. */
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
    const FtPreparedMesh *mesh, long face_index)
{
    double x=lookup->position.x, y=lookup->position.y, z=lookup->position.z;
    float distance, maximum;
    FtVec3d *point_b;
    /* Keep this remainder before the first vector call: ordinary storage
     * lets MSVC defer it, changing subsequent vector and scalar slots. */
    long index_b;
    long index_c,index_a;
    FtVec3d work_a,work_b,points[3],point_d,point_e;
    FtVec3d *destination;
    FtMeshVertex *vertex;
    long edge;
    double delta_u,delta_v;
    FT_GEOMETRY[0].x=(float)(mesh->vertices[mesh->faces[face_index].vertices[0]*3+0]+x);
    FT_GEOMETRY[0].y=(float)(mesh->vertices[mesh->faces[face_index].vertices[0]*3+1]+y);
    FT_GEOMETRY[0].z=(float)(mesh->vertices[mesh->faces[face_index].vertices[0]*3+2]+z);
    FT_GEOMETRY[1].x=(float)(mesh->vertices[mesh->faces[face_index].vertices[1]*3+0]+x);
    FT_GEOMETRY[1].y=(float)(mesh->vertices[mesh->faces[face_index].vertices[1]*3+1]+y);
    FT_GEOMETRY[1].z=(float)(mesh->vertices[mesh->faces[face_index].vertices[1]*3+2]+z);
    FT_GEOMETRY[2].x=(float)(mesh->vertices[mesh->faces[face_index].vertices[2]*3+0]+x);
    FT_GEOMETRY[2].y=(float)(mesh->vertices[mesh->faces[face_index].vertices[2]*3+1]+y);
    FT_GEOMETRY[2].z=(float)(mesh->vertices[mesh->faces[face_index].vertices[2]*3+2]+z);
    *(unsigned long *)(void *)&FT_GEOMETRY[0].u=((unsigned long *)(void *)mesh->uv)[face_index*6+0];
    *(unsigned long *)(void *)&FT_GEOMETRY[0].v=((unsigned long *)(void *)mesh->uv)[face_index*6+1];
    *(unsigned long *)(void *)&FT_GEOMETRY[1].u=((unsigned long *)(void *)mesh->uv)[face_index*6+2];
    *(unsigned long *)(void *)&FT_GEOMETRY[1].v=((unsigned long *)(void *)mesh->uv)[face_index*6+3];
    *(unsigned long *)(void *)&FT_GEOMETRY[2].u=((unsigned long *)(void *)mesh->uv)[face_index*6+4];
    *(unsigned long *)(void *)&FT_GEOMETRY[2].v=((unsigned long *)(void *)mesh->uv)[face_index*6+5];
    destination=points;
    vertex=FT_GEOMETRY;
    do {
        destination->x=vertex->x;
        destination->y=vertex->y;
        destination->z=vertex->z;
        ++vertex;
        ++destination;
    } while (destination<points+3);
    work_a=points[0];
    work_b=points[1];
    maximum=(float)ft_render_squared_distance_vec3d(&work_a,&work_b);
    edge=0;
    work_a=points[1];
    work_b=points[2];
    if ((distance=(float)ft_render_squared_distance_vec3d(&work_a,&work_b))>maximum) {
        edge=1;
        maximum=distance;
    }
    work_a=points[2];
    work_b=points[0];
    if (ft_render_squared_distance_vec3d(&work_a,&work_b)>maximum) edge=2;
    index_a=(edge+1)%3;
    index_b=(edge+2)%3;
    index_c=(edge+3)%3;
    work_a=points[index_c];
    ft_render_subtract_vec3d_in_place(&work_a,&points[index_a]);
    point_b=&points[index_b];
    work_b=*point_b;
    ft_render_subtract_vec3d_in_place(&work_b,&points[index_a]);
    distance=(float)ft_render_length_vec3d(&work_a);
    maximum=(float)ft_render_length_vec3d(&work_b);
    ft_render_normalize_vec3d_in_place(&work_a);
    ft_render_normalize_vec3d_in_place(&work_b);
    /* Keep the product separate so MSVC emits FMUL before FDIV. */
    delta_u=ft_render_dot_vec3d(&work_b,&work_a)*maximum;
    distance=(float)(delta_u/distance);
    work_a=points[index_c];
    ft_render_subtract_vec3d_in_place(&work_a,&points[index_a]);
    ft_render_scale_vec3d_by_float(&work_a,distance);
    ft_render_add_vec3d_in_place(&work_a,&points[index_a]);
    work_b=*point_b;
    ft_render_subtract_vec3d_in_place(&work_b,&work_a);
    point_d=points[index_a];
    ft_render_add_vec3d_in_place(&point_d,&work_b);
    point_e=points[index_c];
    ft_render_add_vec3d_in_place(&point_e,&work_b);
    FT_CORNERS[0].x=(float)points[index_c].x;
    FT_CORNERS[0].y=(float)points[index_c].y;
    FT_CORNERS[0].z=(float)points[index_c].z;
    *(unsigned long *)(void *)&FT_CORNERS[0].u=*(unsigned long *)(void *)&FT_GEOMETRY[index_c].u;
    *(unsigned long *)(void *)&FT_CORNERS[0].v=*(unsigned long *)(void *)&FT_GEOMETRY[index_c].v;
    FT_CORNERS[1].x=(float)points[index_a].x;
    FT_CORNERS[1].y=(float)points[index_a].y;
    FT_CORNERS[1].z=(float)points[index_a].z;
    *(unsigned long *)(void *)&FT_CORNERS[1].u=*(unsigned long *)(void *)&FT_GEOMETRY[index_a].u;
    *(unsigned long *)(void *)&FT_CORNERS[1].v=*(unsigned long *)(void *)&FT_GEOMETRY[index_a].v;
    /* The UV residual uses vertex B; capture its index once for both channels. */
    edge=index_b;
    delta_u=FT_GEOMETRY[edge].u-((FT_CORNERS[0].u-FT_CORNERS[1].u)*distance+FT_CORNERS[1].u);
    delta_v=FT_GEOMETRY[edge].v-((FT_CORNERS[0].v-FT_CORNERS[1].v)*distance+FT_CORNERS[1].v);
    FT_CORNERS[2].x=(float)point_d.x;
    FT_CORNERS[2].y=(float)point_d.y;
    FT_CORNERS[2].z=(float)point_d.z;
    FT_CORNERS[2].u=(float)(FT_CORNERS[1].u+delta_u);
    FT_CORNERS[2].v=(float)(FT_CORNERS[1].v+delta_v);
    FT_CORNERS[3].x=(float)point_e.x;
    FT_CORNERS[3].y=(float)point_e.y;
    FT_CORNERS[3].z=(float)point_e.z;
    FT_CORNERS[3].u=(float)(FT_CORNERS[0].u+delta_u);
    FT_CORNERS[3].v=(float)(FT_CORNERS[0].v+delta_v);
}

/* Origine : 0x00465720 GenerateRgb24TextureFromGeometry. */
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
 *   vector_c: vecteur source de l autre bord.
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
    const FtRgbGeometryControlPartial *control_scale)
{
    /* Separate scalar lifetimes let MSVC reuse its conversion slot; an
     * aggregate frame reserves four extra bytes and changes every offset. */
    float dot_product;
    long pixel_value;
    long green_value, output_offset;
    float red_scale, green_scale, blue_scale;
    long inner_remaining, outer_remaining;
    FtVec3d work_delta, work_point, outer_delta_a, outer_point_a,
        outer_delta_c, outer_point_c;
    float distance_factor;
    long pixel_offset;
    unsigned char *pixel;
    long red_value;
    long blue_value;
    dot_product = (float)ft_render_dot_vec3d_with_normalized_difference(
        dot_reference,
        vector_a,
        dot_subtrahend);
    distance_factor = ft_render_distance_vec3d(vector_a, dot_subtrahend);
    distance_factor = distance_factor * distance_factor;
    distance_factor = 300.0f / (distance_factor + 1.0f);
    if (((double)(((dot_product * control_scale->diffuse_coefficient) *
            color_scale->color_scale_1c) * distance_factor)) >= 0.005) {
        outer_point_a = *vector_a;
        outer_delta_a = *vector_b;
        ft_render_subtract_vec3d_in_place(&outer_delta_a, vector_a);
        ft_render_divide_vec3d_by_float(&outer_delta_a,
                           (float)outer_count);

        outer_point_c = *vector_d;
        outer_delta_c = *vector_c;
        ft_render_subtract_vec3d_in_place(&outer_delta_c,
                             vector_d);
        ft_render_divide_vec3d_by_float(&outer_delta_c,
                           (float)outer_count);

        red_scale = (float)color_scale->red_base_04 *
            control_scale->diffuse_coefficient * color_scale->color_scale_1c;
        green_scale = (float)color_scale->green_base_08 *
            control_scale->diffuse_coefficient * color_scale->color_scale_1c;
        blue_scale = (float)color_scale->blue_base_0c *
            control_scale->diffuse_coefficient * color_scale->color_scale_1c;
        if (outer_count > 0) {
            float inner_divisor;
            inner_divisor = (float)inner_count;
            output_offset = 0;
            outer_remaining = outer_count;

            do {
                work_point = outer_point_a;
                work_delta = outer_point_c;
                ft_render_subtract_vec3d_in_place(&work_delta, &outer_point_a);
                ft_render_divide_vec3d_by_float(&work_delta,
                                   inner_divisor);

                if (inner_count > 0) {
                    pixel_offset = output_offset;
                    inner_remaining = inner_count;

                    do {
                        dot_product = (float)ft_render_dot_vec3d_with_normalized_difference(
                            dot_reference,
                            &work_point,
                            dot_subtrahend);
                        if (dot_product > 0.0f) {
                            distance_factor = ft_render_squared_distance_vec3d(
                                &work_point,
                                dot_subtrahend);
                            distance_factor = 300.0f / (distance_factor + 1.0f);
                            distance_factor = distance_factor * dot_product;
                            pixel = output_rgb + pixel_offset;
                            pixel_value = (long)pixel[0];
                            red_value = (long)(red_scale * distance_factor +
                                pixel_value);
                            pixel_value = (long)pixel[1];
                            green_value = (long)(green_scale * distance_factor +
                                pixel_value);
                            pixel_value = (long)pixel[2];
                            blue_value = (long)(blue_scale * distance_factor +
                                pixel_value);

                            /* Keep the stores in both arms for the original
                             * CMP/store/branch scheduling under /O2. */
                            if (red_value >= 256) {
                                pixel[0] = (unsigned char)red_value;
                                pixel[0] = 255;
                            } else {
                                pixel[0] = (unsigned char)red_value;
                            }
                            if (green_value < 256) {
                                pixel[1] = (unsigned char)green_value;
                            } else {
                                pixel[1] = 255;
                            }
                            if (blue_value >= 256) {
                                pixel[2] = (unsigned char)blue_value;
                                pixel[2] = 255;
                            } else {
                                pixel[2] = (unsigned char)blue_value;
                            }
                        }

                        ft_render_add_vec3d_in_place(&work_point, &work_delta);
                        pixel_offset += 3;
                        inner_remaining--;
                    } while (inner_remaining != 0);
                }

                ft_render_add_vec3d_in_place(&outer_point_a, &outer_delta_a);
                ft_render_add_vec3d_in_place(&outer_point_c, &outer_delta_c);
                output_offset += 768;
                outer_remaining--;
            } while (outer_remaining != 0);
        }
    }
}

/* Origine : 0x00465A40 DotVec3dWithNormalizedDifference. */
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
    const FtVec3d *subtrahend)
{
    FtVec3d difference;

    difference = *minuend;
    ft_render_subtract_vec3d_in_place(&difference, subtrahend);
    ft_render_normalize_vec3d_in_place(&difference);
    return ft_render_dot_vec3d(&difference, reference);
}

/* Origine : 0x00465A90 DotVec3d. */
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
    const FtVec3d *right)
{
    return left->y * right->y +
           left->z * right->z +
           left->x * right->x;
}

/* Origine : 0x00465AB0 ComputeNormalizedDifferenceCrossProduct. */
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
    FtVec3d *result)
{
    FtVec3d first_direction;
    FtVec3d second_direction;

    first_direction = *first;
    ft_render_subtract_vec3d_in_place(&first_direction, origin);
    second_direction = *second;
    ft_render_subtract_vec3d_in_place(&second_direction, origin);
    ft_render_normalize_vec3d_in_place(&first_direction);
    ft_render_normalize_vec3d_in_place(&second_direction);
    ft_render_cross_vec3d(&first_direction, &second_direction, result);
}

/* Origine : 0x00465B30 CrossVec3d. */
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
    FtVec3d *result)
{
    result->x = left->y * right->z - right->y * left->z;
    result->y = right->x * left->z - left->x * right->z;
    result->z = left->x * right->y - right->x * left->y;
}

/* Origine : 0x00465B70 DistanceVec3d. */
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
    const FtVec3d *right)
{
    return sqrt(ComputeSquaredDistanceVec3d(left, right));
}

/* Origine : 0x00465BA0 SquaredDistanceVec3d. */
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
    const FtVec3d *right)
{
    return (left->y - right->y) * (left->y - right->y) +
           (left->z - right->z) * (left->z - right->z) +
           (left->x - right->x) * (left->x - right->x);
}

/* Origine : 0x00465BD0 LengthVec3d. */
/*
 * Calcule la longueur euclidienne d un vecteur 3D.
 *
 * Parameters:
 *   vector: vecteur a mesurer.
 * Returns: longueur du vecteur.
 */
double ft_render_length_vec3d(const FtVec3d *vector)
{
    return sqrt((vector->x * vector->x + vector->y * vector->y) +
                vector->z * vector->z);
}

/* Origine : 0x00465BF0 NormalizeVec3dInPlace. */
/*
 * Normalise un vecteur 3D en place si sa longueur est non nulle.
 *
 * Parameters:
 *   vector: vecteur modifie en place.
 * Returns: nothing.
 */
void ft_render_normalize_vec3d_in_place(FtVec3d *vector)
{
    float length;

    length = (float)ft_render_length_vec3d(vector);
    if (length != 0.0f) {
        ft_render_divide_vec3d_by_float(vector, length);
    }
}

/* Origine : 0x00465C30 DivideVec3dByFloat. */
/*
 * Divise chaque composante d un vecteur 3D par un scalaire.
 *
 * Parameters:
 *   vector: vecteur modifie en place.
 *   divisor: diviseur scalaire.
 * Returns: nothing.
 */
void ft_render_divide_vec3d_by_float(FtVec3d *vector, float divisor)
{
    vector->x /= divisor;
    vector->y /= divisor;
    vector->z /= divisor;
}

/* Origine : 0x00465C50 ScaleVec3dByFloat. */
/*
 * Multiplie chaque composante d un vecteur 3D par un scalaire.
 *
 * Parameters:
 *   vector: vecteur modifie en place.
 *   scale: multiplicateur scalaire.
 * Returns: nothing.
 */
void ft_render_scale_vec3d_by_float(FtVec3d *vector, float scale)
{
    vector->x *= scale;
    vector->y *= scale;
    vector->z *= scale;
}

/* Origine : 0x00465C70 SubtractVec3dInPlace. */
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
    const FtVec3d *subtrahend)
{
    destination->x -= subtrahend->x;
    destination->y -= subtrahend->y;
    destination->z -= subtrahend->z;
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


/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */

/* Origine : 0x0051AEB4 g_FtSignedSquareLookupTable. */
/* Signed squares of -299..+299; ft_render_initialize_signed_square_lookup_table fills it
 * around its centre, entry 299 at 0x0051B360 (0x0051AEB4..0x0051B80F). */
long g_render_signed_square_lookup_table[810];

/* Origine : 0x0051FB70 g_FtOpaqueZeroFillRegion_0051FB70. */
uint8_t g_render_rgb_scratch[8];

/* Origine : 0x0051FCD8 g_FtMeshLightLookupIndices. */
long g_mesh_light_lookup_indices[2];

/* Origine : 0x0051FEB0 g_FtObservedAbsoluteData_0051FEB0. */
FtMeshVertex g_render_face_geometry_vertices[3];

/* Layout XYZUV observe dans ft_render_compute_triangle_geometry_basis. */

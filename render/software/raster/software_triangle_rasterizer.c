/* Audit 2026-10-17: reconstructed bodies 0x00450050-0x00452927 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Initialize scratch buffers and prepare software triangle rasterization.
 *
 * Probable original compilation unit: unproven; functional grouping
 * of FPO routines 0x00450050-0x004528A0.
 * Compiler profile: MSVC 4.2 /O2 /G5
 * Non-FPO kernels remain separate,
 * and shared data retain their existing storage owners.
 */
#include "render/software/raster/software_triangle_rasterizer.h"
#include <stdlib.h>
#include <string.h>
#include "game/data/kernel_workspaces.h"
#include "game/data/global_data_links.h"
#include "render/world/world_scene.h"

/* Origine : 0x0047AEC0 g_FtRdataConstantBlock_0047AEC0. */
const FtRasterUnitConstant g_raster_unit_constant = { 1.0f, 0.0f };

/* Edge deltas of the last prepared triangle: three separate words (the
 * scan conversion reads the third one under its own name). */
/* Origine : 0x005C4328 g_FtObservedAbsoluteData_005C4328. */
int32_t g_raster_scan_delta_z_23;
/* Origine : 0x005C432C g_FtObservedAbsoluteData_005C432C. */
int32_t g_raster_scan_delta_y_12;
/* Origine : 0x005C4330 g_FtObservedAbsoluteData_005C4330. */
int32_t g_raster_scan_delta_y_23;

#define ENTRY_ONE (g_raster_unit_constant.one)
#define UNIT_VALUE (g_raster_unit_constant.one)
#define X1 (*(int32_t *)(g_render_triangle_rasterizer_state + 24))
#define Y1 (*(int32_t *)(g_render_triangle_rasterizer_state + 28))
#define Z1 (*(int32_t *)(g_render_triangle_rasterizer_state + 32))
#define U1 (*(int32_t *)(g_render_triangle_rasterizer_state + 36))
#define V1 (*(int32_t *)(g_render_triangle_rasterizer_state + 40))
#define X2 (*(int32_t *)(g_render_triangle_rasterizer_state + 44))
#define Y2 (*(int32_t *)(g_render_triangle_rasterizer_state + 48))
#define Z2 (*(int32_t *)(g_render_triangle_rasterizer_state + 52))
#define U2 (*(int32_t *)(g_render_triangle_rasterizer_state + 56))
#define V2 (*(int32_t *)(g_render_triangle_rasterizer_state + 60))
#define X3 (*(int32_t *)(g_render_triangle_rasterizer_state + 64))
#define Y3 (*(int32_t *)(g_render_triangle_rasterizer_state + 68))
#define Z3 (*(int32_t *)(g_render_triangle_rasterizer_state + 72))
#define U3 (*(int32_t *)(g_render_triangle_rasterizer_state + 76))
#define V3 (*(int32_t *)(g_render_triangle_rasterizer_state + 80))
#define DU13 (*(int32_t *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 24))
#define DV13 (*(int32_t *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 28))
/* This ordinary store lets MSVC schedule the second depth load before it. */
#define DU12 (*(int32_t *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 32))
#define DV12 (*(int32_t *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 36))
#define DZ13 (*(int32_t *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 40))
#define DZ12 (*(int32_t *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 44))
#define DU23 (*(int32_t *)(g_render_triangle_rasterizer_state + 8))
#define DV23 (*(int32_t *)(g_render_triangle_rasterizer_state + 12))
#define DZ23 g_raster_scan_delta_z_23
#define DY12 g_raster_scan_delta_y_12
#define DY23 g_raster_scan_delta_y_23
#define PIXEL_Y1 (*(int32_t *)(g_render_triangle_rasterizer_state + 96))
#define PIXEL_Y2 (*(int32_t *)(g_render_triangle_rasterizer_state + 100))
#define PIXEL_SPAN12 (*(int32_t *)(g_render_triangle_rasterizer_state + 0))
#define PIXEL_SPAN23 (*(int32_t *)(g_render_triangle_rasterizer_state + 4))
#define SLOPE13 (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 0))
#define SLOPE12 (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 4))
#define SLOPE23 (*(float *)(g_render_triangle_rasterizer_state + 108))
#define LENGTH13_Z (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 8))
#define NEG_DZ13 (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 12))
#define LENGTH12_Z (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 16))
#define NEG_DZ12 (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 20))
#define LENGTH23_Z (*(float *)(g_render_triangle_rasterizer_state + 120))
#define NEG_DZ23 (*(float *)(g_render_triangle_rasterizer_state + 116))
#define LENGTH_SLOPE13 (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x48) + 12))
#define LENGTH_SLOPE12 (*(float *)((g_raster_triangle_scan_workspace.bytes + 0x48) + 24))
#define LENGTH_SLOPE23 (*(float *)(g_render_triangle_rasterizer_state + 112))
#define SIDE_FLAG (*(int32_t *)((g_raster_triangle_scan_workspace.bytes + 0x80) + 48))
#define FT_SCAN_STATE ((int32_t *)g_render_triangle_rasterizer_state)
#define FT_SCAN_PRIMARY_LONG ((int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x48))
#define FT_SCAN_PRIMARY_COPY ((int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x48))
#define FT_SCAN_PRIMARY_FLOAT ((float *)(g_raster_triangle_scan_workspace.bytes + 0x48))
#define FT_SCAN_SECONDARY_LONG ((int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x80))
#define FT_SOFTWARE_RASTERIZER_STATE ((int32_t *)g_render_triangle_rasterizer_state)
#define FT_SOFTWARE_TRIANGLE_OUTPUT ((int32_t *)(g_raster_triangle_scan_workspace.bytes + 0xc0))

/* Origine : 0x004510C0 PrepareSoftwareTriangleEdges. */
/* Prepare mapping differences, perspective factors, and three edge slopes.
 * Parameters: none; consumes the sorted triangle scratch state.
 * Returns: nothing; publishes scan-conversion scratch values and side flag.
 */
void __cdecl ft_raster_prepare_software_triangle_edges(void)
{

    /* Keep the two maximum expressions as values: MSVC then holds the
     * first extent in ECX and gives reciprocal1 its original stack home.
     * Local order also preserves the neighboring sorter and scan converter. */
    int32_t max12;
    double z2;
    int32_t dy12;
    double reciprocal2;
    int32_t dz23;
    double length23;
    int32_t dy13;
    int32_t dx13;
    int32_t dz13;
    double z3;
    int32_t other;
    int32_t dx12;
    int32_t dx23;
    int32_t v1;
    double length12;
    int32_t max13;
    double inverse_y;
    double length13;
    int32_t max23;
    double reciprocal1;
    int32_t first_coordinate;
    int32_t dy23;
    int32_t dz12;

    reciprocal1 = ENTRY_ONE / (double)Z1;
    first_coordinate = U1;
    DU13 = U3 - first_coordinate;
    dz13 = Z3;
    dz13 -= Z1;
    v1 = V1;
    DZ13 = dz13;
    DV13 = V3 - v1;
    dz12 = Z2;
    DU12 = U2 - first_coordinate;
    dz12 -= Z1;
    DZ12 = dz12;
    DV12 = V2 - v1;
    DU23 = U3 - U2;
    DV23 = V3 - V2;
    dz23 = Z3 - Z2;
    DZ23 = dz23;

    dy13 = Y3 - Y1;
    dx13 = X3 - X1;
    max13 = abs(dy13);
    other = abs(dx13);
    max13 = max13 > other ? max13 : other;
    dy12 = Y2 - Y1;
    dx12 = X2 - X1;
    max12 = abs(dy12);
    other = abs(dx12);
    max12 = max12 > other ? max12 : other;
    dx23 = X3 - X2;
    dy23 = Y3 - Y2;
    max23 = abs(dx23);
    other = abs(dy23);
    if (max23 <= other) max23 = other;

    z2 = (double)Z2;
    reciprocal2 = ENTRY_ONE / z2;
    /* Fixed-size clears avoid the unused float-zero pool. Keep the spans and
     * dy publications interleaved: grouping the clears shares a zero register
     * and changes the original immediate stores and conversion scheduling. */
    memset(&SLOPE23, 0, sizeof(SLOPE23));
    memset(&SLOPE13, 0, sizeof(SLOPE13));
    PIXEL_SPAN12 = PIXEL_Y2 - PIXEL_Y1;
    DY12 = dy12;
    memset(&SLOPE12, 0, sizeof(SLOPE12));
    DY23 = dy23;
    PIXEL_SPAN23 = (Y3 >> 8) - ((Y2 - 1) >> 8);
    SIDE_FLAG = 0;

    z3 = (double)Z3;
    length13 = (double)max13;
    length12 = (double)max12;
    LENGTH12_Z = (float)((length12 * reciprocal1) * z2);
    NEG_DZ13 = (float)((double)(-dz13) * reciprocal1);
    LENGTH13_Z = (float)((reciprocal1 * length13) * z3);
    NEG_DZ12 = (float)((double)(-dz12) * reciprocal1);
    length23 = (double)max23;
    /* At +0x243 ST(3) is reciprocal2; captured Z2 is discarded at +0x255. */
    LENGTH23_Z = (float)((reciprocal2 * length23) * z3);
    NEG_DZ23 = (float)((double)(-dz23) * reciprocal2);

    /* The mapping snapshot is finished. Reuse it for the first endpoint of
     * each Y guard, then the final X test, to retain the measured load order. */
    first_coordinate = Y1;
    if (first_coordinate != Y3) {
        inverse_y = UNIT_VALUE / (double)dy13;
        SLOPE13 = (float)((double)dx13 * inverse_y);
        LENGTH_SLOPE13 = (float)(inverse_y * length13);
    }
    first_coordinate = Y1;
    if (first_coordinate != Y2) {
        inverse_y = UNIT_VALUE / (double)dy12;
        SLOPE12 = (float)((double)dx12 * inverse_y);
        LENGTH_SLOPE12 = (float)(inverse_y * length12);
    }
    first_coordinate = Y2;
    if (first_coordinate != Y3) {
        inverse_y = UNIT_VALUE / (double)dy23;
        SLOPE23 = (float)((double)dx23 * inverse_y);
        LENGTH_SLOPE23 = (float)(inverse_y * length23);
    }
    /* TEST AH,41 / JE skips this store only for ordered greater-than. */
    if (!(SLOPE12 > SLOPE13)) SIDE_FLAG = 1;
    if (dy12 == 0) {
        first_coordinate = X1;
        SIDE_FLAG = 0;
        if (X2 < first_coordinate) SIDE_FLAG = 1;
    }
}

/* Origine : 0x00451410 SortSoftwareTriangleVertices. */
/*
 * Selects the minimum, middle and maximum comparison vertices, copies their
 * coordinate and mapping fields into the rasterizer scratch state, then mirrors
 * the five minimum-vertex scratch words to the software triangle output table.
 *
 * Parameters:
 *   primitive: software triangle primitive submitted by ft_raster_rasterize_software_triangle.
 * Returns: nothing.
 */
void ft_raster_sort_software_triangle_vertices(
    const FtSoftwareTrianglePrimitive *primitive)
{
    const int32_t *base;
    int32_t compared_coordinate;
    const int32_t *current_cursor;
    const int32_t *minimum_cursor;
    const int32_t *middle_cursor;
    const int32_t *maximum_cursor;
    /* Declaration order preserves the original sum LEA operand order. */
    int32_t minimum_index;
    int32_t maximum_index;
    int32_t current_index;
    int32_t middle_index;
    int32_t minimum_mapping_second;
    int32_t shifted_minimum_x;
    int32_t maximum_mapping_second;
    int32_t *state;
    int32_t *output;

    base = (const int32_t *)((const unsigned char *)primitive + 8);
    maximum_index = 1;
    current_index = 2;
    minimum_index = maximum_index;
    current_cursor = base + 4;
    do {
        compared_coordinate = *current_cursor;
        if (base[minimum_index * 3 - 2] > compared_coordinate) minimum_index = current_index;
        if (base[maximum_index * 3 - 2] < compared_coordinate) maximum_index = current_index;
        current_cursor += 3;
        ++current_index;
    } while (current_index < 4);

    /* abs emits the original branchless CDQ/XOR/SUB sequence. */
    middle_index = abs(minimum_index - maximum_index);
    if (minimum_index + maximum_index == 3) middle_index = 3;

    /* Retain the original reloads from scratch after the scalar stores. */
    state = (int32_t *)FT_SOFTWARE_RASTERIZER_STATE;
    minimum_cursor = base + minimum_index * 3;
    state[6] = minimum_cursor[-3];
    middle_cursor = base + middle_index * 3;
    state[11] = middle_cursor[-3];
    maximum_cursor = base + maximum_index * 3;
    state[16] = maximum_cursor[-3];
    state[7] = minimum_cursor[-2];
    state[12] = middle_cursor[-2];
    state[17] = maximum_cursor[-2];
    state[8] = minimum_cursor[-1];
    state[13] = middle_cursor[-1];
    state[18] = maximum_cursor[-1];
    state[9] = base[minimum_index * 2 + 7];
    state[14] = base[middle_index * 2 + 7];
    state[19] = base[maximum_index * 2 + 7];
    minimum_mapping_second = base[minimum_index * 2 + 8];
    state[10] = minimum_mapping_second;
    state[15] = base[middle_index * 2 + 8];
    /* Snapshot the last mapping word before converting X. */
    maximum_mapping_second = base[maximum_index * 2 + 8];
    shifted_minimum_x = state[6] >> 8;
    state[20] = maximum_mapping_second;
    state[21] = shifted_minimum_x;
    state[22] = state[11] >> 8;
    state[23] = state[16] >> 8;
    state[24] = state[7] >> 8;
    state[25] = state[12] >> 8;
    state[26] = state[17] >> 8;

    output = (int32_t *)FT_SOFTWARE_TRIANGLE_OUTPUT;
    output[0] = state[6];
    output[1] = state[7];
    output[2] = state[8];
    output[3] = state[9];
    /* Original keeps this word in ECX instead of reloading scratch[10]. */
    output[4] = minimum_mapping_second;
}

/* Raw-word captures preserve the second edge's float bits and integer deltas. */
static __inline void copy_second_triangle_edge(int32_t previous_start, int32_t copied_word)
{
    int32_t saved_slope_or_depth;
    int32_t saved_u_or_length;
    /* This existing scalar alias lets MSVC publish the count before the
     * pending x87 result stores, as in the original scan-conversion body. */
    DY23 = previous_start;
    (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x64)) = copied_word;
    (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x68)) = FT_SCAN_STATE[12];
    copied_word = FT_SCAN_STATE[13];
    saved_slope_or_depth = FT_SCAN_STATE[27];
    (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x6c)) = copied_word;
    copied_word = FT_SCAN_STATE[14];
    saved_u_or_length = FT_SCAN_STATE[2];
    (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x70)) = copied_word;
    FT_SCAN_SECONDARY_LONG[1] = saved_slope_or_depth;
    copied_word = FT_SCAN_STATE[15];
    saved_slope_or_depth = DZ23;
    (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x74)) = copied_word;
    FT_SCAN_SECONDARY_LONG[8] = saved_u_or_length;
    copied_word = FT_SCAN_STATE[3];
    saved_u_or_length = FT_SCAN_STATE[30];
    FT_SCAN_SECONDARY_LONG[9] = copied_word;
    FT_SCAN_SECONDARY_LONG[11] = saved_slope_or_depth;
    copied_word = FT_SCAN_STATE[29];
    FT_SCAN_SECONDARY_LONG[4] = saved_u_or_length;
    FT_SCAN_SECONDARY_LONG[5] = copied_word;
}

/* Origine : 0x004515A0 PrepareSoftwareTriangleScanConversion. */
/*
 * Clips the prepared triangle edge spans against the vertical raster bounds,
 * fills the scan-conversion working records, and dispatches each visible span
 * to the x87 runtime scan kernel.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_raster_prepare_software_triangle_scan_conversion(void)
{
    int32_t minimum_clip_delta;
    int32_t maximum_clip_delta;
    int32_t previous_end;
    int32_t previous_start;
    int32_t fractional_step;
    int32_t first_start;
    int32_t second_start;

    minimum_clip_delta = g_raster_clip_min_y_fixed - FT_SCAN_STATE[7];
    FT_SCAN_STATE[4] = minimum_clip_delta;
    if (minimum_clip_delta < 0) {
        minimum_clip_delta = 0;
    }

    maximum_clip_delta = FT_SCAN_STATE[17] - g_raster_clip_max_y_fixed;
    FT_SCAN_STATE[5] = maximum_clip_delta;
    if (maximum_clip_delta < 0) {
        maximum_clip_delta = 0;
    }

    /* First span: only when it reaches below the top clip and is not empty.
     * The else arm covers both skipped cases. */
    previous_end = DY12;
    if (previous_end > minimum_clip_delta && FT_SCAN_STATE[0] != 0) {
        previous_start = DY23;
        if (previous_start < maximum_clip_delta) {
            previous_end -= maximum_clip_delta;
            previous_end += previous_start;
        }

        FT_SCAN_STATE[4] = minimum_clip_delta;
        first_start = minimum_clip_delta;
        if (first_start == 0) {
            first_start = 256;
            first_start -= FT_SCAN_STATE[7] & 0xff;
        } else {
            FT_SCAN_STATE[4] = minimum_clip_delta;
            first_start += 256;
        }

        FT_SCAN_STATE[5] = maximum_clip_delta;
        DY12 = previous_end;
        FT_SCAN_PRIMARY_COPY[1] = first_start;
        FT_SCAN_PRIMARY_COPY[4] = first_start;
        FT_SCAN_PRIMARY_FLOAT[5] =
            (float)FT_SCAN_PRIMARY_LONG[4] * FT_SCAN_PRIMARY_FLOAT[6];
        FT_SCAN_PRIMARY_FLOAT[2] =
            (float)FT_SCAN_PRIMARY_LONG[4] * FT_SCAN_PRIMARY_FLOAT[3];
        /* Scalar views of these five proven words let MSVC reuse EAX for the
         * transient copies, without allocating an additional saved EBP. */
        (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x64)) = FT_SCAN_STATE[6];
        (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x68)) = FT_SCAN_STATE[7];
        fractional_step = FT_SCAN_STATE[8];
        (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x6c)) = fractional_step;
        FT_SCAN_PRIMARY_COPY[0] = previous_end;
        (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x70)) = FT_SCAN_STATE[9];
        (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0x74)) = FT_SCAN_STATE[10];
        if (previous_start > maximum_clip_delta) {
            --previous_end;
            FT_SCAN_PRIMARY_COPY[0] = previous_end;
        }

        ft_raster_prepare_fpu_triangle_scan();

        /* Read the span words back after the call, the second span count
         * first since the next test uses it. */
        previous_start = DY23;
        maximum_clip_delta = FT_SCAN_STATE[5];
        minimum_clip_delta = FT_SCAN_STATE[4];
        previous_end = DY12;
    } else {
        previous_start = DY23;
    }

    FT_SCAN_STATE[5] = maximum_clip_delta;
    FT_SOFTWARE_RASTERIZER_STATE[4] = minimum_clip_delta;
    if (previous_start < maximum_clip_delta) {
        return;
    }
    if (FT_SCAN_STATE[1] == 0) {
        return;
    }

    FT_SCAN_PRIMARY_COPY[6] = FT_SCAN_STATE[28];
    fractional_step = 256;
    fractional_step -= FT_SCAN_STATE[12] & 0xff;
    FT_SCAN_PRIMARY_COPY[4] = fractional_step;
    if (fractional_step == 256) {
        fractional_step = 0;
    }

    second_start = previous_end + fractional_step;
    FT_SCAN_STATE[4] = minimum_clip_delta;
    FT_SCAN_PRIMARY_COPY[4] = fractional_step;
    FT_SCAN_PRIMARY_LONG[1] = second_start;
    if (previous_end < minimum_clip_delta) {
        fractional_step = minimum_clip_delta;
        fractional_step -= previous_end;
        fractional_step += 256;
        second_start = minimum_clip_delta + 256;
    }

    FT_SCAN_STATE[5] = maximum_clip_delta;
    FT_SCAN_PRIMARY_COPY[1] = second_start;
    FT_SCAN_PRIMARY_COPY[4] = fractional_step;
    FT_SCAN_PRIMARY_FLOAT[2] =
        (float)FT_SCAN_PRIMARY_LONG[1] * FT_SCAN_PRIMARY_FLOAT[3];
    FT_SCAN_PRIMARY_FLOAT[5] =
        (float)FT_SCAN_PRIMARY_LONG[4] * ((float *)FT_SCAN_STATE)[28];
    /* Here MSVC schedules the count subtraction between the two FILDs. */
    previous_start -= maximum_clip_delta;
    second_start = FT_SCAN_STATE[11];
    copy_second_triangle_edge(previous_start, second_start);
    DY12 = previous_start;
    FT_SCAN_PRIMARY_COPY[0] = previous_start;
    ft_raster_prepare_fpu_triangle_scan();
}

/* Origine : 0x00451820 RasterizeSoftwareTriangle. */
/* Publish the primitive flags, sort its vertices, prepare edges and convert spans.
 * Parameters: primitive: native x86 triangle record, at least 72 bytes.
 * Returns: nothing.
 */
void ft_raster_rasterize_software_triangle(
    const FtSoftwareTrianglePrimitive *primitive)
{
    (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0xbc)) = 0;
    if (primitive->type == 21) {
        (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0xbc)) = 1;
        (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0xb8)) = primitive->workspace_word_b8;
    }
    (*(int32_t *)(g_raster_triangle_scan_workspace.bytes + 0xb4)) = primitive->workspace_word_b4;
    ft_raster_sort_software_triangle_vertices(primitive);
    ft_raster_prepare_software_triangle_edges();
    ft_raster_prepare_software_triangle_scan_conversion();
}

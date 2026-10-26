/* Initial car physics and race renderer resources (0x0041E730-0x0041F38D). Original file proven by its constant pool 0x00479950-0x00479987: its 0.0 (0x00479970) is a second copy after the one of the preceding file (0x004798A0). */
#include "simulation/car_physics_initialization.h"
#include "reconstruction/global_data_links.h"

/* Origine : 0x00553288 g_FtDynamicWorldReferencePosition0. */
double g_dynamic_world_reference_position0;
/* Origine : 0x005532B8 g_FtDynamicWorldReferencePosition1. */
double g_dynamic_world_reference_position1;
/* Origine : 0x005532C0 g_FtDynamicWorldReferencePosition2. */
double g_dynamic_world_reference_position2;
/* Origine : 0x005A20C8 g_FtCarPhysicsAccumulator0. */
double g_car_physics_accumulator0;
/* Origine : 0x005A20D8 g_FtCarPhysicsAccumulator1. */
double g_car_physics_accumulator1;
/* Origine : 0x005A20E8 g_FtCarPhysicsAccumulator2. */
double g_car_physics_accumulator2;

#define FT_INITIAL_HEIGHT_OFFSET 1400.0
#define FT_PROJECTION_SCALE -0.5
#define FT_ARENA_ALLOCATED_BYTES g_game_arena_allocated_byte_count
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_CAR_AUXILIARY_BASE g_sim_car_camera_base
#define FT_CAR_STATE_BASE g_car_state_base
#define FT_WORLD_REFERENCE_0 g_dynamic_world_reference_position0
#define FT_WORLD_REFERENCE_1 g_dynamic_world_reference_position1
#define FT_WORLD_REFERENCE_2 g_dynamic_world_reference_position2
#define FT_PHYSICS_ACCUMULATOR_0 g_car_physics_accumulator0
#define FT_PHYSICS_ACCUMULATOR_1 g_car_physics_accumulator1
#define FT_PHYSICS_ACCUMULATOR_2 g_car_physics_accumulator2
#define FT_DISTANCE_GATE_FLAG g_dynamic_world_object_distance_gate_flag
#define FT_AUXILIARY_AT(byte_offset) \
    (*(FtSimCarCamera *)((uint8_t *)(uintptr_t) \
        FT_CAR_AUXILIARY_BASE + (byte_offset)))
#define FT_CAR_AT(byte_offset) \
    (*(FtSimCar *)((uint8_t *)(uintptr_t) \
        FT_CAR_STATE_BASE + (byte_offset)))

/* Origine : 0x0041E730 InitializeCarPhysicsByOffset41E730. */
void ft_sim_initialize_car_cameras(void)
{
    int32_t auxiliary_offset;
    int32_t car_state_offset;
    int32_t car_index;

    /* W12 PHASE: allocate one auxiliary physics record per active car. */
    FT_CAR_AUXILIARY_BASE = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        (uint32_t)FT_ACTIVE_CAR_COUNT * FT_CAR_AUXILIARY_STATE_SIZE);
    FT_ARENA_ALLOCATED_BYTES +=
        (uint32_t)FT_ACTIVE_CAR_COUNT * FT_CAR_AUXILIARY_STATE_SIZE;
    if (FT_CAR_AUXILIARY_BASE == 0u) {
        ft_app_fatal_out_of_memory();
    }

    /* W12 PHASE: initialize each record from the corresponding car state. */
    car_index = 0;
    if (FT_ACTIVE_CAR_COUNT > 0) {
        car_state_offset = 0;
        auxiliary_offset = 0;
        do {
            FT_AUXILIARY_AT(auxiliary_offset).height_above_car = 400;
            FT_AUXILIARY_AT(auxiliary_offset).distance = 400;
            FT_AUXILIARY_AT(auxiliary_offset).base_pitch_tenth_deg = 420.0;
            FT_AUXILIARY_AT(auxiliary_offset).pitch_tenth_deg = 450.0;
            FT_AUXILIARY_AT(auxiliary_offset).height =
                FT_CAR_AT(car_state_offset).position_y +
                FT_INITIAL_HEIGHT_OFFSET;
            FT_AUXILIARY_AT(auxiliary_offset).yaw_rad =
                FT_CAR_AT(car_state_offset).heading_rad;
            FT_AUXILIARY_AT(auxiliary_offset).projection_scale_x = 200;
            FT_AUXILIARY_AT(auxiliary_offset).projection_scale_y = 164;
            FT_AUXILIARY_AT(auxiliary_offset).depth_bias = 25.0;
            FT_AUXILIARY_AT(auxiliary_offset).extra_height = 0.0;
            FT_AUXILIARY_AT(auxiliary_offset).terrain_height_offset = 0.0;

            FT_AUXILIARY_AT(auxiliary_offset).chase_x =
                (double)FT_AUXILIARY_AT(auxiliary_offset)
                    .distance *
                    cos(FT_AUXILIARY_AT(auxiliary_offset).yaw_rad) *
                    FT_PROJECTION_SCALE +
                FT_CAR_AT(car_state_offset).position_x;
            FT_AUXILIARY_AT(auxiliary_offset).chase_y =
                FT_CAR_AT(car_state_offset).position_y;
            FT_AUXILIARY_AT(auxiliary_offset).chase_z =
                (double)FT_AUXILIARY_AT(auxiliary_offset)
                    .distance *
                    sin(FT_AUXILIARY_AT(auxiliary_offset).yaw_rad) *
                    FT_PROJECTION_SCALE +
                FT_CAR_AT(car_state_offset).position_z;
            FT_AUXILIARY_AT(auxiliary_offset).target_yaw_rad =
                FT_CAR_AT(car_state_offset).heading_rad;
            FT_AUXILIARY_AT(auxiliary_offset).target_pitch_rad =
                FT_CAR_AT(car_state_offset).pitch_rad;

            car_state_offset += FT_CAR_STATE_SIZE;
            auxiliary_offset += FT_CAR_AUXILIARY_STATE_SIZE;
            ++car_index;
        } while (FT_ACTIVE_CAR_COUNT > car_index);
    }

    /* W12 PHASE: reset the shared reference and accumulator state. */
    FT_WORLD_REFERENCE_2 = 25600.0;
    FT_WORLD_REFERENCE_1 = 0.0;
    FT_WORLD_REFERENCE_0 = 25600.0;
    FT_PHYSICS_ACCUMULATOR_0 = 0.0;
    FT_PHYSICS_ACCUMULATOR_2 = 0.0;
    FT_PHYSICS_ACCUMULATOR_1 = 0.0;
    FT_DISTANCE_GATE_FLAG = 0;
}
#undef FT_INITIAL_HEIGHT_OFFSET
#undef FT_PROJECTION_SCALE
#undef FT_ARENA_ALLOCATED_BYTES
#undef FT_MAIN_MEMORY_ARENA
#undef FT_ACTIVE_CAR_COUNT
#undef FT_CAR_AUXILIARY_BASE
#undef FT_CAR_STATE_BASE
#undef FT_WORLD_REFERENCE_0
#undef FT_WORLD_REFERENCE_1
#undef FT_WORLD_REFERENCE_2
#undef FT_PHYSICS_ACCUMULATOR_0
#undef FT_PHYSICS_ACCUMULATOR_1
#undef FT_PHYSICS_ACCUMULATOR_2
#undef FT_DISTANCE_GATE_FLAG
#undef FT_AUXILIARY_AT
#undef FT_CAR_AT

#define FT_RACE_RENDERER_DESCRIPTOR_BASE g_race_hud_configuration
#define FT_DWORD_PTR(address) ((int32_t *)(uintptr_t)(address))
#define FT_ADDRESS_PTR(address) ((FtAddress32 *)(uintptr_t)(address))
#define FT_RESOURCE_DESCRIPTOR (*(int32_t * *)&g_race_panel_layout)

/* Origine : 0x0041E980 InitializeRaceRendererResources. */
/* Builds all race renderer resources, including the repeated final command.
 * Parameters: none. Returns: nothing. */
void ft_sim_initialize_race_renderer_resources(void)
{
    /* Words 0 and 3 are untouched in the original 32-byte descriptor. */
    int32_t command[8];
    int32_t *descriptor;
    FtAddress32 primary_picture;
    FtAddress32 signs_picture;
    int32_t pitch;
    int32_t source_offset;
    FtAddress32 *output;
    int32_t row;
    int32_t column;
    int32_t remaining;
    int32_t pixel_offset;
    if (g_race_render_configuration_index == 0) {
        primary_picture = g_app_s_pan_gfx_pic_data;
        signs_picture = g_app_s_signs_pic_data;
        g_race_panel_picture = primary_picture;
        g_race_panel_secondary_picture = primary_picture;
        FT_RACE_RENDERER_DESCRIPTOR_BASE = (FtAddress32)(uintptr_t)((uint8_t *)&g_race_hud_configuration_s[0]);
        g_race_panel_resource_pitch = 123;
        g_race_panel_picture_pitch = 56;
        g_race_signs_picture = signs_picture;
        /* This position keeps the preceding picture loads first in MSVC 4.2. */
        (*(int32_t * *)&g_race_panel_layout) = (int32_t *)&g_race_panel_layout_s[0];
    }
    if (g_race_render_configuration_index == 1) {
        primary_picture = g_app_n_pan_gfx_pic_data;
        signs_picture = g_app_n_signs_pic_data;
        g_race_panel_picture = primary_picture;
        g_race_panel_secondary_picture = primary_picture;
        FT_RACE_RENDERER_DESCRIPTOR_BASE = (FtAddress32)(uintptr_t)((uint8_t *)&g_race_hud_configuration_n[0]);
        g_race_panel_resource_pitch = 227;
        g_race_panel_picture_pitch = 112;
        g_race_signs_picture = signs_picture;
        (*(int32_t * *)&g_race_panel_layout) = (int32_t *)&g_race_panel_layout_n[0];
    }
    if (g_race_render_configuration_index == 2) {
        primary_picture = g_app_h_pan1_pic_data;
        signs_picture = g_app_h_signs_pic_data;
        g_race_panel_picture = primary_picture;
        g_race_panel_secondary_picture = g_app_h_pan2_pic_data;
        g_race_signs_picture = signs_picture;
        g_race_panel_resource_pitch = 256;
        (*(int32_t * *)&g_race_panel_layout) = (int32_t *)&g_race_panel_layout_h[0];
        FT_RACE_RENDERER_DESCRIPTOR_BASE = (FtAddress32)(uintptr_t)((uint8_t *)&g_race_hud_configuration_h[0]);
        g_race_panel_picture_pitch = 256;
    }
    ft_app_select_race_render_configuration();
    descriptor = (int32_t *)((unsigned char *)FT_RESOURCE_DESCRIPTOR + 0);
    command[1] = descriptor[2];
    pitch = g_race_panel_resource_pitch;
    command[2] = descriptor[3];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = descriptor[1] * pitch + descriptor[0] + (int32_t)(g_race_panel_picture) + 846;
    g_race_resource_handles[0] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    /* Later 16-byte records are indexed straight from the table, and the loops
     * below keep only the row offset in the pointer: the original folds each
     * record start into the load displacement. */
    command[1] = FT_RESOURCE_DESCRIPTOR[6];
    pitch = g_race_panel_resource_pitch;
    command[2] = FT_RESOURCE_DESCRIPTOR[7];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = FT_RESOURCE_DESCRIPTOR[5] * pitch + FT_RESOURCE_DESCRIPTOR[4] + (int32_t)(g_race_panel_picture) + 846;
    g_race_resource_handles[1] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = FT_RESOURCE_DESCRIPTOR[10];
    pitch = g_race_panel_resource_pitch;
    command[2] = FT_RESOURCE_DESCRIPTOR[11];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = FT_RESOURCE_DESCRIPTOR[9] * pitch + FT_RESOURCE_DESCRIPTOR[8] + (int32_t)(g_race_panel_picture) + 846;
    g_race_resource_handles[2] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = FT_RESOURCE_DESCRIPTOR[14];
    pitch = g_race_panel_resource_pitch;
    command[2] = FT_RESOURCE_DESCRIPTOR[15];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = FT_RESOURCE_DESCRIPTOR[13] * pitch + FT_RESOURCE_DESCRIPTOR[12] + (int32_t)(g_race_panel_picture) + 846;
    g_race_resource_handles[3] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = FT_RESOURCE_DESCRIPTOR[106];
    pitch = g_race_panel_resource_pitch;
    command[2] = FT_RESOURCE_DESCRIPTOR[107];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = FT_RESOURCE_DESCRIPTOR[105] * pitch + FT_RESOURCE_DESCRIPTOR[104] + (int32_t)(g_race_panel_picture) + 846;
    g_race_resource_handles[4] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    output = (FtAddress32 *)&g_race_resource_handles[5];
    source_offset = 0;
    do {
        descriptor = (int32_t *)((unsigned char *)FT_RESOURCE_DESCRIPTOR + source_offset);
        command[1] = descriptor[18];
        pitch = g_race_panel_resource_pitch;
        command[2] = descriptor[19];
        command[5] = pitch;
        command[6] = 0;
        command[7] = 0;
        command[4] = descriptor[17] * pitch + descriptor[16] + (int32_t)(g_race_panel_secondary_picture) + 846;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
        ++output;
        source_offset += 16;
    } while (source_offset < 144);
    output = (FtAddress32 *)&g_race_resource_handles[14];
    source_offset = 0;
    do {
        descriptor = (int32_t *)((unsigned char *)FT_RESOURCE_DESCRIPTOR + source_offset);
        command[1] = descriptor[110];
        pitch = g_race_panel_resource_pitch;
        command[2] = descriptor[111];
        command[5] = pitch;
        command[6] = 0;
        command[7] = 0;
        command[4] = descriptor[109] * pitch + descriptor[108] + (int32_t)(g_race_panel_picture) + 846;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
        ++output;
        source_offset += 16;
    } while (source_offset < 48);
    row = 0;
    pitch = 227;
    do {
        descriptor = FT_RESOURCE_DESCRIPTOR;
        command[1] = descriptor[134];
        command[2] = descriptor[135];
        command[5] = pitch;
        command[6] = 0;
        command[7] = 0;
        command[4] = (descriptor[135] * row + descriptor[133]) * 227 +
            descriptor[132] + (int32_t)g_app_n_pan_gfx_pic_data + 846;
        ++row;
        g_race_resource_handles[(0x00528650 - 0x005285E0) / 4 + row] =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    } while (row < 4);
    row = 0;
    do {
        column = 0;
        do {
            descriptor = FT_RESOURCE_DESCRIPTOR;
            pitch = g_race_panel_picture_pitch;
            command[1] = descriptor[138];
            command[2] = descriptor[139];
            command[5] = pitch;
            command[6] = 0;
            command[7] = 0;
            command[4] = (descriptor[139] * row + descriptor[137]) *
                g_race_panel_picture_pitch + descriptor[138] * column +
                descriptor[136] + (int32_t)(g_race_signs_picture) + 846;
            g_race_resource_handles[(0x00528664 - 0x005285E0) / 4 + row * 4 + column] =
                (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
            ++column;
        } while (column < 4);
        ++row;
    } while (row < 4);
    output = (FtAddress32 *)&g_race_resource_handles[69];
    pixel_offset = 0;
    do {
        command[1] = 29;
        command[2] = 24;
        command[5] = 256;
        command[6] = 0;
        command[7] = 0;
        command[4] = (int32_t)g_app_system_graphics_data + pixel_offset + 21553;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
        ++output;
        pixel_offset += 6144;
    } while (pixel_offset < 36864);
    output = (FtAddress32 *)&g_race_resource_handles[75];
    source_offset = 0;
    do {
        pixel_offset = source_offset;
        remaining = 4;
        do {
            command[1] = 51;
            command[2] = 44;
            command[5] = 256;
            command[6] = 0;
            command[7] = 0;
            command[4] = (int32_t)g_app_system_graphics_data + pixel_offset + 846;
            *output =
                (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
            ++output;
            pixel_offset += 51;
            --remaining;
        } while (remaining != 0);
        source_offset += 11264;
    } while (source_offset < 33792);
    output = (FtAddress32 *)&g_race_resource_handles[97];
    source_offset = 0;
    do {
        pixel_offset = source_offset;
        remaining = 4;
        do {
            command[1] = 12;
            command[2] = 17;
            command[5] = 227;
            command[6] = 0;
            command[7] = 0;
            command[4] = (int32_t)g_app_n_pan_gfx_pic_data + pixel_offset + 32408;
            *output =
                (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
            ++output;
            pixel_offset += 3859;
            --remaining;
        } while (remaining != 0);
        source_offset += 12;
    } while (source_offset < 36);
    output = (FtAddress32 *)&g_race_resource_handles[87];
    source_offset = 0;
    do {
        pixel_offset = source_offset;
        remaining = 5;
        do {
            command[1] = 24;
            command[2] = 23;
            command[5] = 227;
            command[6] = 0;
            command[7] = 0;
            command[4] = (int32_t)g_app_n_pan_gfx_pic_data + pixel_offset + 929;
            *output =
                (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
            ++output;
            pixel_offset += 24;
            --remaining;
        } while (remaining != 0);
        source_offset += 5221;
    } while (source_offset < 10442);
    command[1] = 7;
    command[2] = 120;
    command[5] = 227;
    command[6] = 0;
    command[7] = 0;
    command[4] = (int32_t)g_app_n_pan_gfx_pic_data + 32399;
    g_race_resource_handles[131] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = 7;
    command[2] = 300;
    command[5] = 256;
    command[6] = 0;
    command[7] = 0;
    command[4] = (int32_t)g_app_h_pan2_pic_data + 1071;
    g_race_resource_handles[132] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = 17;
    command[2] = 12;
    command[5] = 227;
    command[6] = 0;
    command[7] = 0;
    command[4] = (int32_t)g_app_n_pan_gfx_pic_data + 47844;
    g_race_resource_handles[133] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = 153;
    command[2] = 50;
    command[5] = 256;
    command[6] = 0;
    command[7] = 0;
    command[4] = (int32_t)g_app_system_graphics_data + 49486;
    g_race_resource_handles[109] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = 28;
    command[2] = 25;
    command[5] = 256;
    command[6] = 0;
    command[7] = 0;
    command[4] = (int32_t)g_app_system_graphics_data + 1050;
    g_race_resource_handles[130] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = 89;
    command[2] = 84;
    command[5] = 242;
    command[6] = 11264;
    command[7] = 10752;
    command[4] = (int32_t)g_app_system_graphics2_data + 999;
    g_race_resource_handles[110] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = 89;
    command[2] = 84;
    command[5] = 242;
    command[6] = 11264;
    command[7] = 10752;
    command[4] = (int32_t)g_app_system_graphics2_data + 22142;
    g_race_resource_handles[111] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    command[1] = 89;
    command[2] = 84;
    command[5] = 242;
    command[6] = 11264;
    command[7] = 10752;
    command[4] = (int32_t)g_app_system_graphics2_data + 22231;
    g_race_resource_handles[112] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    output = (FtAddress32 *)&g_race_resource_handles[118];
    pixel_offset = 0;
    do {
        command[1] = 61;
        command[2] = 103;
        command[5] = 207;
        command[6] = 7680;
        command[7] = 13056;
        command[4] = (int32_t)g_app_pokal_pic_data + pixel_offset + 846;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
        ++output;
        pixel_offset += 61;
    } while (pixel_offset < 183);
    output = (FtAddress32 *)&g_race_resource_handles[121];
    pixel_offset = 0;
    do {
        command[1] = 61;
        command[2] = 94;
        command[5] = 207;
        command[6] = 7680;
        command[7] = 12032;
        command[4] = (int32_t)g_app_pokal_pic_data + pixel_offset + 22167;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
        ++output;
        pixel_offset += 61;
    } while (pixel_offset < 183);
    /* Original repeats the previous command before overwriting this handle. */
    g_race_resource_handles[124] =
        (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
    output = (FtAddress32 *)&g_race_resource_handles[124];
    pixel_offset = 0;
    do {
        command[1] = 69;
        command[2] = 136;
        command[5] = 207;
        command[6] = 8704;
        command[7] = 17408;
        command[4] = (int32_t)g_app_pokal_pic_data + pixel_offset + 41625;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
        ++output;
        pixel_offset += 69;
    } while (pixel_offset < 207);
    output = (FtAddress32 *)&g_race_resource_handles[127];
    pixel_offset = 0;
    do {
        command[1] = 61;
        command[2] = 93;
        command[5] = 207;
        command[6] = 7680;
        command[7] = 11776;
        command[4] = (int32_t)g_app_pokal_pic_data + pixel_offset + 69777;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, 0);
        ++output;
        pixel_offset += 61;
    } while (pixel_offset < 183);
}
#undef FT_RACE_RENDERER_DESCRIPTOR_BASE
#undef FT_DWORD_PTR
#undef FT_ADDRESS_PTR
#undef FT_RESOURCE_DESCRIPTOR


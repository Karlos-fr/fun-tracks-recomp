/* ft_sim_update_plot_object (0x0042E860). Original file: its only constant 1/1024
 * (0x0047A0F0) is repeated by the routines before and after it (0x0047A0E8,
 * 0x0047A0F8).
 */
#include "simulation/update_plot_object.h"

/* Origine : 0x0042E860 UpdatePlotObject. */
/* Update a fixed-point plot object, publish its mesh angle, and retire it.
 * Parameters: state is the 56-byte movement record; object_index selects
 * the mesh record and 32-byte owner slot. Returns: none.
 */
void ft_sim_update_plot_object(FtPlotMoveState *state, long object_index)
{
    long angle;
    long angular_velocity;
    long shape_variant;
    long owner_offset;
    unsigned char *owner_base;
    FtPlotObjectDynamicWorldOwnerSlotPartial *owner_slot;
    long velocity_z;
    long position_x;
    long position_y;
    long position_z;
    double scaled_x;
    double scaled_z;

    /* Preserve the original angle-before-angular-velocity reads. */
    angle = state->angle_24;
    angular_velocity = state->angular_velocity_28;
    shape_variant = state->shape_variant_2c;
    if (shape_variant < 0 || shape_variant > 1) {
        shape_variant = 0;
    }

    if (state->age_30 == 0) {
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].vertex_count_00 = 1;
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].polygon_count_04 = 1;
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].vertex_x_08 = 0;
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].vertex_y_0c = 0;
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].vertex_z_10 = 0;
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].polygon_field_14 = shape_variant + 1;
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].polygon_field_18 = 0;
        FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].polygon_field_1c = angle / 1024;
        owner_base = (*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994);
        ft_scene_initialize_spatial_object(
            (void *)(owner_base +
                object_index * FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE),
            &FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index], 0, 200, 0, 0, 0);
    }

    owner_offset = object_index * FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE;
    ((FtPlotObjectDynamicWorldOwnerSlotPartial *)
        ((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->position_x_04 =
        state->position_x_04 / 1024;
    ((FtPlotObjectDynamicWorldOwnerSlotPartial *)
        ((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->position_y_08 =
        state->position_y_08 / 1024;
    ((FtPlotObjectDynamicWorldOwnerSlotPartial *)
        ((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->position_z_0c =
        state->position_z_0c / 1024;
    ((FtPlotObjectDynamicWorldOwnerSlotPartial *)
        ((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->angle_x_10 = 0;
    ((FtPlotObjectDynamicWorldOwnerSlotPartial *)
        ((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->angle_y_14 = 0;
    ((FtPlotObjectDynamicWorldOwnerSlotPartial *)
        ((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->angle_z_18 = 0;
    /* Original writes the mesh angle again; owner +28 is only tested. */
    FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS[object_index].polygon_field_1c = angle / 1024;

    owner_base = (*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994);
    owner_slot = (FtPlotObjectDynamicWorldOwnerSlotPartial *)
        (owner_base + owner_offset);

    if (owner_slot->angle_1c != 0) {
        if (ft_scene_move_world_object(owner_slot) != 0) {
            ft_diag_debug_log(FT_PLOT_OBJECT_UPDATE_PLOT_MOVE_ERROR);
        }
    } else {
        ft_scene_insert_world_spatial_object(owner_slot);
    }

    position_x = state->position_x_04 + state->velocity_x_10;
    position_y = state->position_y_08 + state->velocity_y_14;
    state->position_x_04 = position_x;
    position_z = state->position_z_0c;
    state->position_y_08 = position_y;
    velocity_z = state->velocity_z_18;
    state->position_z_0c = position_z + velocity_z;
    scaled_x = (double)state->velocity_x_10 * state->horizontal_damping_1c;
    scaled_x *= 0.0009765625;
    state->velocity_x_10 = (long)scaled_x;
    state->velocity_y_14 += state->vertical_acceleration_20;
    scaled_z = (double)velocity_z * state->horizontal_damping_1c;
    scaled_z *= 0.0009765625;
    state->velocity_z_18 = (long)scaled_z;

    angle += angular_velocity;
    ++state->age_30;
    if (state->lifetime_34 <= state->age_30) {
        /* The original reloads the base after the movement calls. */
        owner_offset += (long)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994);
        ft_scene_remove_world_spatial_object((void *)owner_offset);
        state->type_00 = 0;
    }
    state->angle_24 = angle;
}

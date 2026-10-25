/*
 * ft_sim_update_car_looping_sound_voices, ft_sim_update_ghost_car_objects: one original source file
 * (0x004453E0, 0x00445A60).
 * Boundary with the previous file (update_active_car_sound_response): 120.0 at
 * 0x0047ACC0 and 0x0047AC88; 0.8 at 0x0047ACD0 and 0x0047AC90; 1500.0 at 0x0047ACD8 and
 * 0x0047AC98.
 * No duplicated constant between ft_sim_update_car_looping_sound_voices and ft_sim_update_ghost_car_objects:
 * kept together. Routines of other units follow (0x00445D30...).
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_car_looping_sound_voices.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* update car looping sound voices */
/* Distance attenuation and response tables for looping car sounds.
 */

/* Native views of the existing pointer storage; neither creates storage.
 * The pointer lvalue for the ghost preserves the original FILD/FSUB order.
 * The car alias is the existing relocation alias of g_car_state_base. */
#define FT_LOOP_SOUND_GHOST (*(unsigned char **)&g_ghost_object_transforms)
#define FT_LOOP_SOUND_CARS ((unsigned char *)(*(FtCarRecSound * *)&g_car_state_base))

/* The shared secondary-distance calculation keeps both magnitudes on x87.
 * The result is truncated to long before the caller takes its square root.
 * This is a reconstruction helper, not an identified original routine. */
static __inline long FtLoopSoundSquaredDistance(double x, double z)
{
    x = fabs(x);
    z = fabs(z);
    return (long)(x * x + z * z);
}

/* Each lookup has its own voice lifetime; the active car base and index
 * are read again after ft_audio_resolve_sound_voice_handle, as in the original.
 * Inlined at both call sites; no additional COFF body is emitted. */
static __inline void FtUpdateCarLoopVoice(long handle, long pitch,
    long response_index, double attenuation, long volume_offset)
{
    FtActiveSoundVoicePartial *voice = ft_audio_resolve_sound_voice_handle(handle);
    if (voice != 0) {
        voice->field_10 = pitch;
        voice->field_0c = (long)(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_BYTE(
            FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_ACTIVE,
            volume_offset + response_index) * attenuation *
            650.0);
    }
}

/* Origine : 0x004453E0 UpdateCarLoopingSoundVoices. */
/* Updates two car voices and an optional ghost voice.
 * Parameters: none. Returns: nothing.
 */
void ft_sim_update_car_looping_sound_voices(void)
{
    FtCarSoundStatePartial *car;
    unsigned char *reference;
    unsigned char *voice;
    long car_offset;
    long reference_offset;
    long squared_distance;
    long response_index;
    long pitch;
    double delta_x;
    double delta_z;

    /* Each mode path reloads the car base; the two cars in mode 1 share
     * that snapshot, while the final 0x604 test reads a fresh base. */
    car_offset = g_app_active_race_participant_index * 18508;
    car = (FtCarSoundStatePartial *)(FT_LOOP_SOUND_CARS + car_offset);
    if (car->state_flag_354 == 0 && car->state_flag_358 == 0 && car->state_flag_35c == 0) {
        if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
            ((g_FtRaceModeByOffset55306C == 0 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG((reference = (unsigned char *)(*(FtCarRecSound * *)&g_car_state_base)),0x528) == 1) ||
             (g_FtRaceModeByOffset55306C == 1 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG((reference = (unsigned char *)(*(FtCarRecSound * *)&g_car_state_base)),0x528) == 1 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(reference,18508+0x528) == 1)) &&
            g_car_sound_reference_variant != 3 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(((unsigned char *)(*(FtCarRecSound * *)&g_car_state_base)),0x604) != 1) {
            reference_offset = (g_app_selected_track_index * 3 + g_car_sound_reference_variant) * 20;
            delta_x = fabs(car->position_00 - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_REFERENCE(reference_offset));
            delta_z = fabs(car->position_10 - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_REFERENCE(reference_offset+8));
        } else {
            reference = FT_LOOP_SOUND_CARS + g_app_observed_car_index * 18508;
            delta_x = fabs(car->position_00 - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(reference,0));
            delta_z = fabs(car->position_10 - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(reference,16));
        }
        if (delta_x != 0.0 || delta_z != 0.0) {
            delta_x *= 0.8;
            delta_z *= 0.8;
        }
        /* Once the squared distance is consumed, delta_z retains the gain.
         * Reusing this finished magnitude preserves the two-slot x87 frame. */
        squared_distance = (long)(delta_x * delta_x + delta_z * delta_z);
        if (squared_distance != 0)
            delta_z = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
        else
            delta_z = 1.0;
        if (0.0 > delta_z)
            delta_z = 0.0;
        if (g_FtRaceModeByOffset55306C == 1 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG((unsigned char *)g_track_region_name,24) == 0) {
            squared_distance = FtLoopSoundSquaredDistance(
                car->position_00 - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(
                    FT_LOOP_SOUND_CARS,18508),
                car->position_10 - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(
                    FT_LOOP_SOUND_CARS,18508+16));
            if (squared_distance != 0)
                delta_x = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
            else
                delta_x = (1500 - squared_distance) / 1500;
            if (!(delta_z >= delta_x))
                delta_z = delta_x;
        }
        response_index = (long)FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE((unsigned char *)car,0x288) * 2;
        if (response_index > 199) response_index = 199;
        if (response_index < 1) response_index = 1;
        pitch = FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_BYTE(FT_LOOP_SOUND_CARS+car_offset,0x658+response_index) * 600 + 20000;
        FtUpdateCarLoopVoice(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(
            (unsigned char *)car,0x650), pitch, response_index, delta_z, 0x71f);
        car_offset = g_app_active_race_participant_index * 18508;
        pitch = FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_BYTE(FT_LOOP_SOUND_CARS+car_offset,0x7e8+response_index) * 600 + 20000;
        FtUpdateCarLoopVoice(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(
            FT_LOOP_SOUND_CARS+car_offset,0x654), pitch,
            response_index, delta_z, 0x8af);
    } else {
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG((unsigned char *)car,0x650));
        if (voice != 0) FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(voice,12) = 0;
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG((FT_LOOP_SOUND_CARS + g_app_active_race_participant_index * 18508),0x654));
        if (voice != 0) FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(voice,12) = 0;
    }
    if (FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(g_FtObservedAbsoluteData_00553068,0) != 1 || g_FtCdTrackSelectionByOffset527F6C != 2)
        return;
    car = (FtCarSoundStatePartial *)(FT_LOOP_SOUND_CARS + g_app_active_race_participant_index * 18508);
    if (car->state_flag_354 == 0 && car->state_flag_358 == 0 && car->state_flag_35c == 0) {
        if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
            ((g_FtRaceModeByOffset55306C == 0 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG((reference = (unsigned char *)(*(FtCarRecSound * *)&g_car_state_base)),0x528) == 1) ||
             (g_FtRaceModeByOffset55306C == 1 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG((reference = (unsigned char *)(*(FtCarRecSound * *)&g_car_state_base)),0x528) == 1 && FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(reference,18508+0x528) == 1))) {
            reference_offset = (g_app_selected_track_index * 3 + g_car_sound_reference_variant) * 20;
            delta_x = fabs((double)FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(FT_LOOP_SOUND_GHOST,4) - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_REFERENCE(reference_offset));
            delta_z = fabs((double)FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(FT_LOOP_SOUND_GHOST,12) - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_REFERENCE(reference_offset+8));
        } else {
            reference = FT_LOOP_SOUND_CARS + g_app_observed_car_index * 18508;
            delta_x = fabs((double)FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(FT_LOOP_SOUND_GHOST,4) - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(reference,0));
            delta_z = fabs((double)FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(FT_LOOP_SOUND_GHOST,12) - FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(reference,16));
        }
        squared_distance = (long)(delta_x * delta_x + delta_z * delta_z);
        if (squared_distance != 0)
            delta_z = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
        else
            delta_z = 1.0;
        if (0.0 > delta_z) delta_z = 0.0;
        if (g_FtRaceModeByOffset55306C == 1) {
            squared_distance = FtLoopSoundSquaredDistance(
                (double)FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(
                    FT_LOOP_SOUND_GHOST,4) -
                    FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(
                        FT_LOOP_SOUND_CARS,18508),
                (double)FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(
                    FT_LOOP_SOUND_GHOST,12) -
                    FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(
                        FT_LOOP_SOUND_CARS,18508+16));
            if (squared_distance != 0)
                delta_x = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
            else
                delta_x = (1500 - squared_distance) / 1500;
            if (!(delta_z >= delta_x)) delta_z = delta_x;
        }
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(g_FtObservedAbsoluteData_0058C8A8,0));
        if (voice != 0) FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(voice,12) = (long)(delta_z * 35000.0);
    } else {
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(g_FtObservedAbsoluteData_0058C8A8,0));
        if (voice != 0) FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(voice,12) = 0;
        /* Both independent handle lookups are present in the original. */
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(g_FtObservedAbsoluteData_0058C8A8,0));
        if (voice != 0) FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(voice,12) = 0;
    }
}

/* ghost car playback */


/* Shade each polygon field of one wheel mesh. The destination offset is
 * measured in longs; the historical wheel shade stride is 2080 bytes. */
static __inline void FtShadeGhostWheelMesh(FtAddress32 *slot, long shade, long word_offset)
{
    long shade_offset;
    FtGhostMeshHeader *mesh;

    mesh = (FtGhostMeshHeader *)*slot;
    shade_offset = 0;
    while (shade_offset < mesh->polygon_count * 5) {
        ((long *)FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_SHADE)[
            mesh->vertex_count * 3 +
            shade_offset + word_offset] = shade;
        shade_offset += 5;
    }
}

/* Origine : 0x00445A60 UpdateGhostCarObjects. */
/* Apply a captured ghost frame to body and four wheel spatial objects.
 * Parameters: none. Returns: nothing.
 * Preserve transformed values across calls and reload the shared object base
 * before each store. Mesh count/base loads remain inside the shade loops. */
void ft_sim_update_ghost_car_objects(void)
{
    FtAnimatedObjectTransform *objects;
    FtGhostCarFrame *frame;
    double position_x;
    double position_y;
    double position_z;
    double angle_x;
    double angle_y;
    double angle_z;
    long body_shade;
    FtGhostMeshHeader *body_mesh;
    long wheel_shade;
    long shade_offset;
    long wheel_index;
    long simulation_threshold;
    double pulse;
    double angle_conversion;
    long position_x_integer;
    long position_y_integer;
    long position_z_integer;
    long angle_x_integer;
    long angle_y_integer;
    long angle_z_integer;

    simulation_threshold = FT_GHOST_CAR_PLAYBACK_SIMULATION_THRESHOLD_REACHED;
    if (simulation_threshold == 1) {
        return;
    }

    frame = &FT_GHOST_CAR_PLAYBACK_GHOST_FRAMES[FT_GHOST_CAR_PLAYBACK_GHOST_FRAME_CURSOR];
    position_x = (double)((long)frame->position_x + FT_GHOST_CAR_PLAYBACK_GHOST_POSITION_BIAS);
    position_y = (double)frame->position_y;
    position_z = (double)((long)frame->position_z + FT_GHOST_CAR_PLAYBACK_GHOST_POSITION_BIAS);
    angle_x = (double)frame->angle_x * 0.0009765625;
    angle_z = (double)frame->angle_z * 0.0009765625;
    angle_y = (double)frame->angle_y * 0.0009765625;

    pulse = FT_GHOST_CAR_PLAYBACK_GHOST_TIME * 0.3333333333333333;
    pulse = sin(pulse);
    pulse = pulse * 3.0;
    body_shade = (long)pulse + FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_BASE;
    /* The body mesh header (vertex and polygon counts) precedes its shade
     * fields; both counts are read again after each store into the mesh. */
    body_mesh = (FtGhostMeshHeader *)&FT_GHOST_CAR_PLAYBACK_BODY_VERTEX_COUNT;
    shade_offset = 0;
    while (shade_offset < body_mesh->polygon_count * FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_FIELD_STRIDE) {
        ((long *)FT_GHOST_CAR_PLAYBACK_GHOST_BODY_SHADE)[body_mesh->vertex_count * 3 + shade_offset] = body_shade;
        shade_offset += FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_FIELD_STRIDE;
    }

    pulse = FT_GHOST_CAR_PLAYBACK_GHOST_TIME + 9.0;
    pulse = pulse * 0.3333333333333333;
    pulse = sin(pulse);
    pulse = pulse * 3.0;
    wheel_shade = (long)pulse + FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_BASE;
    /* Index the mesh table directly: MSVC strength-reduces it into the
     * original table cursor (EDX) beside the shade offset (EDI). */
    wheel_index = 0;
    do {
        FtShadeGhostWheelMesh(&FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_MESH_TABLE[FT_GHOST_CAR_PLAYBACK_PLAYBACK_CAR_INDEX * 4 + wheel_index], wheel_shade, wheel_index * 520);
        ++wheel_index;
    } while (wheel_index < FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_COUNT);

    position_x_integer = (long)position_x;
    FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[0].position_x = position_x_integer;
    position_y_integer = (long)position_y;
    FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[0].position_y = position_y_integer;
    position_z_integer = (long)position_z;
    FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[0].position_z = position_z_integer;
    angle_conversion = angle_x * 57.295779513082195;
    angle_conversion = angle_conversion * 10.0;
    angle_x_integer = (long)angle_conversion;
    FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[0].angle_x = angle_x_integer;
    angle_conversion = angle_y * 57.295779513082195;
    angle_conversion = angle_conversion * 10.0;
    angle_y_integer = (long)angle_conversion;
    FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[0].angle_y = angle_y_integer;
    angle_conversion = angle_z * 57.295779513082195;
    angle_conversion = angle_conversion * 10.0;
    angle_z_integer = (long)angle_conversion;
    FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[0].angle_z = angle_z_integer;

    objects = FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS;
    if (objects->movement_mode == 0) {
        ft_scene_insert_world_spatial_object(objects);
    } else {
        objects = FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS;
        if (ft_scene_move_world_object(objects) != 0) {
            ft_diag_debug_log(FT_GHOST_CAR_PLAYBACK_GHOST_BODY_ERROR);
        }
    }

    /* Copy captured converted values, rather than body fields after calls. */
    wheel_index = 1;
    do {
        FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[wheel_index].position_x = position_x_integer;
        FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[wheel_index].position_y = position_y_integer;
        FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[wheel_index].position_z = position_z_integer;
        FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[wheel_index].angle_x = angle_x_integer;
        FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[wheel_index].angle_y = angle_y_integer;
        FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[wheel_index].angle_z = angle_z_integer;
        objects = &FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS[wheel_index];
        if (objects->movement_mode == 0) {
            ft_scene_insert_world_spatial_object(objects);
        } else if (ft_scene_move_world_object(objects) != 0) {
            ft_diag_debug_log(FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_ERROR);
        }
        ++wheel_index;
    } while (wheel_index < FT_GHOST_CAR_PLAYBACK_GHOST_OBJECT_COUNT);
}

/* ft_sim_spawn_weather_dynamic_objects (0x00432F20). Original file: pool
 * 0x0047A338-0x0047A37F; ft_sim_process_active_car_effect_set1 repeats 1 (0x0047A360
 * here, 0x0047A398 there).
 */
#include "simulation/spawn_weather_dynamic_objects.h"

/* spawn weather dynamic objects */
/* Origine : 0x00432F20 SpawnWeatherDynamicObjects. */
/* Emit weather particles at the last eligible saved contact of the active car.
 * Parameters: none. Returns: nothing. */
void ft_sim_spawn_weather_dynamic_objects(void)
{
    /* This declaration order preserves both the x87 products and the
     * EDI count / EBP fixed-X allocation under MSVC 4.2. */
    double world_z;
    FtWeatherCarState432F20 *car;
    double world_x;
    double heading_cos;
    double shifted_x;
    int selected_slot;
    long emit_count;
    long command_z;
    double heading_sin;
    double velocity_x;
    int command_x;
    double velocity_z;
    double random_z;
    double random_x;
    world_x = 0.0;
    world_z = 0.0;
    car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
    if (car->surface_code[0] == 90 || car->surface_code[1] == 90 ||
        car->surface_code[2] == 90 || car->surface_code[3] == 90) {
        if (car->speed_118 > 100.0 && car->field_270 == 0) {
            car->weather_counter = 6;
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->saved_surface_code[0] = car->surface_code[0];
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->saved_surface_code[1] = car->surface_code[1];
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->saved_surface_code[2] = car->surface_code[2];
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->saved_surface_code[3] = car->surface_code[3];
        }
    }
    car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
    if (car->weather_counter > 0) {
        selected_slot = (long)(ft_math_draw_random_unit() * 20.0);
        car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
        if (car->saved_surface_code[0] == 90) {
            heading_cos = cos(car->heading);
            shifted_x = (double)selected_slot + car->contact_x[0];
            heading_sin = sin(car->heading);
            world_x = heading_cos * shifted_x - heading_sin * car->contact_z[0] + car->x;
            world_z = heading_sin * shifted_x + heading_cos * car->contact_z[0] + car->z;
        }
        if (car->saved_surface_code[1] == 90) {
            /* Direct intrinsics in slots 1/3 preserve the original shared
             * products and x87 copies; explicit trig captures remove them. */
            shifted_x = (double)selected_slot + car->contact_x[1];
            world_x = cos(car->heading) * shifted_x - sin(car->heading) * car->contact_z[1] + car->x;
            world_z = sin(car->heading) * shifted_x + cos(car->heading) * car->contact_z[1] + car->z;
        }
        if (car->saved_surface_code[2] == 90) {
            heading_cos = cos(car->heading);
            shifted_x = car->contact_x[2] - (double)selected_slot;
            heading_sin = sin(car->heading);
            world_x = heading_cos * shifted_x - heading_sin * car->contact_z[2] + car->x;
            world_z = heading_sin * shifted_x + heading_cos * car->contact_z[2] + car->z;
        }
        if (car->saved_surface_code[3] == 90) {
            shifted_x = car->contact_x[3] - (double)selected_slot;
            world_x = cos(car->heading) * shifted_x - sin(car->heading) * car->contact_z[3] + car->x;
            world_z = sin(car->heading) * shifted_x + cos(car->heading) * car->contact_z[3] + car->z;
        }
        /* Select the count directly so MSVC keeps CMP/ADC before the guard. */
        emit_count = ((long *)(uintptr_t)g_race_participant_base)
            [g_app_active_race_participant_index * 19 + 1] == 0 ? 2 : 1;
        if (emit_count > 0) {
            command_x = (long)(world_x * 1024.0);
            command_z = (long)(world_z * 1024.0);
            do {
                /* These random locals reuse the dead coordinate slots in the 16-byte frame. */
                random_x = ft_math_draw_random_unit() * 2.0 - 1.0;
                random_z = ft_math_draw_random_unit() * 2.0 - 1.0;
                car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
                velocity_x = cos(car->heading) * car->speed_118 * 0.1 + random_x;
                velocity_z = sin(car->heading) * car->speed_118 * 0.1 + random_z;
                g_FtDynamicEffectCommand[0] = 2;
                g_FtDynamicEffectCommand[1] = command_x;
                g_FtDynamicEffectCommand[2] = (long)(car->y * 1024.0);
                g_FtDynamicEffectCommand[3] = command_z;
                g_FtDynamicEffectCommand[4] = (long)(velocity_x * 1024.0);
                g_FtDynamicEffectCommand[5] = 1228;
                g_FtDynamicEffectCommand[6] = (long)(velocity_z * 1024.0);
                g_FtDynamicEffectCommand[7] = 993;
                g_FtDynamicEffectCommand[8] = -153;
                g_FtDynamicEffectCommand[9] = (long)((ft_math_draw_random_unit() * (-5.0) + 15.0) * 1024.0);
                g_FtDynamicEffectCommand[10] = -614;
                g_FtDynamicEffectCommand[11] = 1;
                g_FtDynamicEffectCommand[12] = 0;
                g_FtDynamicEffectCommand[13] = 15;
                ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
                emit_count--;
            } while (emit_count != 0);
        }
    }
    /* Fixed X is finished. Reuse its x86 address-sized slot for the fresh
     * counter address: this keeps the original LEA of the field itself. */
    command_x = (long)&FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR->weather_counter;
    if (*(long *)command_x > 0) {
        --*(long *)command_x;
    }
}

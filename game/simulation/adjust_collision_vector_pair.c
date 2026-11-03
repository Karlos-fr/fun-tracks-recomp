/**
 * @file adjust_collision_vector_pair.c
 * @brief Rebond d'une vitesse sur une normale de choc (0x0042A8D0).
 *
 * Fichier d'origine : réserve 0x00479F28 (0,0), troisième copie de 0,0 après celles de
 * ft_sim_update_collision_object et ft_sim_update_world_object_sound_voices : une copie par fichier.
 */
#include "game/simulation/adjust_collision_vector_pair.h"
#include "platform/ft_math.h"

/* Origine : 0x0042A8D0 AdjustCollisionVectorPair. */
/* Tourne la vitesse dans le repère de la normale, renverse sa première composante si elle n'est
 * pas positive, puis la ramène. La normale ne change pas (vector_pair : normale puis vitesse,
 * deux triplets de doubles). */
/**
 * @brief Fait rebondir une vitesse sur une normale : la vitesse est tournée dans le repère de la normale,
 *        sa première composante renversée si elle n'est pas positive, puis ramenée
 *        (voir dynamic_world_simulation.h).
 */
void ft_sim_adjust_collision_vector_pair(void *vector_pair)
{
    double rotated_x;
    double x;
    double y;
    double z;
    double yaw;
    double cosine;
    double sine;
    double pitch;
    double first_x;
    double first_z;
    double inverse_cosine;
    double inverse_sine;
    FtCollisionVectorPair *pair;
    double inverse_x;
    double rotated_y;
    double inverse_y;

    pair = (FtCollisionVectorPair *)vector_pair;
    x = pair->velocity.x;
    y = pair->velocity.y;
    z = pair->velocity.z;
    yaw = ft_atan2(pair->normal.z, pair->normal.x);
    cosine = ft_cos(-yaw);
    sine = ft_sin(-yaw);
    pitch = ft_atan2(pair->normal.y,
                  pair->normal.x * cosine - pair->normal.z * sine);
    first_x = x * cosine - z * sine;
    first_z = z * cosine + x * sine;
    cosine = ft_cos(-pitch);
    sine = ft_sin(-pitch);
    rotated_x = first_x * cosine - y * sine;
    rotated_y = y * cosine + first_x * sine;

    /* An unordered component skips reflection. */
    if (0.0 >= rotated_x) {
        rotated_x = -rotated_x;
        cosine = ft_cos(pitch);
        sine = ft_sin(pitch);
        inverse_x = rotated_x * cosine - rotated_y * sine;
        inverse_y = rotated_y * cosine + rotated_x * sine;
        inverse_cosine = ft_cos(yaw);
        inverse_sine = ft_sin(yaw);
        rotated_x = inverse_x * inverse_cosine - first_z * inverse_sine;
        first_z = first_z * inverse_cosine + inverse_x * inverse_sine;

        ((FtCollisionVectorPair *)vector_pair)->velocity.x = rotated_x;
        ((FtCollisionVectorPair *)vector_pair)->velocity.y = inverse_y;
        pair->velocity.z = first_z;
    }
}

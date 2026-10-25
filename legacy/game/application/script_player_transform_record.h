/**
 * @file script_player_transform_record.h
 * @brief Contacts entre voitures et avec le bord de piste : vue de l'enregistrement de mouvement.
 *
 * Les quatre routines de 0x0040EB60-0x0040F8A0 (nommées « script player » par le decomp, à tort)
 * détectent le contact entre les contours plans de deux voitures, ou d'une voiture et des
 * segments du bord de piste, puis appliquent une impulsion de choc. Elles lisent et écrivent
 * l'enregistrement de mouvement de 464 octets de chaque voiture (g_car_motion_base).
 */
#ifndef FUNTRACKS_SCRIPT_PLAYER_TRANSFORM_RECORD_H
#define FUNTRACKS_SCRIPT_PLAYER_TRANSFORM_RECORD_H
#include "base_types.h"
#include "reconstruction/global_data_links.h"
#include "simulation/car_planar_geometry.h"
#include <math.h>

#pragma pack(push, 4)
/**
 * Enregistrement de mouvement d'une voiture vu par les contacts (464 octets ; mêmes positions
 * que FtCarPlanarTransformPartial de la simulation). Les zones non nommées servent ailleurs.
 */
typedef struct FtCarContactBody {
    double mass;                          /**< Masse : partage de l'impulsion ; +0x000. */
    double inertia;                       /**< Inertie en rotation (diviseur) ; +0x008. */
    double elasticity;                    /**< Élasticité du choc (× 0,3 contre le bord) ; +0x010. */
    uint8_t motion_state_before_heading[0x28 - 0x18];
    double heading;                       /**< Cap (radians) ; +0x028. */
    double angular_velocity;              /**< Vitesse de rotation ; +0x030. */
    uint8_t motion_state_before_position[0x68 - 0x38];
    double position_x;                    /**< Position dans le plan ; +0x068. */
    double position_z;                    /**< +0x070. */
    double velocity_x;                    /**< Vitesse dans le plan ; +0x078. */
    double velocity_z;                    /**< +0x080. */
    uint8_t motion_state_before_radius[0x130 - 0x88];
    double contact_radius;                /**< Rayon du disque de test rapide ; +0x130. */
    FtPlanarPoint world_outline[4];       /**< Contour, contre les autres voitures ; +0x138. */
    FtPlanarPoint scaled_outline[4];      /**< Contour réduit, contre le bord de piste ; +0x178. */
    double contact_impulse;               /**< Intensité du dernier choc (bruit, étincelles) ; +0x1B8. */
    double contact_x;                     /**< Point de contact moyen du dernier choc ; +0x1C0. */
    double contact_z;                     /**< +0x1C8. */
} FtCarContactBody;
#pragma pack(pop)

typedef char FtCarContactBody_size_must_be_464[(sizeof(FtCarContactBody) == 0x1D0) ? 1 : -1];

/** Un segment du bord de piste près d'une voiture (quatre doubles, échelle 1/0,04596). */
typedef struct FtCarBarrierSegment {
    double start_x;
    double start_z;
    double end_x;
    double end_z;
} FtCarBarrierSegment;

/** Arêtes des contours : paires d'indices de points, quatre pour chaque contour. */
#define FT_CAR_OUTLINE_EDGES ((const long *)g_app_car_outline_edges)
#endif

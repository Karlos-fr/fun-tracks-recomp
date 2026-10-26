/**
 * @file car_track_debug.h
 * @brief Affichage de mise au point de la voiture sur la piste.
 */
#ifndef FUNTRACKS_CAR_TRACK_DEBUG_H
#define FUNTRACKS_CAR_TRACK_DEBUG_H
#include "game/base_types.h"
#include "game/world/world.h"
#include "game/io/le_reader.h"
/* Après les types partagés : les en-têtes suivants les emploient (inclusions croisées). */
#include "game/simulation/update_active_car_simulation.h"
#include "render/software/lft_font.h"
#include "game/data/global_data_links.h"
#include "game/simulation/car.h"
#include "game/world/track_geometry_loading.h"
/** Tailles des enregistrements lus par la conduite des adversaires. */
enum FtSimTrackInteractionStrides {
    FT_TRACK_INTERACTION_CAR_STRIDE = (int32_t)sizeof(FtSimCar),
    FT_TRACK_INTERACTION_WORK_STRIDE = 0x7C,
    FT_TRACK_INTERACTION_PARTICIPANT_STRIDE = 0x4C,
    FT_TRACK_DIRECTION_STRIDE = 24
};


/** Limite de vitesse d'un adversaire sur un segment de piste (update_car_track_interaction.c). */
typedef struct FtSimOpponentSpeedLimit {
    short segment_index;   /**< Segment de piste pair ; -999 : inutilisé. */
    short speed_limit_kmh; /**< Vitesse visée ; 500 : pleine accélération. */
} FtSimOpponentSpeedLimit;
enum FtSimOpponentSpeedLimitLayout {
    FT_SIM_SPEED_LIMIT_TRACK_COUNT = 7,
    FT_SIM_SPEED_LIMITS_PER_TRACK = 8
};



#endif /* FUNTRACKS_CAR_TRACK_DEBUG_H */

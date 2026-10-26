/**
 * @file race_participant.h
 * @brief Enregistrement d'un participant de la course (76 octets, table g_race_participant_base).
 *
 * Rempli au départ de la course depuis g_settings_race (0x00418C70) : voiture, mode de pilotage,
 * boîte, touches et nom ; la configuration des vues y écrit la fenêtre de rendu du participant.
 * Les vues partielles du decomp (FtRaceParticipantRecord, FtRaceParticipant40960...) sont
 * remplacées par ce type dans application/.
 *
 * Origine : FUN_WIN.EXE, table allouée à la préparation de la course ; disposition établie
 * d'après 0x00418C70, la boucle de course (0x00421BC0), les vues (0x00440960) et la simulation.
 */
#ifndef FT_RACE_PARTICIPANT_H
#define FT_RACE_PARTICIPANT_H

#include "game/base_types.h"

/** Taille d'un enregistrement de participant. */
#define FT_RACE_PARTICIPANT_SIZE 0x4C

/** Indices des touches d'un participant (même ordre que FtSettings.key_bindings). */
typedef enum FtRaceKey {
    FT_RACE_KEY_LEFT = 0,
    FT_RACE_KEY_RIGHT = 1,
    FT_RACE_KEY_ACCELERATE = 2,
    FT_RACE_KEY_BRAKE = 3,
    FT_RACE_KEY_GEAR_UP = 4,
    FT_RACE_KEY_GEAR_DOWN = 5,
    FT_RACE_KEY_TURBO = 6,
    FT_RACE_KEY_REAR_VIEW = 7,
    FT_RACE_KEY_COUNT = 8
} FtRaceKey;

#pragma pack(push, 4)
/** Un participant de la course. */
typedef struct FtRaceParticipant {
    int32_t vehicle_id;                 /**< Modèle de voiture ; +0x00. */
    int32_t control_type;               /**< 1 : ordinateur, sinon joueur ou réseau ; +0x04. */
    int32_t input_device;               /**< Commandes du joueur (0 : clavier) ; +0x08. */
    int32_t gearbox;                    /**< Boîte (0 : manuelle, touches de rapport actives) ; +0x0C. */
    int32_t direction_change_counter;   /**< Compteur de changements de direction ; +0x10. */
    int32_t direction_change_threshold; /**< Seuil de ce compteur (30 au départ) ; +0x14. */
    int32_t auto_accelerate;            /**< Accélération automatique du joueur ; +0x18. */
    uint8_t key_bindings[FT_RACE_KEY_COUNT]; /**< Codes DirectInput (FT_RACE_KEY_*) ; +0x1C. */
    int32_t last_steering_key;          /**< Dernière touche de direction prise en compte ; +0x24. */
    int32_t last_gear_key;              /**< Dernière touche de rapport prise en compte ; +0x28. */
    int32_t view_left;                  /**< Fenêtre de rendu du participant (pixels) ; +0x2C. */
    int32_t view_top;                   /**< +0x30. */
    int32_t view_right;                 /**< +0x34. */
    int32_t view_bottom;                /**< +0x38. */
    char name[16];                      /**< Nom affiché ; +0x3C. */
} FtRaceParticipant;
#pragma pack(pop)

typedef char FtRaceParticipant_size_must_be_76[(sizeof(FtRaceParticipant) == FT_RACE_PARTICIPANT_SIZE) ? 1 : -1];

#endif /* FT_RACE_PARTICIPANT_H */

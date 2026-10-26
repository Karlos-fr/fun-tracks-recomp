/**
 * @file car.h
 * @brief État d'une voiture de la course (FtSimCar) et triangle de piste sous une sonde.
 *
 * Origine : enregistrements alloués par ft_sim_initialize_race_cars_and_wheels (0x0041D180), un
 * par voiture active, pointés par g_car_state_base (0x00563DC0) avec un pas de 0x484C octets
 * (vérifié par ft_app_update_race_cars, 0x00422680). Champs établis d'après tous les lecteurs et
 * écrivains connus (simulation, tableau de bord, réseau) ; leurs décalages d'origine sont notés.
 * Les doubles à des adresses multiples de 4 (+0x2FC, +0x5CC...) imposent un alignement sur 4.
 */
#ifndef FUNTRACKS_CAR_H
#define FUNTRACKS_CAR_H

#include <stddef.h>
#include "base_types.h"

/** Nombre de sondes de sol autour d'une voiture (une par coin de la caisse). */
#define FT_SIM_CAR_PROBE_COUNT 4

#pragma pack(push, 4)

/**
 * Triangle de piste trouvé sous un point : résultat commun des recherches de sol (16 mots).
 *
 * Bizarrerie d'origine : pour un objet spécial (genre 300 à 349), les recherches mettent dans
 * normal[] la position de l'objet, que les lecteurs utilisent pourtant comme une normale.
 */
typedef struct FtSimTrackContact {
    int32_t surface_code;   /**< Code de surface du triangle (mot haut de sa face) ; -1 : aucun. */
    int32_t normal[3];      /**< Normale (x, y, z) non normée ; normal[1] sert de diviseur. */
    int32_t vertices[3][3]; /**< Les trois sommets (x, y, z) dans le monde. */
    int32_t object_id;      /**< Premier mot de l'objet de piste. */
    int32_t track_segment;  /**< Segment de piste de l'objet ; 10000 : aucun. */
    int32_t object_kind;    /**< Genre de l'objet : moins de 100 piste, 300 à 349 objet spécial. */
} FtSimTrackContact;

/** Un objet placé sur le circuit (fichier de placement du niveau ou des voitures), 20 octets. */
typedef struct FtSimPlacement {
    int32_t mesh_index;   /**< +0x00, Index du maillage dans les données de maillage chargées. */
    int32_t kind;         /**< +0x04, Genre de l'objet (piste, objet animé 150 à 199, son 400 à 499...). */
    int32_t x;            /**< +0x08, Position, à décaler de 25600 pour le monde. */
    int32_t y;            /**< +0x0C, Hauteur, mesurée vers le bas. */
    int32_t z;            /**< +0x10, Position, à décaler de 25600 pour le monde. */
} FtSimPlacement;

/** Table de placement : nombre d'objets puis les objets. */
typedef struct FtSimPlacementTable {
    int32_t count;
    FtSimPlacement records[1]; /**< count enregistrements en réalité. */
} FtSimPlacementTable;

/**
 * Segment de la piste : les deux sens de parcours, chacun avec son objet de piste et sa
 * direction (24 octets). Un segment négatif dans FtSimCar désigne le sens inverse.
 *
 * Origine : tableau pointé par le mot +0x20 du bloc g_track_region_name, rempli au chargement
 * du circuit ; un par segment (g_sim_track_segment_count segments).
 */
typedef struct FtSimTrackSegment {
    int32_t forward_placement;      /**< +0x00, Objet de piste du sens normal (index de placement). */
    double forward_heading_rad;  /**< +0x04, Direction de la route dans le sens normal (+ pi/2). */
    int32_t reverse_placement;      /**< +0x0C, Objet de piste du sens inverse ; égal au précédent sur une route sans voies séparées. */
    double reverse_heading_rad;  /**< +0x10, Direction de la route dans le sens inverse (+ pi/2). */
} FtSimTrackSegment;

/**
 * Caméra fixe au bord de la piste, utilisée après l'arrivée (trois par circuit) ; l'auditeur des
 * sons la suit. 20 octets.
 *
 * Origine : table g_car_sound_track_references (game_lifecycle_graphics.c, 0x00498518),
 * indexée par circuit x 3 + g_sim_trackside_camera_index (3 : caméra de la voiture).
 */
typedef struct FtSimTrackCamera {
    float x;         /**< Position dans le monde. */
    float y;         /**< Hauteur. */
    float z;         /**< Position dans le monde. */
    float pitch_rad; /**< Inclinaison. */
    float yaw_rad;   /**< Cap. */
} FtSimTrackCamera;

#pragma pack(push, 2)
/** Image enregistrée du fantôme (14 octets). */
typedef struct FtGhostCarFrame {
    int16_t position_x; /**< Position - 25600. */
    int16_t position_y; /**< Hauteur, + 5000 pendant une remise en piste après une sortie. */
    int16_t position_z; /**< Position - 25600. */
    int16_t angle_x;    /**< Roulis en radians x 1024. */
    int16_t angle_y;    /**< Cap en radians x 1024. */
    int16_t angle_z;    /**< Tangage en radians x 1024. */
    int16_t state;      /**< Progression : tours x (segments + 10) + segment. */
} FtGhostCarFrame;
#pragma pack(pop)

/** Taille d'un enregistrement de voiture (FtSimCar) dans l'original. */
enum { FT_CAR_STATE_STRIDE = 0x484C };

/** Une voiture de la course : enregistrement d'origine de 0x484C octets. */
typedef struct FtSimCar {
    double position_x;                               /**< +0x0000, Position dans le monde (unités du monde, +25600 au centre de la carte). */
    double position_y;                               /**< +0x0008, Hauteur de la caisse. */
    double position_z;                               /**< +0x0010, Position dans le monde. */
    double velocity_x;                               /**< +0x0018, Vitesse (unités du monde par pas). */
    double velocity_y;                               /**< +0x0020, Vitesse verticale ; un saut la rend négative (borne -10). */
    double velocity_z;                               /**< +0x0028, Vitesse. */
    double previous_velocity_x;                      /**< +0x0030, Vitesse du pas précédent : la différence balance la caisse. */
    double previous_velocity_y;                      /**< +0x0038, Remise à zéro au redémarrage, jamais lue. */
    double previous_velocity_z;                      /**< +0x0040, Vitesse du pas précédent. */
    double rear_axle_x;                              /**< +0x0048, Point de l'essieu arrière (sons, fumées, traces). */
    double rear_axle_z;                              /**< +0x0050, Point de l'essieu arrière. */
    double rear_axle_velocity_x;                     /**< +0x0058, Vitesse du point arrière. */
    double rear_axle_velocity_z;                     /**< +0x0060, Vitesse du point arrière. */
    double front_axle_x;                             /**< +0x0068, Point de l'essieu avant. */
    double front_axle_z;                             /**< +0x0070, Point de l'essieu avant. */
    double front_axle_velocity_x;                    /**< +0x0078, Vitesse du point avant. */
    double front_axle_velocity_z;                    /**< +0x0080, Vitesse du point avant. */
    double rear_motion_heading_rad;                  /**< +0x0088, Direction de la vitesse du point arrière (atan2). */
    double rear_slip_angle_rad;                      /**< +0x0090, Écart entre la direction du point arrière et le cap, ramené dans [0, 2 pi). */
    double front_motion_heading_rad;                 /**< +0x0098, Direction de la vitesse du point avant. */
    double front_slip_angle_rad;                     /**< +0x00A0, Écart entre la direction du point avant et cap + braquage. */
    double steering_rate_deg;                        /**< +0x00A8, Pas de braquage des roues avant (10 au départ). */
    double steering_angle_deg;                       /**< +0x00B0, Braquage des roues avant, en degrés. */
    double body_roll_tilt_deg;                       /**< +0x00B8, Inclinaison latérale de la caisse due aux accélérations latérales. */
    double body_pitch_tilt_deg;                      /**< +0x00C0, Inclinaison avant-arrière de la caisse due aux accélérations. */
    double body_roll_damping;                        /**< +0x00C8, Amortissement de l'inclinaison latérale (0,97). */
    double body_pitch_damping;                       /**< +0x00D0, Amortissement de l'inclinaison avant-arrière (0,97). */
    double body_roll_limit_deg;                      /**< +0x00D8, Borne de l'inclinaison latérale (35). */
    double body_pitch_limit_deg;                     /**< +0x00E0, Borne de l'inclinaison avant-arrière (20). */
    double unused_set_to_50;                         /**< +0x00E8, 50 au départ, jamais lu par le code connu. */
    double unused_set_to_80;                         /**< +0x00F0, 80 au départ, jamais lu par le code connu. */
    double heading_rad;                              /**< +0x00F8, Cap de la voiture. */
    double motion_heading_rad;                       /**< +0x0100, Direction de la vitesse (atan2), 0 à l'arrêt. */
    double roll_rad;                                 /**< +0x0108, Roulis, déduit de la pente latérale sous les quatre coins. */
    double pitch_rad;                                /**< +0x0110, Tangage, déduit de la pente avant-arrière ; tourne en continu pendant un saut périlleux. */
    double speed_kmh;                                /**< +0x0118, Vitesse en km/h (valeur absolue de la vitesse du corps physique x 3,6). */
    double ground_height;                            /**< +0x0120, Hauteur du sol sous la voiture, moyenne des quatre coins, signe opposé à position_y. */
    double previous_ground_height;                   /**< +0x0128, ground_height du pas précédent. */
    double airborne_pitch_rate_rad;                  /**< +0x0130, En l'air, pas de tangage ajouté tant qu'il reste sous pi/4 (0,01). */
    uint8_t unidentified_after_airborne_pitch_rate_rad[16]; /**< +0x0138, Jamais lu ni écrit par le code connu. */
    double grip;                                     /**< +0x0148, Adhérence : moyenne des poids des quatre surfaces sous les coins (0,4 au départ). */
    int32_t wheel_surface_codes[4];                     /**< +0x0150, Code de surface sous chaque coin (-1 : rien ; <30 : sol roulable). */
    int32_t previous_wheel_surface_codes[4];            /**< +0x0160, wheel_surface_codes du pas précédent. */
    FtSimTrackContact wheel_contacts[4];             /**< +0x0170, Dernier triangle de piste trouvé sous chaque coin. */
    int32_t is_airborne;                                /**< +0x0270, 1 en l'air (saut, chute), 0 au sol. */
    int32_t is_on_upper_level;                          /**< +0x0274, 1 sur une surface de code 10 à 19 (niveau supérieur, pont) ; élargit la recherche du sol. */
    int32_t landing_frames;                             /**< +0x0278, Pas depuis l'atterrissage (1 à 4, son au premier), 0 sinon. */
    int32_t gear;                                       /**< +0x027C, Rapport engagé : 0 marche arrière, 1 et 2 marche avant. */
    double gear_display;                             /**< +0x0280, Position de l'aiguille du rapport au tableau de bord (5 x rapport - 5, lissée). */
    double engine_rpm_percent;                       /**< +0x0288, Régime moteur affiché et entendu, 0 à 100. */
    double unused_cleared_at_start_a;                /**< +0x0290, 0 au départ, jamais lu par le code connu. */
    int32_t is_rear_skidding;                           /**< +0x0298, 1 tant que l'arrière dérape (trace et son de dérapage). */
    int32_t is_front_skidding;                          /**< +0x029C, 1 tant que l'avant dérape. */
    int32_t rear_skid_end_x[4];                         /**< +0x02A0, Bord de la dernière trace arrière : X des quatre coins. */
    int32_t rear_skid_end_y;                            /**< +0x02B0, Hauteur de la dernière trace arrière. */
    int32_t rear_skid_end_z[4];                         /**< +0x02B4, Bord de la dernière trace arrière : Z des quatre coins. */
    int32_t rear_skid_last_x;                           /**< +0x02C4, Point arrière à la dernière trace posée. */
    int32_t rear_skid_last_z;                           /**< +0x02C8, Point arrière à la dernière trace posée. */
    int32_t front_skid_end_x[4];                        /**< +0x02CC, Bord de la dernière trace avant : X des quatre coins. */
    int32_t front_skid_end_y;                           /**< +0x02DC, Hauteur de la dernière trace avant. */
    int32_t front_skid_end_z[4];                        /**< +0x02E0, Bord de la dernière trace avant : Z des quatre coins. */
    int32_t front_skid_last_x;                          /**< +0x02F0, Point avant à la dernière trace posée. */
    int32_t front_skid_last_z;                          /**< +0x02F4, Point avant à la dernière trace posée. */
    int32_t forced_skid_frames;                         /**< +0x02F8, Pas de dérapage forcé restants (patinage, choc), décompté à chaque pas. */
    double body_corner_x[4];                         /**< +0x02FC, Coins de la caisse dans le repère de la voiture (boîte du maillage x 1,1). */
    double body_corner_z[4];                         /**< +0x031C, Coins de la caisse dans le repère de la voiture. */
    int32_t weather_effect_frames;                      /**< +0x033C, Pas restants de l'effet météo sur la voiture (6 à l'entrée). */
    int32_t unused_cleared_at_start_b;                  /**< +0x0340, 0 au départ, jamais lu par le code connu. */
    int32_t keyboard_steering;                          /**< +0x0344, Braquage demandé au clavier : -100, 0 ou 100. */
    int32_t unused_cleared_at_restart_a;                /**< +0x0348, Remis à 0 au départ et au redémarrage, jamais lu par le code connu. */
    int32_t unused_cleared_at_restart_b;                /**< +0x034C, Remis à 0 au départ et au redémarrage, jamais lu par le code connu. */
    int32_t is_just_recovered;                          /**< +0x0350, 1 juste après une remise en piste : le segment courant est gardé. */
    int32_t is_recovering_fall;                         /**< +0x0354, Remise en piste après une sortie (objet dynamique de type 3). */
    int32_t is_recovering_crash;                        /**< +0x0358, Remise en piste de type 7. */
    int32_t is_recovering_drowned;                      /**< +0x035C, Remise en piste de type 10 (surface de code 304). */
    int32_t is_surface_sound_playing;                   /**< +0x0360, 1 tant que le son de la surface (jeu d'effets 1) joue. */
    int32_t track_segment;                              /**< +0x0364, Segment de piste sous la voiture ; négatif dans l'autre sens de parcours. */
    int32_t previous_track_segment;                     /**< +0x0368, Segment avant le dernier changement. */
    int32_t track_segment_kind;                         /**< +0x036C, Genre du segment (3 : deux directions à moyenner). */
    int32_t sampled_track_segment;                      /**< +0x0370, Segment du dernier coin échantillonné, pour le passage de la ligne. */
    int32_t laps_completed;                             /**< +0x0374, Tours terminés. */
    int32_t lap_quarter;                                /**< +0x0378, Quart de tour atteint (0 à 3) ; 3 autorise le passage de la ligne. */
    double recovery_start_heading_rad;               /**< +0x037C, Cap au début de la remise en piste. */
    double recovery_start_x;                         /**< +0x0384, Position au début de la remise en piste. */
    double recovery_start_y;                         /**< +0x038C, Position au début de la remise en piste. */
    double recovery_start_z;                         /**< +0x0394, Position au début de la remise en piste. */
    int32_t race_position;                              /**< +0x039C, Place courante (1 en tête). */
    int32_t finish_position;                            /**< +0x03A0, Place à l'arrivée, 0 avant. */
    double race_time_s;                              /**< +0x03A4, Temps de course, figé à l'arrivée. */
    double lap_time_s;                               /**< +0x03AC, Temps du tour en cours. */
    double lap_times_s[4];                           /**< +0x03B4, [0] dernier tour, [n] tour n (1 à 3). */
    double lap_start_race_time_s;                    /**< +0x03D4, Temps de course au début du tour en cours. */
    FtAddress32 probe_contact_objects[4][10];        /**< +0x03DC, Par sonde : objets de piste touchés (liste terminée par 0). */
    FtAddress32 probe_contact_faces[4][10];          /**< +0x047C, Par sonde : face touchée de chacun de ces objets. */
    int32_t engine_overrev_bonus;                       /**< +0x051C, Bonus de couple gagné en restant en haut du régime ; divisé par deux sinon. */
    int32_t engine_overrev_frames;                      /**< +0x0520, Pas passés en haut du régime depuis le dernier bonus. */
    int32_t engine_torque_bonus;                        /**< +0x0524, Bonus de couple fixe, ajouté à la courbe. */
    int32_t has_finished;                               /**< +0x0528, 1 après la ligne d'arrivée du dernier tour. */
    int32_t turbo_request;                              /**< +0x052C, Demande de turbo : 1 bouton tenu, 2 départ du turbo. */
    int32_t previous_turbo_request;                     /**< +0x0530, turbo_request du pas précédent. */
    double turbo_charge;                             /**< +0x0534, Réserve de turbo, 0 à 100. */
    int32_t turbo_mode;                                 /**< +0x053C, 0 rien, 1 turbo en cours, 2 turbo forcé. */
    int32_t hud_blink_frame;                            /**< +0x0540, Compteur de clignotement d'un voyant du tableau de bord. */
    int32_t turbo_sound_handle;                         /**< +0x0544, Son du turbo. */
    int32_t turbo_sound_delay;                          /**< +0x0548, Pas avant de rejouer le son du turbo. */
    int32_t turbo_frames;                               /**< +0x054C, Pas depuis le départ du turbo (flammes). */
    int32_t turbo_burst_request;                        /**< +0x0550, 1 : départ de turbo demandé hors commande (réseau). */
    int32_t flip_frames;                                /**< +0x0554, Pas depuis le début d'un saut périlleux sur une surface 301 (fin à 80), 0 sinon. */
    int32_t flattened_frames;                           /**< +0x0558, Pas depuis l'écrasement (maillage aplati), 0 sinon. */
    int32_t is_flattened;                               /**< +0x055C, 1 tant que le maillage aplati est en place. */
    int32_t is_flattening_locked;                       /**< +0x0560, 1 : la voiture reste aplatie tant qu'une autre est dessus. */
    int32_t unused_cleared_at_start_c;                  /**< +0x0564, 0 au départ, jamais lu par le code connu. */
    int32_t start_track_segment;                        /**< +0x0568, Segment de départ (0). */
    uint8_t unidentified_after_start_track_segment[16]; /**< +0x056C, Jamais lu ni écrit par le code connu. */
    int32_t has_wall_contact;                           /**< +0x057C, 1 après un contact avec une surface de mur (codes 80 à 141). */
    int32_t wrong_way_frames;                           /**< +0x0580, Compteur de marche à contresens (borne 120). */
    double body_roll_tenth_deg;                      /**< +0x0584, Roulis affiché de la caisse (roulis + inclinaison), en dixièmes de degré. */
    double body_pitch_tenth_deg;                     /**< +0x058C, Tangage affiché de la caisse (tangage + inclinaison), en dixièmes de degré. */
    double catch_up_bonus;                           /**< +0x0594, Bonus de rattrapage du joueur humain : (place - 1) x 1,5. */
    double catch_up_update_time;                     /**< +0x059C, Temps du fantôme au dernier calcul du bonus de rattrapage. */
    int32_t is_second_button_held;                      /**< +0x05A4, Second bouton d'action tenu. */
    int32_t is_full_throttle;                           /**< +0x05A8, 1 quand l'accélération dépasse 50. */
    int32_t front_axle_distance;                        /**< +0x05AC, Distance du centre à l'essieu avant (roue 0). */
    int32_t rear_axle_distance;                         /**< +0x05B0, Distance du centre à l'essieu arrière (roue 2). */
    int32_t body_max_x;                                 /**< +0x05B4, Boîte du maillage de la caisse. */
    int32_t body_min_x;                                 /**< +0x05B8, Boîte du maillage de la caisse (arrière : sortie des fumées). */
    int32_t body_max_z;                                 /**< +0x05BC, Boîte du maillage de la caisse. */
    int32_t body_min_z;                                 /**< +0x05C0, Boîte du maillage de la caisse. */
    int32_t burst_sound_handle;                         /**< +0x05C4, Son de la gerbe d'étincelles. */
    int32_t stuck_frames;                               /**< +0x05C8, Pas consécutifs avec les quatre coins sur des codes > 40. */
    double probe_spread;                             /**< +0x05CC, Écartement des sondes autour de la voiture : vitesse x 0,0045 + 1. */
    int32_t finish_banner_frames;                       /**< +0x05D4, Pas d'apparition du panneau d'arrivée (borne 25). */
    int32_t probe_surface_codes[4];                     /**< +0x05D8, Code de surface trouvé par chaque sonde. */
    int32_t weather_saved_surface_codes[4];             /**< +0x05E8, Codes de surface mis de côté par la météo. */
    int32_t hud_flash_frames;                           /**< +0x05F8, Compteur de clignotement d'un message du tableau de bord. */
    int32_t uses_close_probes;                          /**< +0x05FC, 1 : les sondes ont été reprises à mi-distance. */
    int32_t previous_uses_close_probes;                 /**< +0x0600, uses_close_probes du pas précédent. */
    int32_t is_qualified;                               /**< +0x0604, 1 : qualifié pour la suite du championnat, la voiture continue de rouler. */
    int32_t frames_on_segment;                          /**< +0x0608, Pas depuis le dernier changement de segment (borne 29). */
    double weather_values[5];                        /**< +0x060C, Valeurs de l'effet météo sur la voiture (0 au départ). */
    float collision_mass;                            /**< +0x0634, Masse dans les chocs avec les objets (10). */
    float collision_inertia;                         /**< +0x0638, Inertie de rotation dans les chocs (4000). */
    float collision_impulse;                         /**< +0x063C, Troisième grandeur du calcul de choc, écrite par lui. */
    double mean_axle_velocity_x;                     /**< +0x0640, Moyenne des vitesses des deux essieux. */
    double mean_axle_velocity_z;                     /**< +0x0648, Moyenne des vitesses des deux essieux. */
    int32_t engine_voice_handles[2];                    /**< +0x0650, Les deux sons de moteur en boucle. */
    signed char engine_pitch_table_a[200];           /**< +0x0658, Hauteur du premier son de moteur par régime (x 2). */
    signed char engine_volume_table_a[200];          /**< +0x0720, Volume du premier son de moteur par régime. */
    signed char engine_pitch_table_b[200];           /**< +0x07E8, Hauteur du second son de moteur par régime. */
    signed char engine_volume_table_b[200];          /**< +0x08B0, Volume du second son de moteur par régime. */
    int32_t response_sound_handles[2];                  /**< +0x0978, Sons de réponse de la voiture (voir update_active_car_sound_response.c). */
    uint8_t unidentified_after_response_sound_handles[28]; /**< +0x0980, Jamais lu ni écrit par le code connu. */
    int32_t rear_skid_sound_handle;                     /**< +0x099C, Son du dérapage arrière. */
    int32_t front_skid_sound_handle;                    /**< +0x09A0, Son du dérapage avant. */
    int32_t keyboard_steering_hold;                     /**< +0x09A4, Maintien du braquage clavier : ±50, ramené vers 0 touche relâchée. */
    double keyboard_steering_target_rad;             /**< +0x09A8, Direction de la piste à l'appui de la touche de braquage. */
    double nearby_border_edges[2000];                /**< +0x09B0, Bords de piste proches : arêtes (x0, z0, x1, z1) non partagées par deux triangles, recueillies quand la voiture s'est éloignée de 150. */
    int32_t nearby_border_edge_count;                   /**< +0x4830, Nombre d'arêtes dans nearby_border_edges. */
    double nearby_border_origin_x;                   /**< +0x4834, Position au dernier recueil des bords proches. */
    double nearby_border_origin_z;                   /**< +0x483C, Position au dernier recueil des bords proches. */
    int32_t network_event;                              /**< +0x4844, Événement à transmettre aux autres joueurs (sortie, choc, surface), 0 après envoi. */
    int32_t is_network_driven;                          /**< +0x4848, Remis à 0 à chaque pas ; non nul, la position n'est pas intégrée. */
} FtSimCar;


#pragma pack(pop)

typedef char FtSimTrackContactSizeCheck[(sizeof(FtSimTrackContact) == 64) ? 1 : -1];
typedef char FtSimPlacementSizeCheck[(sizeof(FtSimPlacement) == 20) ? 1 : -1];
typedef char FtSimTrackSegmentSizeCheck[(sizeof(FtSimTrackSegment) == 24) ? 1 : -1];
typedef char FtSimCarSizeCheck[(sizeof(FtSimCar) == 0x484C) ? 1 : -1];
typedef char FtSimCarTurboCheck[(offsetof(FtSimCar, turbo_charge) == 0x534) ? 1 : -1];
typedef char FtSimCarProbeSpreadCheck[(offsetof(FtSimCar, probe_spread) == 0x5CC) ? 1 : -1];
typedef char FtSimCarNetworkCheck[(offsetof(FtSimCar, is_network_driven) == 0x4848) ? 1 : -1];

#pragma pack(push, 4)

/** Un point du plan (x, z), en mètres dans FtSimCarBody. */
typedef struct FtSimPlanarPoint {
    double x;
    double z;
} FtSimPlanarPoint;

/**
 * Corps physique d'une voiture dans le plan, en mètres (unités du monde x 0,04596) : 0x1D0 octets.
 *
 * Origine : enregistrements pointés par g_car_motion_base (0x00563D54), un par voiture, intégrés
 * par ft_sim_update_car_planar_motion (0x0040E5F0) à 72 pas par seconde.
 */
typedef struct FtSimCarBody {
    double mass_kg;                    /**< +0x000, Masse, selon le modèle de voiture. */
    double yaw_inertia;                /**< +0x008, Diviseur de l'adhérence pour le lacet (8000). */
    double unused_set_to_0_6;          /**< +0x010, 0,6 au départ, jamais lu par le code connu. */
    double front_axle_length_m;        /**< +0x018, Empattement avant (roue 0) x 1,5. */
    double rear_axle_length_m;         /**< +0x020, Empattement arrière (roue 2) x 2. */
    double heading_rad;                /**< +0x028, Cap du corps. */
    double yaw_rate_rad;               /**< +0x030, Vitesse de lacet, en radians par seconde. */
    double start_position_x_m[3];      /**< +0x038, Position de départ recopiée trois fois, jamais relue. */
    double start_position_z_m[3];      /**< +0x050, Position de départ recopiée trois fois, jamais relue. */
    double position_x_m;               /**< +0x068, Position. */
    double position_z_m;               /**< +0x070, Position. */
    double velocity_x_mps;             /**< +0x078, Vitesse. */
    double velocity_z_mps;             /**< +0x080, Vitesse. */
    double unused_cleared_a;           /**< +0x088, Remis à 0 au départ, jamais lu par le code connu. */
    double unused_cleared_b;           /**< +0x090, Remis à 0 au départ, jamais lu par le code connu. */
    double forward_speed_mps;          /**< +0x098, Vitesse dans l'axe du cap (signée). */
    double lateral_speed_mps;          /**< +0x0A0, Vitesse perpendiculaire au cap. */
    int32_t is_drive_limited;             /**< +0x0A8, 1 quand la poussée dépasse l'adhérence (patinage). */
    double steering_rad;               /**< +0x0AC, Braquage des roues avant. */
    double slope_forward_rad;          /**< +0x0B4, Pente dans l'axe de la voiture (tangage du FtSimCar). */
    double slope_side_rad;             /**< +0x0BC, Pente latérale (roulis du FtSimCar). */
    double grip_coefficient;           /**< +0x0C4, Adhérence : adhérence de la voiture x poids du sol. */
    double friction_coefficient;       /**< +0x0CC, Frottement latéral, même calcul. */
    int32_t is_sliding;                   /**< +0x0D4, 1 : la voiture glisse (frein à main, turbo, poussée forte). */
    double drive_force;                /**< +0x0D8, Poussée du moteur (négative pour freiner). */
    double grip_force;                 /**< +0x0E0, Adhérence disponible : coefficient x masse x g x pente. */
    double friction_force;             /**< +0x0E8, Frottement disponible. */
    double corner_local_x_m[4];        /**< +0x0F0, Coins de la caisse dans le repère du corps. */
    double corner_local_z_m[4];        /**< +0x110, Coins de la caisse dans le repère du corps. */
    double unused_set_to_4;            /**< +0x130, 4 au départ, jamais lu par le code connu. */
    FtSimPlanarPoint corners_m[4];     /**< +0x138, Coins de la caisse dans le monde. */
    FtSimPlanarPoint scaled_corners_m[4]; /**< +0x178, Coins écartés de probe_spread, pour les chocs. */
    double impact_speed;               /**< +0x1B8, Vitesse du dernier choc entre voitures (sons, débris). */
    double impact_x_m;                 /**< +0x1C0, Point du dernier choc. */
    double impact_z_m;                 /**< +0x1C8, Point du dernier choc. */
} FtSimCarBody;

/**
 * Caméra qui suit une voiture : 0xC8 octets, un enregistrement par voiture.
 *
 * Origine : enregistrements alloués par ft_sim_initialize_car_cameras (0x0041E730), pointés par
 * g_sim_car_camera_base (0x00563DB8) ; suivis à chaque pas par
 * ft_sim_update_car_camera (0x0043CA20). Les angles en dixièmes de degré suivent la
 * convention du moteur de rendu (3600 pour un tour).
 */
typedef struct FtSimCarCamera {
    double height;                     /**< +0x000, Hauteur de la caméra, au moins 200 au-dessus de la voiture. */
    double yaw_rad;                    /**< +0x008, Cap de la caméra, rapproché du cap de la voiture. */
    uint8_t unidentified_after_yaw_rad[24]; /**< +0x010, Jamais lu ni écrit par le code connu. */
    double rear_yaw_rad;               /**< +0x028, Cap de la vue arrière, rapproché du cap + pi. */
    double recovery_tilt_tenth_deg;    /**< +0x030, Inclinaison ajoutée pendant une remise en piste (vers 150). */
    double extra_height;               /**< +0x038, Ajouté à la hauteur au rendu (0). */
    double base_pitch_tenth_deg;       /**< +0x040, Inclinaison de base (420). */
    double pitch_tenth_deg;            /**< +0x048, Inclinaison suivant la pente et la hauteur (450 au départ). */
    int32_t height_above_car;             /**< +0x050, Hauteur visée au-dessus de la voiture (400). */
    int32_t distance;                     /**< +0x054, Distance derrière la voiture, raccourcie dans les virages. */
    int32_t projection_scale_x;           /**< +0x058, Échelle de projection horizontale du rendu (200). */
    int32_t projection_scale_y;           /**< +0x05C, Échelle de projection verticale du rendu (164). */
    double depth_bias;                 /**< +0x060, Décalage de profondeur du rendu (25). */
    double yaw_tenth_deg;              /**< +0x068, yaw_rad converti pour le rendu. */
    double rear_yaw_tenth_deg;         /**< +0x070, rear_yaw_rad converti pour le rendu. */
    double chase_x;                    /**< +0x078, Position de la vue de poursuite (derrière la voiture). */
    double chase_y;                    /**< +0x080, Hauteur de la voiture, recopiée. */
    double chase_z;                    /**< +0x088, Position de la vue de poursuite. */
    double rear_view_x;                /**< +0x090, Position de la vue arrière (devant la voiture). */
    double rear_view_y;                /**< +0x098, Hauteur de la voiture, recopiée. */
    double rear_view_z;                /**< +0x0A0, Position de la vue arrière. */
    double target_yaw_rad;             /**< +0x0A8, Cap de la voiture, visé par yaw_rad. */
    double target_pitch_rad;           /**< +0x0B0, Tangage de la voiture, ajouté à l'inclinaison. */
    double target_rear_yaw_rad;        /**< +0x0B8, Cap de la voiture + pi, visé par rear_yaw_rad. */
    double terrain_height_offset;      /**< +0x0C0, Décalage de hauteur selon le genre du segment de piste. */
} FtSimCarCamera;

/**
 * Un participant de la course : joueur ou voiture de l'ordinateur, 0x4C octets.
 *
 * Origine : enregistrements pointés par g_race_participant_base (0x00552FFC), remplis au chargement
 * de la course d'après les réglages (FtSettings) ; même index que la voiture.
 */
typedef struct FtSimRaceParticipant {
    int32_t vehicle_model;                /**< +0x00, Modèle de voiture, 0 à 10. */
    int32_t driver_kind;                  /**< +0x04, 0 joueur sur cette machine, 1 ordinateur, 2 joueur distant. */
    int32_t control_device;               /**< +0x08, 0 clavier, 1 et 2 manette analogique, 3 boutons. */
    int32_t is_automatic_gearbox;         /**< +0x0C, 1 : boîte automatique. */
    int32_t gear_change_frames;           /**< +0x10, Boîte automatique : pas passés dans l'état voulu. */
    int32_t gear_change_delay;            /**< +0x14, Boîte automatique : pas à attendre avant de changer. */
    int32_t has_auto_accelerate;          /**< +0x18, 1 : accélération automatique sans frein. */
    unsigned char key_bindings[8];     /**< +0x1C, Touches du joueur, dans l'ordre des réglages. */
    int32_t last_key;                     /**< +0x24, Dernière touche de braquage appuyée. */
    int32_t previous_last_key;            /**< +0x28, Dernière touche au pas précédent. */
    int32_t viewport_left;                /**< +0x2C, Fenêtre d'affichage du joueur. */
    int32_t viewport_top;                 /**< +0x30, Fenêtre d'affichage du joueur. */
    int32_t viewport_right;               /**< +0x34, Fenêtre d'affichage du joueur. */
    int32_t viewport_bottom;              /**< +0x38, Fenêtre d'affichage du joueur. */
    char name[16];                     /**< +0x3C, Nom affiché. */
} FtSimRaceParticipant;

#pragma pack(pop)


typedef char FtSimCarBodySizeCheck[(sizeof(FtSimCarBody) == 0x1D0) ? 1 : -1];
typedef char FtSimCarBodySteeringCheck[(offsetof(FtSimCarBody, steering_rad) == 0xAC) ? 1 : -1];
typedef char FtSimCarCameraSizeCheck[(sizeof(FtSimCarCamera) == 0xC8) ? 1 : -1];
typedef char FtSimRaceParticipantSizeCheck[(sizeof(FtSimRaceParticipant) == 0x4C) ? 1 : -1];

/*
 * Accès aux enregistrements par index. Les tableaux sont rangés dans des adresses 32 bits
 * (FtAddress32, jusqu'à l'étape 8) : ces macros en font des pointeurs typés. Elles lisent la
 * déclaration de g_car_state_base, g_car_motion_base, g_sim_car_camera_base,
 * g_race_participant_base et g_app_active_race_participant_index visible au point d'emploi.
 */
/** Voiture d'index donné. */
#define FT_SIM_CAR(index) ((FtSimCar *)(uintptr_t)g_car_state_base + (index))
/** Corps physique de la voiture d'index donné. */
#define FT_SIM_CAR_BODY(index) ((FtSimCarBody *)(uintptr_t)g_car_motion_base + (index))
/** Caméra de la voiture d'index donné. */
#define FT_SIM_CAR_CAMERA(index) ((FtSimCarCamera *)(uintptr_t)g_sim_car_camera_base + (index))
/** Participant d'index donné. */
#define FT_SIM_PARTICIPANT(index)     ((FtSimRaceParticipant *)(uintptr_t)g_race_participant_base + (index))
/** Voiture traitée par la simulation (g_app_active_race_participant_index). */
#define FT_SIM_ACTIVE_CAR FT_SIM_CAR(g_app_active_race_participant_index)
/** Corps physique de la voiture traitée. */
#define FT_SIM_ACTIVE_CAR_BODY FT_SIM_CAR_BODY(g_app_active_race_participant_index)
/** Caméra de la voiture traitée. */
#define FT_SIM_ACTIVE_CAR_CAMERA FT_SIM_CAR_CAMERA(g_app_active_race_participant_index)
/** Participant de la voiture traitée. */
#define FT_SIM_ACTIVE_PARTICIPANT FT_SIM_PARTICIPANT(g_app_active_race_participant_index)

#endif /* FUNTRACKS_CAR_H */

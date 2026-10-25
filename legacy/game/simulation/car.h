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
    long surface_code;   /**< Code de surface du triangle (mot haut de sa face) ; -1 : aucun. */
    long normal[3];      /**< Normale (x, y, z) non normée ; normal[1] sert de diviseur. */
    long vertices[3][3]; /**< Les trois sommets (x, y, z) dans le monde. */
    long object_id;      /**< Premier mot de l'objet de piste. */
    long track_segment;  /**< Segment de piste de l'objet ; 10000 : aucun. */
    long object_kind;    /**< Genre de l'objet : moins de 100 piste, 300 à 349 objet spécial. */
} FtSimTrackContact;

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
    double body_pitch_tilt_deg;                      /**< +0x00B8, Inclinaison avant-arrière de la caisse due aux accélérations. */
    double body_roll_tilt_deg;                       /**< +0x00C0, Inclinaison latérale de la caisse due aux accélérations. */
    double body_pitch_damping;                       /**< +0x00C8, Amortissement de l'inclinaison avant-arrière (0,97). */
    double body_roll_damping;                        /**< +0x00D0, Amortissement de l'inclinaison latérale (0,97). */
    double body_pitch_limit_deg;                     /**< +0x00D8, Borne de l'inclinaison avant-arrière (35). */
    double body_roll_limit_deg;                      /**< +0x00E0, Borne de l'inclinaison latérale (20). */
    double unused_set_to_50;                         /**< +0x00E8, 50 au départ, jamais lu par le code connu. */
    double unused_set_to_80;                         /**< +0x00F0, 80 au départ, jamais lu par le code connu. */
    double heading_rad;                              /**< +0x00F8, Cap de la voiture. */
    double motion_heading_rad;                       /**< +0x0100, Direction de la vitesse (atan2), 0 à l'arrêt. */
    double pitch_rad;                                /**< +0x0108, Tangage, déduit de la pente sous les quatre coins. */
    double roll_rad;                                 /**< +0x0110, Roulis, déduit de la pente ; tourne en continu pendant un tonneau. */
    double speed_kmh;                                /**< +0x0118, Vitesse en km/h (valeur absolue de la vitesse du corps physique x 3,6). */
    double ground_height;                            /**< +0x0120, Hauteur du sol sous la voiture, moyenne des quatre coins, signe opposé à position_y. */
    double previous_ground_height;                   /**< +0x0128, ground_height du pas précédent. */
    double roll_rate_rad;                            /**< +0x0130, Pas de roulis ajouté tant que le roulis reste sous pi/4 (0,01). */
    uint8_t unidentified_after_roll_rate_rad[16];    /**< +0x0138, Jamais lu ni écrit par le code connu. */
    double grip;                                     /**< +0x0148, Adhérence : moyenne des poids des quatre surfaces sous les coins (0,4 au départ). */
    long wheel_surface_codes[4];                     /**< +0x0150, Code de surface sous chaque coin (-1 : rien ; <30 : sol roulable). */
    long previous_wheel_surface_codes[4];            /**< +0x0160, wheel_surface_codes du pas précédent. */
    FtSimTrackContact wheel_contacts[4];             /**< +0x0170, Dernier triangle de piste trouvé sous chaque coin. */
    long is_airborne;                                /**< +0x0270, 1 en l'air (saut, chute), 0 au sol. */
    long is_on_upper_level;                          /**< +0x0274, 1 sur une surface de code 10 à 19 (niveau supérieur, pont) ; élargit la recherche du sol. */
    long landing_frames;                             /**< +0x0278, Pas depuis l'atterrissage (1 à 4, son au premier), 0 sinon. */
    long gear;                                       /**< +0x027C, Rapport engagé : 0 marche arrière, 1 et 2 marche avant. */
    double gear_display;                             /**< +0x0280, Position de l'aiguille du rapport au tableau de bord (5 x rapport - 5, lissée). */
    double engine_rpm_percent;                       /**< +0x0288, Régime moteur affiché et entendu, 0 à 100. */
    double unused_cleared_at_start_a;                /**< +0x0290, 0 au départ, jamais lu par le code connu. */
    long is_rear_skidding;                           /**< +0x0298, 1 tant que l'arrière dérape (trace et son de dérapage). */
    long is_front_skidding;                          /**< +0x029C, 1 tant que l'avant dérape. */
    long rear_skid_end_x[4];                         /**< +0x02A0, Bord de la dernière trace arrière : X des quatre coins. */
    long rear_skid_end_y;                            /**< +0x02B0, Hauteur de la dernière trace arrière. */
    long rear_skid_end_z[4];                         /**< +0x02B4, Bord de la dernière trace arrière : Z des quatre coins. */
    long rear_skid_last_x;                           /**< +0x02C4, Point arrière à la dernière trace posée. */
    long rear_skid_last_z;                           /**< +0x02C8, Point arrière à la dernière trace posée. */
    long front_skid_end_x[4];                        /**< +0x02CC, Bord de la dernière trace avant : X des quatre coins. */
    long front_skid_end_y;                           /**< +0x02DC, Hauteur de la dernière trace avant. */
    long front_skid_end_z[4];                        /**< +0x02E0, Bord de la dernière trace avant : Z des quatre coins. */
    long front_skid_last_x;                          /**< +0x02F0, Point avant à la dernière trace posée. */
    long front_skid_last_z;                          /**< +0x02F4, Point avant à la dernière trace posée. */
    long forced_skid_frames;                         /**< +0x02F8, Pas de dérapage forcé restants (patinage, choc), décompté à chaque pas. */
    double body_corner_x[4];                         /**< +0x02FC, Coins de la caisse dans le repère de la voiture (boîte du maillage x 1,1). */
    double body_corner_z[4];                         /**< +0x031C, Coins de la caisse dans le repère de la voiture. */
    long weather_effect_frames;                      /**< +0x033C, Pas restants de l'effet météo sur la voiture (6 à l'entrée). */
    long unused_cleared_at_start_b;                  /**< +0x0340, 0 au départ, jamais lu par le code connu. */
    long keyboard_steering;                          /**< +0x0344, Braquage demandé au clavier : -100, 0 ou 100. */
    long unused_cleared_at_restart_a;                /**< +0x0348, Remis à 0 au départ et au redémarrage, jamais lu par le code connu. */
    long unused_cleared_at_restart_b;                /**< +0x034C, Remis à 0 au départ et au redémarrage, jamais lu par le code connu. */
    long is_just_recovered;                          /**< +0x0350, 1 juste après une remise en piste : le segment courant est gardé. */
    long is_recovering_fall;                         /**< +0x0354, Remise en piste après une sortie (objet dynamique de type 3). */
    long is_recovering_crash;                        /**< +0x0358, Remise en piste de type 7. */
    long is_recovering_drowned;                      /**< +0x035C, Remise en piste de type 10 (surface de code 304). */
    long is_surface_sound_playing;                   /**< +0x0360, 1 tant que le son de la surface (jeu d'effets 1) joue. */
    long track_segment;                              /**< +0x0364, Segment de piste sous la voiture ; négatif dans l'autre sens de parcours. */
    long previous_track_segment;                     /**< +0x0368, Segment avant le dernier changement. */
    long track_segment_kind;                         /**< +0x036C, Genre du segment (3 : deux directions à moyenner). */
    long sampled_track_segment;                      /**< +0x0370, Segment du dernier coin échantillonné, pour le passage de la ligne. */
    long laps_completed;                             /**< +0x0374, Tours terminés. */
    long lap_quarter;                                /**< +0x0378, Quart de tour atteint (0 à 3) ; 3 autorise le passage de la ligne. */
    double recovery_start_heading_rad;               /**< +0x037C, Cap au début de la remise en piste. */
    double recovery_start_x;                         /**< +0x0384, Position au début de la remise en piste. */
    double recovery_start_y;                         /**< +0x038C, Position au début de la remise en piste. */
    double recovery_start_z;                         /**< +0x0394, Position au début de la remise en piste. */
    long race_position;                              /**< +0x039C, Place courante (1 en tête). */
    long finish_position;                            /**< +0x03A0, Place à l'arrivée, 0 avant. */
    double race_time_s;                              /**< +0x03A4, Temps de course, figé à l'arrivée. */
    double lap_time_s;                               /**< +0x03AC, Temps du tour en cours. */
    double lap_times_s[4];                           /**< +0x03B4, [0] dernier tour, [n] tour n (1 à 3). */
    double lap_start_race_time_s;                    /**< +0x03D4, Temps de course au début du tour en cours. */
    FtAddress32 probe_contact_objects[4][10];        /**< +0x03DC, Par sonde : objets de piste touchés (liste terminée par 0). */
    FtAddress32 probe_contact_faces[4][10];          /**< +0x047C, Par sonde : face touchée de chacun de ces objets. */
    long engine_overrev_bonus;                       /**< +0x051C, Bonus de couple gagné en restant en haut du régime ; divisé par deux sinon. */
    long engine_overrev_frames;                      /**< +0x0520, Pas passés en haut du régime depuis le dernier bonus. */
    long engine_torque_bonus;                        /**< +0x0524, Bonus de couple fixe, ajouté à la courbe. */
    long has_finished;                               /**< +0x0528, 1 après la ligne d'arrivée du dernier tour. */
    long turbo_request;                              /**< +0x052C, Demande de turbo : 1 bouton tenu, 2 départ du turbo. */
    long previous_turbo_request;                     /**< +0x0530, turbo_request du pas précédent. */
    double turbo_charge;                             /**< +0x0534, Réserve de turbo, 0 à 100. */
    long turbo_mode;                                 /**< +0x053C, 0 rien, 1 turbo en cours, 2 turbo forcé. */
    long hud_blink_frame;                            /**< +0x0540, Compteur de clignotement d'un voyant du tableau de bord. */
    long turbo_sound_handle;                         /**< +0x0544, Son du turbo. */
    long turbo_sound_delay;                          /**< +0x0548, Pas avant de rejouer le son du turbo. */
    long turbo_frames;                               /**< +0x054C, Pas depuis le départ du turbo (flammes). */
    long turbo_burst_request;                        /**< +0x0550, 1 : départ de turbo demandé hors commande (réseau). */
    long rollover_frames;                            /**< +0x0554, Pas depuis le début d'un tonneau (fin à 80), 0 sinon. */
    long flattened_frames;                           /**< +0x0558, Pas depuis l'écrasement (maillage aplati), 0 sinon. */
    long is_flattened;                               /**< +0x055C, 1 tant que le maillage aplati est en place. */
    long is_flattening_locked;                       /**< +0x0560, 1 : la voiture reste aplatie tant qu'une autre est dessus. */
    long unused_cleared_at_start_c;                  /**< +0x0564, 0 au départ, jamais lu par le code connu. */
    long start_track_segment;                        /**< +0x0568, Segment de départ (0). */
    uint8_t unidentified_after_start_track_segment[16]; /**< +0x056C, Jamais lu ni écrit par le code connu. */
    long has_wall_contact;                           /**< +0x057C, 1 après un contact avec une surface de mur (codes 80 à 141). */
    long wrong_way_frames;                           /**< +0x0580, Compteur de marche à contresens (borne 120). */
    double body_pitch_tenth_deg;                     /**< +0x0584, Tangage affiché de la caisse, en dixièmes de degré. */
    double body_roll_tenth_deg;                      /**< +0x058C, Roulis affiché de la caisse, en dixièmes de degré. */
    double catch_up_bonus;                           /**< +0x0594, Bonus de rattrapage du joueur humain : (place - 1) x 1,5. */
    double catch_up_update_time;                     /**< +0x059C, Temps du fantôme au dernier calcul du bonus de rattrapage. */
    long is_second_button_held;                      /**< +0x05A4, Second bouton d'action tenu. */
    long is_full_throttle;                           /**< +0x05A8, 1 quand l'accélération dépasse 50. */
    long front_axle_distance;                        /**< +0x05AC, Distance du centre à l'essieu avant (roue 0). */
    long rear_axle_distance;                         /**< +0x05B0, Distance du centre à l'essieu arrière (roue 2). */
    long body_max_x;                                 /**< +0x05B4, Boîte du maillage de la caisse. */
    long body_min_x;                                 /**< +0x05B8, Boîte du maillage de la caisse (arrière : sortie des fumées). */
    long body_max_z;                                 /**< +0x05BC, Boîte du maillage de la caisse. */
    long body_min_z;                                 /**< +0x05C0, Boîte du maillage de la caisse. */
    long burst_sound_handle;                         /**< +0x05C4, Son de la gerbe d'étincelles. */
    long stuck_frames;                               /**< +0x05C8, Pas consécutifs avec les quatre coins sur des codes > 40. */
    double probe_spread;                             /**< +0x05CC, Écartement des sondes autour de la voiture : vitesse x 0,0045 + 1. */
    long finish_banner_frames;                       /**< +0x05D4, Pas d'apparition du panneau d'arrivée (borne 25). */
    long probe_surface_codes[4];                     /**< +0x05D8, Code de surface trouvé par chaque sonde. */
    long weather_saved_surface_codes[4];             /**< +0x05E8, Codes de surface mis de côté par la météo. */
    long hud_flash_frames;                           /**< +0x05F8, Compteur de clignotement d'un message du tableau de bord. */
    long uses_close_probes;                          /**< +0x05FC, 1 : les sondes ont été reprises à mi-distance. */
    long previous_uses_close_probes;                 /**< +0x0600, uses_close_probes du pas précédent. */
    long is_qualified;                               /**< +0x0604, 1 : qualifié pour la suite du championnat, la voiture continue de rouler. */
    long frames_on_segment;                          /**< +0x0608, Pas depuis le dernier changement de segment (borne 29). */
    double weather_values[5];                        /**< +0x060C, Valeurs de l'effet météo sur la voiture (0 au départ). */
    float collision_mass;                            /**< +0x0634, Masse dans les chocs avec les objets (10). */
    float collision_inertia;                         /**< +0x0638, Inertie de rotation dans les chocs (4000). */
    float collision_impulse;                         /**< +0x063C, Troisième grandeur du calcul de choc, écrite par lui. */
    double mean_axle_velocity_x;                     /**< +0x0640, Moyenne des vitesses des deux essieux. */
    double mean_axle_velocity_z;                     /**< +0x0648, Moyenne des vitesses des deux essieux. */
    long engine_voice_handles[2];                    /**< +0x0650, Les deux sons de moteur en boucle. */
    signed char engine_pitch_table_a[200];           /**< +0x0658, Hauteur du premier son de moteur par régime (x 2). */
    signed char engine_volume_table_a[200];          /**< +0x0720, Volume du premier son de moteur par régime. */
    signed char engine_pitch_table_b[200];           /**< +0x07E8, Hauteur du second son de moteur par régime. */
    signed char engine_volume_table_b[200];          /**< +0x08B0, Volume du second son de moteur par régime. */
    long response_sound_handles[2];                  /**< +0x0978, Sons de réponse de la voiture (voir update_active_car_sound_response.c). */
    uint8_t unidentified_after_response_sound_handles[28]; /**< +0x0980, Jamais lu ni écrit par le code connu. */
    long rear_skid_sound_handle;                     /**< +0x099C, Son du dérapage arrière. */
    long front_skid_sound_handle;                    /**< +0x09A0, Son du dérapage avant. */
    long keyboard_steering_hold;                     /**< +0x09A4, Maintien du braquage clavier : ±50, ramené vers 0 touche relâchée. */
    double keyboard_steering_target_rad;             /**< +0x09A8, Direction de la piste à l'appui de la touche de braquage. */
    double nearby_track_geometry[2000];              /**< +0x09B0, Triangles de piste proches, recueillis quand la voiture s'est éloignée. */
    long nearby_track_geometry_count;                /**< +0x4830, Nombre de triangles dans nearby_track_geometry. */
    double nearby_track_geometry_x;                  /**< +0x4834, Position au dernier recueil des triangles proches. */
    double nearby_track_geometry_z;                  /**< +0x483C, Position au dernier recueil des triangles proches. */
    long network_event;                              /**< +0x4844, Événement à transmettre aux autres joueurs (sortie, choc, surface), 0 après envoi. */
    long is_network_driven;                          /**< +0x4848, Remis à 0 à chaque pas ; non nul, la position n'est pas intégrée. */
} FtSimCar;


#pragma pack(pop)

typedef char FtSimTrackContactSizeCheck[(sizeof(FtSimTrackContact) == 64) ? 1 : -1];
typedef char FtSimCarSizeCheck[(sizeof(FtSimCar) == 0x484C) ? 1 : -1];
typedef char FtSimCarTurboCheck[(offsetof(FtSimCar, turbo_charge) == 0x534) ? 1 : -1];
typedef char FtSimCarProbeSpreadCheck[(offsetof(FtSimCar, probe_spread) == 0x5CC) ? 1 : -1];
typedef char FtSimCarNetworkCheck[(offsetof(FtSimCar, is_network_driven) == 0x4848) ? 1 : -1];

#pragma pack(push, 4)



#pragma pack(pop)


#endif /* FUNTRACKS_CAR_H */

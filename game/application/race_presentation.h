/**
 * @file race_presentation.h
 * @brief Présentation de la course : image de course, surimpressions, résultats, interface et
 * messages temporaires.
 */
#ifndef FUNTRACKS_RACE_PRESENTATION_H
#define FUNTRACKS_RACE_PRESENTATION_H

#include "game/base_types.h"
#include <math.h>
#include <stdio.h>
#include "game/world/world.h"
#include "render/software/sprite_descriptor.h"
#include "game/simulation/update_car_track_interaction.h"
#include "game/renderer/indexed_rect_composite.h"
#include "render/world/world_scene.h"
#include "game/renderer/configure_race_graphics_mode.h"
#include "game/audio/positional_sound.h"
#include "game/audio/cd_audio.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/math/game_math.h"
#include "render/software/software_render_parameters.h"
#include "game/simulation/car.h"
#include "game/simulation/world_object_records.h"

/* Proven partial views; functional grouping does not prove an object boundary. */



typedef struct FtHeightBox { int32_t value; } FtHeightBox;

enum FtRacePromptConstant {
    FT_PROMPT_PROMPT_RESTART = 2,
    FT_PROMPT_PROMPT_QUIT = 1,
    FT_PROMPT_PROMPT_TEXT_STRIDE = 30,
    FT_PROMPT_FONT_SLOT_STRIDE = 0x640,
    FT_PROMPT_OVERLAY_WIDTH = 320,
    FT_PROMPT_OVERLAY_HEIGHT = 100,
    FT_PROMPT_OVERLAY_BUFFER_OFFSET = 0x25800
};

#pragma pack(push,1)


typedef struct FtResultsLocals {
    int32_t position_x;                 /* pair passed to renderer; do not address before local */
    int32_t position_y;              /* physical frame slot immediately after position_x */
    int32_t unused_after_position;      /* jamais lu ni écrit */
    int32_t center_y;                   /* moitié de la hauteur de l'image */
    int32_t car_map[8];
    char swap_name[8];
    char message[52];
    int32_t scores[8];
    char retry_text[40];
    char quit_text[40];
} FtResultsLocals;

#pragma pack(pop)


typedef int32_t I32;

typedef unsigned char U8;


typedef struct Font { I32 loaded; I32 alignment; U8 rest[0x640-8]; } Font;





#pragma pack(push, 4)


typedef struct FtRaceCarShakeView {
    uint8_t auxiliary_state_before_shake[0x38];
    double shake_amount;                  /**< Secousse de l'interface après un choc ; +0x38. */
} FtRaceCarShakeView;

/** Positions du compteur de vitesse dans g_race_hud_configuration (relatives au coin bas droit
 *  de la vue du participant). Les cinq premiers mots servent à d'autres éléments. */
typedef struct FtRaceSpeedGaugeLayout {
    int32_t positions_before_gauge[5];
    int32_t dial_x;                       /**< Fond du compteur ; +0x14. */
    int32_t dial_y;                       /**< +0x18. */
    int32_t cap_x;                        /**< Cache de l'aiguille, dessiné après elle ; +0x1C. */
    int32_t cap_y;                        /**< +0x20. */
    int32_t needle_center_x;              /**< Pivot de l'aiguille ; +0x24. */
    int32_t needle_center_y;              /**< +0x28. */
    int32_t needle_length;                /**< Longueur de l'aiguille ; +0x2C. */
    int32_t needle_half_width;            /**< Demi-largeur de la base de l'aiguille ; +0x30. */
} FtRaceSpeedGaugeLayout;

/** Position du texte de vitesse dans la configuration de rendu active (8 mots). */
typedef struct FtRaceSpeedTextLayout {
    int32_t values_before_speed_text[6];
    int32_t speed_text_x;                 /**< +0x18. */
    int32_t speed_text_y;                 /**< +0x1C. */
} FtRaceSpeedTextLayout;

typedef struct FtRaceCarGaugeView {
    uint8_t car_state_before_gauge[0x288];
    double gauge_target;                  /**< Valeur visée du compteur (× 2,7 = degrés) ; +0x288. */
    double needle_angle_deg;              /**< Angle lissé de l'aiguille, borné à 270° ; +0x290. */
} FtRaceCarGaugeView;

typedef struct FtRaceCarSpeedView {
    uint8_t motion_state_before_speed[0x98];
    double speed;                         /**< Vitesse (× 3,6 = km/h affichés) ; +0x98. */
} FtRaceCarSpeedView;

/** Commande de rendu logiciel d'un triangle plein (aiguille du compteur) : sommets en 24.8. */
typedef struct FtRaceNeedleCommand {
    int32_t opcode;                       /**< 15 : triangle plein. */
    int32_t tip_x, tip_y, tip_z;          /**< Pointe de l'aiguille. */
    int32_t side_x, side_y, side_z;       /**< Côté de la base. */
    int32_t base_x, base_y, base_z;       /**< Autre côté de la base (longueur, pas demi-largeur). */
    int32_t colour;                       /**< Indice de palette (196). */
    int32_t parameter;                    /**< 0. */
} FtRaceNeedleCommand;

#pragma pack(pop)


typedef struct FtTimedMessageSlot {
    int32_t active;
    char text[100];
    int32_t lifetime;
    int32_t display_parameter;
    int32_t age;
    int32_t target_index;
} FtTimedMessageSlot;


enum FtTimedMessageRenderConstant {
    FT_MESSAGE_RENDER_TIMED_MESSAGE_COUNT = 5,
    FT_MESSAGE_RENDER_TIMED_MESSAGE_SLOT_SIZE = 0x78,
    FT_MESSAGE_RENDER_RACE_PARTICIPANT_SIZE = 0x4C,
    FT_MESSAGE_RENDER_LFT_FONT_SLOT_SIZE = 0x640
};

typedef struct FtTimedMessageRenderSlot {
    int32_t active_00;
    char text_04[100];
    int32_t lifetime_68;
    int32_t blink_half_period_6c;
    int32_t age_70;
    int32_t target_participant_74;
} FtTimedMessageRenderSlot;




/** Passe une liste de commandes de rendu logiciel au distributeur du rastériseur
 *  (render/software/raster/software_rasterizer_command_list.c). */
int ft_app_process_software_render_command_stream(void *state);
/** Enregistre le fantôme du meilleur tour dans son fichier GHOSTS\*.GST. */
extern void ft_app_save_ghost_car_recording(void);

/** Dessine une image de course : vues des voitures, interface, messages et
 *  surimpressions (pause, question, résultats). */
void ft_app_render_race_frame(double delta);
/** Choisit la voiture suivie par la caméra quand la voiture observée
 *  ne court plus. */
int32_t ft_app_update_observed_car_selection(void);
/** Déforme et fond l'image de la course (effet de transition), selon amount. */
void ft_app_apply_framebuffer_warp_blend(int32_t amount);
/**
 * Efface la cible temporaire et dessine les quatre lignes du menu pause,
 * leur selection, la valeur du choix CD et les marqueurs des participants.
 * Compose ensuite cette cible au centre du framebuffer et restaure le rendu.
 */
void ft_app_render_pause_menu_overlay(void);
/** Dessine la question « recommencer ? » ou « quitter ? » (O/N) de la
 *  langue choisie par-dessus l'image de la course. */
void ft_app_render_confirmation_prompt_overlay(void);
/** Fait avancer les écrans de fin de course : résultats, scores,
 *  records, passage au championnat et questions. */
void ft_app_update_race_results_presentation(void);
/** Dessine les libellés des résultats et les images des participants dans
 *  la zone de travail, puis rétablit la cible de l'image. */
void __cdecl ft_app_render_race_results_screen(void);
/** Affiche les coordonnées de la voiture (réglage de mise au point). */
void ft_app_draw_car_coordinate_debug_overlay(void);
/** Dessine l'interface de course (place, tour, temps...) de la voiture car_index. */
void ft_app_render_race_hud_status(int32_t car_index, void *effect_context);
/** Écrit un temps de course en « mm:ss:cc » (minutes plafonnées à 99) dans un
 *  tampon commun et le rend. */
char *ft_app_format_race_time(double elapsed_seconds);
/** Tableau de bord de la voiture car_index (aiguilles, vitesse)
 *  et secousses de sa vue ; le second paramètre est ignoré. */
void ft_app_update_race_hud_and_car_viewport_effects(int32_t car_index, void *unused_context);
/** Affiche un message pendant lifetime images (cinq places au plus). Rend la place
 *  prise, ou -1 si toutes sont occupées. */
int32_t ft_app_add_timed_message(
    const char *text,
    int32_t lifetime,
    int32_t display_parameter,
    int32_t target_index);
/** Vieillit les messages affichés et libère ceux qui ont expiré. */
void ft_app_update_timed_message_slot_lifetimes(void);
/** Dessine les messages affichés. */
void ft_app_render_timed_messages(void);


/* Championship threshold table at 0x005A2070, [tier][slot]; the two tiers
 * were once also declared as two separate six-entry tables.  Declared last on
 * purpose: moving this name earlier changes the register allocation of
 * ft_app_format_race_time (0x004408E0) and makes it non-exact. */
extern int32_t g_race_revealed_result_rows;
/** Table des sons des objets du monde, allouée à la création du monde. */
extern FtSimWorldObjectSound *g_sim_world_object_sound_table;
/** Nombre de sections de piste retenues au chargement de la géométrie. */
extern int32_t g_track_relevant_section_count;

#endif

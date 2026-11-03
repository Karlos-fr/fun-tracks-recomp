/**
 * @file update_frontend_sequence_frame.h
 * @brief Image de la séquence des menus, préparation de la scène des menus et arrêt.
 */
#ifndef FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H
#define FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H

#include "game/renderer/display_menu_runtime.h"
#include "game/application/menu_canada_resources.h"
#include "render/software/sprite_descriptor.h"
#include "game/world/world.h"

/** Chemin du fichier des couleurs des menus (palette au décalage 8). */
extern char g_menu_color_file_path[23];

/**
 * @brief Alloue les tampons de la scène des menus, charge leurs couleurs et tables, prépare l'image
 *        logicielle, dessine le premier libellé, puis démarre les entrées, les sons et les ressources des
 *        menus.
 * @return Le résultat de ft_gfx_initialize_menu_resources_and_state (1) : l'appelant teste EAX, laissé par ce
 *         dernier appel dans l'original.
 */
int32_t ft_gfx_initialize_menu_scene_resources(void);
/**
 * @brief Prépare le rastériseur pour une image : pont vers le noyau (EAX largeur, EBX hauteur, ESI contexte).
 * @param width Largeur de l'image.
 * @param height Hauteur de l'image.
 * @param context État du noyau.
 * @return 1.
 */
int ft_gfx_initialize_software_rasterizer(
    uint32_t width,
    uint32_t height,
    uint8_t *context);
/**
 * @brief Avance la séquence des menus d'une image : entrées, transitions, vidéos, palette et présentation.
 * @return Le code de résultat des menus (g_menu_frontend_result).
 */
int32_t ft_gfx_update_frontend_sequence_frame(void);
/**
 * @brief Arrête le son et le rendu, libère les ressources de rendu puis les allocations, dans l'ordre de
 *        l'original.
 * @return 1.
 */
int ft_gfx_shutdown_game_runtime_resources(void);
/** Ne fait rien (appelée après la lecture des entrées, comme dans l'original). */
void ft_gfx_no_op_after_direct_input_poll(void);

/** Objets du monde des menus (11 objets). */
extern FtAnimatedObjectTransform *g_menu_world_object_records;

#endif /* FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H */

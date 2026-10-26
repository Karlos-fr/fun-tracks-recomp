/**
 * @file session_asset_loading.h
 * @brief Chargement des données de la course : placements, maillages, textures, polices et images.
 */
#ifndef FUNTRACKS_SESSION_ASSET_LOADING_H
#define FUNTRACKS_SESSION_ASSET_LOADING_H

#include "game/data/global_data_links.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "render/software/lft_font.h"
#include "game/application/fatal_error.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/application_diagnostics.h"
#include "platform/ft_fs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/base_types.h"

/* Shared declarations for the session asset loading compilation unit. */

enum FtSessionAssetConstant {
    FT_TEXTURE_ALIGNMENT_BYTES = 0x10000
};




/** Placements des voitures (CARS.PLC), chargés au début de la course. */
extern uint8_t *g_car_placement_data;
/** Maillages du circuit (fichier .MSH du niveau). */
extern uint8_t *g_level_mesh_data;
/** Maillages des voitures (CARS.MSH). */
extern uint8_t *g_car_mesh_data;
/** Image du tableau de bord S_PAN (configuration de rendu 0). */
extern uint8_t *g_app_s_pan_gfx_pic_data;
/** Image du tableau de bord N_PAN (configuration de rendu 1). */
extern uint8_t *g_app_n_pan_gfx_pic_data;
/** Première image du tableau de bord H_PAN (configuration de rendu 2). */
extern uint8_t *g_app_h_pan1_pic_data;
/** Seconde image du tableau de bord H_PAN (configuration de rendu 2). */
extern uint8_t *g_app_h_pan2_pic_data;
/** Panneaux de la configuration de rendu 0. */
extern uint8_t *g_app_s_signs_pic_data;
/** Panneaux de la configuration de rendu 1. */
extern uint8_t *g_app_n_signs_pic_data;
/** Panneaux de la configuration de rendu 2. */
extern uint8_t *g_app_h_signs_pic_data;
/** Image de la coupe (POKAL) des écrans de fin. */
extern uint8_t *g_app_pokal_pic_data;



typedef struct FtTextureLoadWorkspace {
    char texture_path[52];
    uint32_t level_texture_size;
    uint32_t cars_texture_size;
    uint32_t smoke_texture_size;
    uint32_t darksmok_texture_size;
    uint32_t boom_texture_size;
    uint32_t exsmoke_texture_size;
    uint32_t divspr_texture_size;
    char texture_name[52];
} FtTextureLoadWorkspace;


/** Charge les placements des voitures et du circuit (fichiers .PLC). */
void ft_app_load_placement_data(void);
/** Charge les maillages des voitures et du circuit (fichiers .MSH). */
void ft_app_load_mesh_data(void);
/** Charge les textures du circuit, des voitures et les textures communes dans une
 *  seule allocation alignée, puis range l'adresse de chaque paquet. */
void ft_app_load_texture_data(void);
/** Charge les polices de la course (IGNITION.FNT...). */
void ft_app_load_fonts(void);
/** Charge les images de l'interface de course : tableaux de bord, panneaux et
 *  coupe. */
void ft_app_load_ui_picture_assets(void);
#endif /* FUNTRACKS_SESSION_ASSET_LOADING_H */

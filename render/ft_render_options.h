/**
 * @file ft_render_options.h
 * @brief Réglages des améliorations du rendu 3D (docs/GRAPHICS_PLAN.md).
 *
 * Chaque amélioration est un réglage à quelques valeurs, rangé dans fun_tracks_recomp.ini sous sa
 * clé, et lu par le rendu à chaque image : un changement s'applique tout de suite. La valeur 0 est
 * toujours l'image 3D d'avant les améliorations.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_OPTIONS_H
#define FT_RENDER_OPTIONS_H

#ifdef __cplusplus
extern "C" {
#endif

/** Réglages des améliorations du rendu 3D, dans l'ordre des lignes des options graphiques. */
typedef enum FtRenderOption {
    FT_RENDER_OPTION_FILTERING,  /**< Filtrage des textures : 0 net (texels francs), 1 lissé. */
    FT_RENDER_OPTION_MIPMAPS,    /**< Niveaux réduits des textures (avec le filtrage lissé) : 0 non, 1 oui. */
    FT_RENDER_OPTION_ANISOTROPY, /**< Filtrage anisotrope (avec les mipmaps) : 0 non, puis 2×, 4×, 8×, 16×. */
    FT_RENDER_OPTION_SHARPNESS,  /**< Netteté de la scène (avec le filtrage lissé) : 0 non, 1 faible, 2 moyenne. */
    FT_RENDER_OPTION_ANTIALIASING, /**< Anticrénelage de la scène : un FtRenderAntialiasing. */
    FT_RENDER_OPTION_SMOOTH_INTERFACE, /**< Interface lissée (menus, textes, compteurs) : 0 non, 1 oui. */
    FT_RENDER_OPTION_LIGHTING,   /**< Éclairage : 0 celui peint par le jeu, 1 nuancé par le soleil du circuit. */
    FT_RENDER_OPTION_SHADOWS,    /**< Ombres (avec l'éclairage dynamique) : 0 d'origine, 1 voitures, 2 voitures et décor. */
    FT_RENDER_OPTION_REFLECTIONS, /**< Reflets selon la matière, sol mouillé sous la pluie (avec l'éclairage dynamique) : 0 non, 1 oui (traînées des lumières), 2 complets (reflets en espace écran, docs/SSR_PLAN.md). */
    FT_RENDER_OPTION_RELIEF,     /**< Relief des surfaces (avec l'éclairage dynamique), curseur de 0 à 10 (force par
                                      dixièmes) : 4 le relief d'origine de la route et du sol ; au-delà, plus
                                      marqué, aussi sur le décor, docs/ATMOSPHERE_PLAN.md. */
    FT_RENDER_OPTION_ROUND_WHEELS, /**< Roues des voitures : 0 d'origine (prismes à cinq pans), 1 rondes, qui
                                        tournent en roulant. */
    FT_RENDER_OPTION_FRAME_RATE, /**< Images par seconde (docs/SMOOTH_FRAMES_PLAN.md) : 0 36 (une image par pas
                                      du jeu, comme en 1997), puis au plus 1 60, 2 120, 3 144, 4 le rythme de
                                      l'écran, avec des images entre deux pas. */
    FT_RENDER_OPTION_FPS_COUNTER, /**< Compteur d'images par seconde dans un coin de l'écran : 0 non, 1 oui. */
    FT_RENDER_OPTION_MENU_SIZE,  /**< Taille des menus : 0 normale (celle d'un jeu en 640 × 480), 1 grande (× 1,25),
                                      2 très grande (× 1,5). */
    FT_RENDER_OPTION_SUSPENSION, /**< Suspension des voitures (en 3D, image seule) : 0 non, 1 la caisse penche dans
                                      les virages et plonge au freinage. */
    FT_RENDER_OPTION_SMOOTH_SURFACES, /**< Surfaces lisses (avec l'éclairage dynamique) : 0 non, 1 la lumière varie
                                           doucement d'une face à l'autre (normales lissées), les arêtes vives
                                           restent franches (ft_render_smooth_normals.h). */
    FT_RENDER_OPTION_ROUNDED_SHAPES, /**< Formes arrondies (image seule), curseur de 0 à 10 : 0 non ; sinon les faces
                                          du décor (hors route) sont découpées et bombées, les arêtes plus vives
                                          que 25° + 5° par position restent droites (4 : 45°, 10 : 75°) ; normales
                                          calculées sur tout le circuit (ft_render_scene_set_track_objects). */
    FT_RENDER_OPTION_CAMERA_SHAKE, /**< Secousses de la caméra (en 3D, image seule), curseur de 0 à 10 : 0 non ;
                                        sinon leur force (5 : moyenne) ; chocs, réceptions, bosses, un peu la
                                        vitesse et le turbo (ft_render_camera_shake.h). */
    /* Sous-menu ATMOSPHÈRE (docs/SKY_PLAN.md, étape 4) : météo, moment et ciel. */
    FT_RENDER_OPTION_WEATHER,    /**< Météo ajoutée (décor) : 0 celle du circuit seule, 1 pluie, 2 orage, 3 neige. */
    FT_RENDER_OPTION_LENS,       /**< Météo sur la caméra (avec une météo ajoutée) : 0 non, 1 gouttes et flocons sur l'objectif. */
    FT_RENDER_OPTION_RIPPLES,    /**< Impacts de pluie sur le sol mouillé et l'eau (avec les reflets et une pluie ajoutée) : 0 non, 1 oui. */
    FT_RENDER_OPTION_TIME_OF_DAY, /**< Moment (avec l'éclairage dynamique) : 0 celui du circuit, 1 jour, 2 crépuscule, 3 nuit. */
    FT_RENDER_OPTION_SKY,        /**< Ciel derrière le décor, reflété par l'eau (avec l'éclairage dynamique) : 0 fond d'origine, 1 ciel (docs/SKY_PLAN.md). */
    /* docs/ATMOSPHERE_PLAN.md, étape 1 (avec l'éclairage dynamique). */
    FT_RENDER_OPTION_LIGHT_BALANCE, /**< Lumière : 0 douce (réglages de chaque circuit), 1 réaliste (déduite de la hauteur du soleil). */
    FT_RENDER_OPTION_SUN_HEIGHT, /**< Hauteur du soleil (la nuit, de la lune), curseur : 0 celle du circuit et du moment, puis 5° par position (jusqu'à 85°). */
    FT_RENDER_OPTION_SUN_DIRECTION, /**< Direction du soleil, curseur : celle du circuit tournée de 15° par position (jusqu'à 345°). */
    FT_RENDER_OPTION_MOON_PHASE, /**< Phase de la lune (avec le ciel), curseur : 0 gibbeuse, puis part éclairée du disque par dixièmes (10 : pleine lune). */
    FT_RENDER_OPTION_SOFT_SHADOWS, /**< Douceur des ombres (avec les ombres), curseur de 0 (nettes) à 10. */
    FT_RENDER_OPTION_FILM_LOOK,  /**< Rendu film : 0 non, 1 image en virgule flottante et courbe de couleurs façon cinéma. */
    FT_RENDER_OPTION_BLOOM,      /**< Halo autour des lumières fortes (avec le rendu film), curseur de 0 à 10. */
    FT_RENDER_OPTION_GOD_RAYS,   /**< Rayons de lumière du soleil (avec le ciel), curseur de 0 à 10. */
    FT_RENDER_OPTION_AMBIENT_OCCLUSION, /**< Recoins assombris (occlusion ambiante), curseur de 0 à 10. */
    FT_RENDER_OPTION_CLOUDS,     /**< Nuages du ciel (avec le ciel), curseur : 0 ceux de la météo, puis couverture par dixièmes. */
    FT_RENDER_OPTION_RAIN_AMOUNT, /**< Force de la pluie ajoutée, curseur : 0 celle d'origine, puis de 1 (bruine) à 10 (déluge). */
    FT_RENDER_OPTION_WIND,       /**< Vent, curseur de 0 (aucun) à 10 : pluie inclinée, nuages et gerbes poussés. */
    /* Sous-menu 3DFX (docs/3DFX_PLAN.md) : les différences de l'édition 3dfx de 1997. */
    FT_RENDER_OPTION_3DFX_EFFECTS, /**< Effets : 0 du jeu, 1 3dfx (atlas TFX, fumée et étincelles en vraies couleurs). */
    FT_RENDER_OPTION_3DFX_SCENERY, /**< Décor : 0 du jeu, 1 3dfx (cases redessinées des circuits : nuages, feuillage, eau, grilles). */
    FT_RENDER_OPTION_3DFX_RAIN,  /**< Pluie du circuit : 0 du jeu, 1 3dfx (traits du bleu au blanc, additifs). */
    FT_RENDER_OPTION_3DFX_SHADOWS, /**< Ombres du jeu : 0 du jeu, 1 3dfx (triangles sombres à moitié transparents). */
    FT_RENDER_OPTION_3DFX_COLORS, /**< Couleurs de la scène : 0 24 bits, 1 16 bits tramés comme une carte Voodoo. */
    FT_RENDER_OPTION_COUNT       /**< Nombre de réglages. */
} FtRenderOption;

/** Réglages des lignes des options graphiques (les premiers) ; les suivants sont ceux des sous-menus
 *  ATMOSPHÈRE puis 3DFX. */
#define FT_RENDER_OPTION_GRAPHICS_COUNT (FT_RENDER_OPTION_CAMERA_SHAKE + 1)
/** Premier réglage du sous-menu ATMOSPHÈRE. */
#define FT_RENDER_OPTION_FIRST_ATMOSPHERE FT_RENDER_OPTION_WEATHER
/** Premier réglage du sous-menu 3DFX. */
#define FT_RENDER_OPTION_FIRST_3DFX FT_RENDER_OPTION_3DFX_EFFECTS

/** Valeurs du réglage FT_RENDER_OPTION_ANTIALIASING. */
typedef enum FtRenderAntialiasing {
    FT_RENDER_ANTIALIASING_NONE, /**< Aucun : bords des faces en escalier, comme le jeu. */
    FT_RENDER_ANTIALIASING_FXAA, /**< Lissage des bords repérés sur l'image (FXAA). */
    FT_RENDER_ANTIALIASING_MSAA  /**< Quatre échantillons par pixel au tracé des faces (MSAA 4×). */
} FtRenderAntialiasing;

/**
 * @brief Valeur d'un réglage.
 * @param option Un FtRenderOption.
 * @return Rang de la valeur, de 0 à ft_render_option_value_count(option) - 1 ; 0 pour un réglage
 *         inconnu.
 * @note Les réglages sont lus dans le fichier de réglages au premier appel.
 */
int ft_render_option_get(int option);

/**
 * @brief Change un réglage et l'écrit dans le fichier de réglages (sauf réglages détachés du
 *        fichier, sous le harnais).
 * @param option Un FtRenderOption.
 * @param value Rang de la valeur ; hors bornes, la valeur 0.
 */
void ft_render_option_set(int option, int value);

/**
 * @brief Dit si un réglage a un effet avec les autres réglages (mipmaps, anisotrope et netteté
 *        demandent le filtrage lissé, l'anisotrope les mipmaps, la météo sur la caméra une météo
 *        ajoutée, les ombres, les reflets, le relief et
 *        le moment l'éclairage dynamique) : sinon, sa ligne est grisée et
 *        il est ignoré.
 * @param option Un FtRenderOption.
 * @return Non nul si le réglage a un effet.
 */
int ft_render_option_is_available(int option);

/**
 * @brief Dit quels atlas du patch 3dfx sont présents : sans eux, les réglages EFFETS et DÉCOR du
 *        sous-menu 3DFX n'ont pas d'effet (aucun CD, ni GOG, ni Steam ne les contient).
 * @param has_effect_atlases Non nul si les atlas d'effets (GENERAL\*.TFX) sont là.
 * @param has_scenery_atlases Non nul si les atlas des circuits (LEVELS\*\*.TFX) sont là.
 */
void ft_render_options_set_3dfx_atlases(int has_effect_atlases, int has_scenery_atlases);

/**
 * @brief Valeur d'un réglage qui a un effet : sa valeur s'il est disponible, 0 sinon.
 * @param option Un FtRenderOption.
 * @return Rang de la valeur en service.
 */
int ft_render_option_effective(int option);

/**
 * @brief Nombre de valeurs d'un réglage.
 * @param option Un FtRenderOption.
 * @return Nombre de valeurs (au moins 2), ou 0 pour un réglage inconnu.
 */
int ft_render_option_value_count(int option);

/**
 * @brief Dit si un réglage est un curseur, et de combien il avance par position.
 * @param option Un FtRenderOption.
 * @return Écart entre deux positions, dans l'unité du réglage (pour cent, degrés), ou 0 pour un
 *         réglage à choix dans une liste.
 */
int ft_render_option_slider_step(int option);

/**
 * @brief Change un réglage d'après sa clé et le mot de sa valeur, tels que dans le fichier de
 *        réglages (commande « option » du harnais).
 * @param key Clé du réglage (« filtrage »...), sans tenir compte de la casse.
 * @param value Mot de la valeur (« net », « lisse »...), sans tenir compte de la casse.
 * @return 1 si la clé et la valeur sont connues, 0 sinon (rien n'est changé).
 */
int ft_render_option_set_by_name(const char *key, const char *value);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_OPTIONS_H */

/**
 * @file ft_render.h
 * @brief Interface de rendu : image 8 bits et palette du jeu, présentées dans la fenêtre.
 *
 * Remplace les surfaces et la palette de DirectDraw (InitializeDirectDrawDisplay 0x0045B870,
 * CopyDirectDrawSurfacePixels 0x0045C300, FlipPrimaryDirectDrawSurfaceToBackBuffer 0x0045C5E0,
 * UploadRgbPaletteToDirectDraw 0x0045C800). Le jeu trace toujours lui-même ses images dans ses
 * tampons 8 bits avec le rastériseur d'origine (moteur logiciel) ; ft_render reçoit l'image finie
 * et sa palette de 256 couleurs, la convertit en couleurs vraies et l'affiche par une texture, en
 * 4:3 sur toute la hauteur de la fenêtre (bandes noires sur les côtés si besoin).
 *
 * Choix du moteur : réglage « engine » de fun_tracks_recomp.ini (ft_settings), ligne MOTEUR des
 * options graphiques : « software » (par défaut, l'image de 1997), « direct3d », « vulkan » ou
 * « metal » (WebGPU, scène 3D moderne, selon la plateforme ; image d'origine si la carte graphique
 * ne le permet pas). Anciennes valeurs : « original » (logiciel), « 3d » (premier dorsal 3D de la
 * plateforme). Le harnais garde le moteur logiciel. Les variables d'environnement
 * FT_RENDER_ENGINE=webgpu et FT_RENDER_3D=1 l'emportent (outils de mesure).
 */
#ifndef FT_RENDER_H
#define FT_RENDER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Nombre de couleurs de la palette. */
#define FT_RENDER_PALETTE_COLOR_COUNT 256

/** Largeur de la zone d'affichage en 4:3 sur laquelle l'image est étirée. */
#define FT_RENDER_DISPLAY_WIDTH 640
/** Hauteur de la zone d'affichage en 4:3 sur laquelle l'image est étirée. */
#define FT_RENDER_DISPLAY_HEIGHT 480

/** Moteurs d'affichage (réglage « engine », ligne MOTEUR des options graphiques). */
typedef enum FtRenderEngineKind {
    FT_RENDER_ENGINE_SOFTWARE = 0, /**< Image d'origine, tracée par le jeu (SDL). */
    FT_RENDER_ENGINE_DIRECT3D = 1, /**< Scène 3D, WebGPU sur Direct3D 12. */
    FT_RENDER_ENGINE_VULKAN = 2,   /**< Scène 3D, WebGPU sur Vulkan. */
    FT_RENDER_ENGINE_METAL = 3     /**< Scène 3D, WebGPU sur Metal. */
} FtRenderEngineKind;

/**
 * @brief Nombre de moteurs proposés sur cette plateforme (le logiciel en premier).
 * @return Le nombre de moteurs.
 */
int ft_render_engine_count(void);

/**
 * @brief Moteur proposé de rang index (0 : logiciel).
 * @param index Rang du moteur.
 * @return Un FtRenderEngineKind ; le logiciel pour un rang hors de la liste.
 */
int ft_render_engine_at(int index);

/**
 * @brief Rang d'un moteur parmi ceux proposés (inverse de ft_render_engine_at).
 * @param kind Moteur (FtRenderEngineKind).
 * @return Le rang, ou 0 (logiciel) pour un moteur que la plateforme ne propose pas.
 */
int ft_render_engine_index(int kind);

/**
 * @brief Moteur demandé (réglage « engine » lu au premier appel, ou dernier choix).
 * @return Un FtRenderEngineKind.
 */
int ft_render_get_engine(void);

/**
 * @brief Change le moteur demandé et l'écrit dans fun_tracks_recomp.ini (hors harnais). Il prend
 *        effet au prochain ft_render_create (l'appelant refait l'affichage).
 * @param kind Un FtRenderEngineKind proposé sur cette plateforme.
 */
void ft_render_set_engine(int kind);

/**
 * @brief Moteur en service : celui demandé, ou le logiciel après un repli.
 * @return Un FtRenderEngineKind.
 */
int ft_render_active_engine(void);

/**
 * @brief Format demandé pour l'image 3D (réglage « aspect_ratio », ligne FORMAT des options graphiques) :
 *        écran large (« wide », par défaut) ou 4:3. Sans effet avec le moteur logiciel.
 * @return Non nul pour l'écran large.
 */
int ft_render_get_wide_format(void);

/**
 * @brief Accroche de ce que le jeu dessine ensuite dans la dernière vue de course (écran large,
 *        docs/WIDESCREEN_PLAN.md, étape 3) : sprites d'interface et pixels du calque d'interface
 *        suivent le bord de la vue élargie d'après lequel le jeu les place.
 * @param anchor Un FtRenderAnchor (ft_render_scene.h) ; FT_RENDER_ANCHOR_NONE à la fin.
 */
void ft_render_set_interface_anchor(int anchor);

/**
 * @brief Taille de l'image du jeu à l'écran pour l'image en cours (remise à 1 après chaque
 *        présentation) : les menus, toujours en 320 × 200, prennent la place qu'ils auraient dans
 *        la résolution du jeu, comme le menu pause en course, ou plus (TAILLE MENUS) ; l'image est
 *        centrée, ou placée selon ft_render_set_image_anchor. Les vues de course (course de démo
 *        des menus) gardent tout l'écran.
 * @param scale_x Part de la largeur (1 : toute la largeur ; au-delà, l'image déborde de l'écran),
 *        jusqu'à 4.
 * @param scale_y Part de la hauteur (1 : toute la hauteur), jusqu'à 4.
 */
void ft_render_set_image_scale(double scale_x, double scale_y);

/**
 * @brief Point de l'image du jeu qui garde sa place à l'écran quand elle change de taille, pour
 *        l'image en cours (remis au milieu après chaque présentation).
 * @param anchor_y Hauteur du point, en part de la hauteur de l'image (0 le haut, 0,5 le milieu).
 */
void ft_render_set_image_anchor(double anchor_y);

/**
 * @brief Point fixe de l'image du jeu pour l'image en cours (ft_render_set_image_anchor).
 * @return Sa hauteur, en part de la hauteur de l'image.
 */
double ft_render_get_image_anchor(void);

/**
 * @brief Taille de l'image du jeu à l'écran pour l'image en cours (ft_render_set_image_scale).
 * @param scale_x Reçoit la part de la largeur.
 * @param scale_y Reçoit la part de la hauteur.
 */
void ft_render_get_image_scale(double *scale_x, double *scale_y);

/** Travaux du rendu comptés par la mesure des images (FT_RENDER_STATS). */
typedef enum FtRenderCounter {
    FT_RENDER_COUNTER_PAGE_BYTES,    /**< Octets de pages de texture envoyés à la carte graphique. */
    FT_RENDER_COUNTER_PAGE_MS,       /**< Millisecondes de processeur passées à les envoyer. */
    FT_RENDER_COUNTER_PAGE_HASH_MS,  /**< Millisecondes à relire les pages pour les mipmaps (empreintes). */
    FT_RENDER_COUNTER_HD_LOADS,      /**< Images HD lues et décodées (pack de textures). */
    FT_RENDER_COUNTER_HD_MS,         /**< Millisecondes passées à les lire, décoder et envoyer. */
    FT_RENDER_COUNTER_PREPARE_MS,    /**< Millisecondes de préparation de la scène 3D. */
    FT_RENDER_COUNTER_COUNT          /**< Nombre de compteurs. */
} FtRenderCounter;

/**
 * @brief Ajoute à un compteur de la mesure des images (FT_RENDER_STATS) ; sans effet sans mesure.
 * @param counter Un FtRenderCounter.
 * @param amount Quantité ajoutée.
 */
void ft_render_count(int counter, double amount);

/**
 * @brief Ajoute à un compteur de durée le temps écoulé depuis un instant (FT_RENDER_STATS).
 * @param counter Un FtRenderCounter de millisecondes.
 * @param start Instant de départ (SDL_GetPerformanceCounter), ou 0 sans mesure.
 */
void ft_render_count_since(int counter, uint64_t start);

/**
 * @brief Instant de départ d'une durée mesurée (FT_RENDER_STATS).
 * @return SDL_GetPerformanceCounter, ou 0 sans mesure (rien n'est compté).
 */
uint64_t ft_render_count_start(void);

/**
 * @brief Graine du hasard des effets ajoutés par le rendu 3D (pluie, neige, gouttes sur la caméra,
 *        ronds de pluie, éclairs) : différente à chaque lancement, pour qu'ils ne se répètent pas
 *        d'une partie à l'autre ; fixe quand un scénario rejoue (FT_HARNESS_SCRIPT), pour que le banc
 *        d'essai du rendu reste reproductible.
 * @return La graine, la même pendant toute la partie.
 */
uint32_t ft_render_random_seed(void);

/**
 * @brief Largeur de l'image élargie où l'interface de course est recomposée en écran large (l'image du jeu au
 *        milieu, une marge de chaque côté) : la largeur de l'image du jeu fois ft_render_wide_view_factor
 *        dans une image de course, sa largeur sinon.
 * @return La largeur, en pixels de l'image du jeu.
 */
int ft_render_wide_image_width(void);

/**
 * @brief Élargissement des vues de course par l'écran large : largeur de la fenêtre sur sa largeur en 4:3.
 * @return 1,33 en 16:9, ou 1 sans élargissement (moteur logiciel, format 4:3, fenêtre étroite).
 */
double ft_render_wide_view_factor(void);

/**
 * @brief Change le format de l'image 3D et l'écrit dans fun_tracks_recomp.ini (hors harnais).
 * @param is_wide Non nul pour l'écran large, 0 pour le 4:3.
 */
void ft_render_set_wide_format(int is_wide);

/**
 * @brief Prépare le rendu dans la fenêtre du jeu (ft_window_create doit précéder).
 * @param width Largeur de l'image du jeu en pixels (640 ou 320).
 * @param height Hauteur de l'image du jeu en pixels (480 ou 200).
 * @return 1 en cas de succès, 0 sinon.
 * @note L'image commence noire, la palette noire pour la couleur 0 et blanche pour les autres,
 * comme la palette créée par DirectDraw en 1997.
 */
int ft_render_create(int width, int height);

/** @brief Libère le rendu (avant ft_window_destroy ; sans effet s'il n'existe pas). */
void ft_render_destroy(void);

/**
 * @brief Change la taille de l'image du jeu (changement de mode graphique).
 * @param width Nouvelle largeur en pixels.
 * @param height Nouvelle hauteur en pixels.
 * @return 1 en cas de succès, 0 sinon.
 * @note L'image redevient noire et la palette revient à celle de ft_render_create().
 */
int ft_render_set_image_size(int width, int height);

/**
 * @brief Remplace la palette.
 * @param rgb 256 couleurs de trois octets (rouge, vert, bleu, de 0 à 255).
 */
void ft_render_set_palette(const unsigned char *rgb);

/**
 * @brief Copie la palette courante.
 * @param rgb Reçoit 256 couleurs de trois octets (rouge, vert, bleu).
 */
void ft_render_get_palette(unsigned char *rgb);

/**
 * @brief Copie un rectangle de pixels 8 bits dans l'image du jeu.
 * @param source Premier pixel du rectangle.
 * @param source_pitch Octets d'une ligne de source.
 * @param width Largeur du rectangle.
 * @param height Hauteur du rectangle.
 * @param destination_x Colonne de l'image où va le coin haut gauche.
 * @param destination_y Ligne de l'image où va le coin haut gauche.
 * @note Le rectangle est rogné aux bords de l'image.
 */
void ft_render_write_image(const unsigned char *source, int source_pitch, int width, int height,
                           int destination_x, int destination_y);

/**
 * @brief Garde l'image du jeu juste après le tracé du décor d'une vue, avant l'interface.
 * @param pixels Image 8 bits du jeu (même taille que celle de ft_render).
 * @param pitch Octets d'une ligne de pixels.
 * @param left Colonne de gauche de la vue.
 * @param top Ligne du haut de la vue.
 * @param right Colonne de droite de la vue (comprise).
 * @param bottom Ligne du bas de la vue (comprise).
 * @note Ce que le jeu dessine ensuite dans la vue (compteurs, textes) forme le calque
 * d'interface que le moteur 3D pose sur sa scène ; hors des vues, tout est interface.
 */
void ft_render_mark_world_image(const unsigned char *pixels, int pitch, int left, int top, int right,
                                int bottom);

/**
 * @brief Marque comme interface des pixels composés dans l'image du jeu après le tracé du décor
 *        (menu pause, question, assombrissement) : dans une image de course, le calque 3D ne garde
 *        opaques que les pixels marqués, avec l'accroche courante (ft_render_set_interface_anchor).
 * @param destination Premier pixel composé dans l'image du jeu.
 * @param destination_pitch Octets d'une ligne de l'image du jeu.
 * @param source Premier pixel de l'image composée ; 0 n'y change rien.
 * @param source_pitch Octets d'une ligne de l'image composée.
 * @param width Largeur composée.
 * @param height Hauteur composée.
 * @note Sans effet hors du mode 3D ou pour une autre image que celle du décor marqué.
 */
void ft_render_mark_interface_pixels(const unsigned char *destination, int destination_pitch,
                                     const unsigned char *source, int source_pitch, int width,
                                     int height);

/**
 * @brief Marque comme interface un rectangle écrit en entier dans l'image du jeu après le tracé du
 *        décor (voir ft_render_mark_interface_pixels).
 * @param destination Premier pixel écrit dans l'image du jeu.
 * @param destination_pitch Octets d'une ligne de l'image du jeu.
 * @param width Largeur écrite.
 * @param height Hauteur écrite.
 */
void ft_render_mark_interface_rect(const unsigned char *destination, int destination_pitch, int width, int height);

/**
 * @brief Masque de couverture du calque d'interface, pour tracer une seconde fois dans ce masque ce
 *        que le jeu vient de dessiner dans l'image après le tracé du décor (mêmes pixels marqués).
 * @param pixels Image où le jeu dessine.
 * @param pitch Octets d'une ligne de cette image.
 * @param value Reçoit la valeur d'un pixel couvert (avec l'accroche courante).
 * @return Le masque, de même taille et même pas que l'image du jeu ; NULL hors du mode 3D ou pour
 *         une autre image que celle du décor marqué.
 */
unsigned char *ft_render_interface_coverage(const unsigned char *pixels, int pitch, unsigned char *value);

/**
 * @brief Effet d'assombrissement d'une ligne de l'image (cercle d'ouverture ou de fermeture de la
 *        course 0x004382F0, ondulation des menus 0x004043D0) : en mode 3D, le rendu l'applique à
 *        toute l'image (scène, interface, côtés élargis) ; sinon le jeu le fait lui-même.
 * @param y Ligne de l'image du jeu.
 * @param band_row Valeurs de la bande pour cette ligne (0 : pixel inchangé), band_width colonnes.
 * @param first_column Colonne de la bande qui tombe sur la colonne 0 de l'image.
 * @param band_width Nombre de colonnes de la bande.
 * @param blend_table Table de couleurs du mélange (valeur de la bande × 256 + couleur à l'écran).
 * @return Non nul si le rendu applique l'effet : le jeu ne mélange pas alors la ligne lui-même.
 * @note Vaut pour l'image en cours ; oublié à son affichage.
 */
int ft_render_effect_shade_row(int y, const unsigned char *band_row, int first_column, int band_width,
                               const unsigned char *blend_table);

/**
 * @brief Dit si un sprite copié dans cette image est tracé par le moteur GPU plutôt qu'en
 *        logiciel : en mode 3D, dans l'image du jeu, une fois le décor d'une vue tracé
 *        (l'interface de la course, posée sur la scène 3D).
 * @param pixels Premier pixel de l'image où le jeu copie le sprite : le début de l'image du monde,
 *        ou un de ses pixels (la bande du jeu dans la grande image des menus, docs/MENU_PLAN.md).
 * @return Non nul si le sprite va au moteur GPU (ft_render_scene_add_sprite).
 */
int ft_render_takes_interface_sprite(const unsigned char *pixels);

/**
 * @brief Dit si les menus sont tracés par la carte graphique (docs/TEXTURE_PACKS_PLAN.md) : scène 3D
 *        des menus et pack de textures avec des images d'interface. Les sprites tracés dans une image des
 *        menus attendent alors d'arriver dans l'image affichée (ft_render_add_menu_sprite).
 * @return Non nul dans ce cas.
 */
int ft_render_is_menu_hd(void);

/**
 * @brief Fait suivre une image où le jeu compose ses menus (images des menus, capsules des pages de
 *        réglages) : les sprites qu'il y trace attendent leur recopie dans l'image affichée.
 * @param pixels Premier pixel de l'image.
 * @param pitch Octets d'une ligne.
 * @param height Nombre de lignes.
 */
void ft_render_track_menu_image(const unsigned char *pixels, int pitch, int height);

/**
 * @brief Dit si un sprite copié dans cette image attend la carte graphique (ft_render_is_menu_hd et une
 *        image des menus suivie) plutôt que d'être tracé en logiciel.
 * @param pixels Premier pixel de l'image où le jeu copie le sprite.
 * @param pitch Octets d'une ligne de cette image.
 * @return Non nul si le sprite attend (ft_render_add_menu_sprite).
 */
int ft_render_takes_menu_sprite(const unsigned char *pixels, int pitch);

/** Sprite d'interface (render/ft_render_scene.h). */
struct FtRenderSceneSprite;

/**
 * @brief Met en attente un sprite tracé dans une image des menus.
 * @param sprite Sprite, coins et découpe en pixels depuis anchor.
 * @param anchor Pixel de l'image d'où ses coordonnées partent.
 * @param pitch Octets d'une ligne de cette image.
 */
void ft_render_add_menu_sprite(const struct FtRenderSceneSprite *sprite, const unsigned char *anchor, int pitch);

/**
 * @brief Les sprites en attente dans un rectangle recopié le sont avec lui (ils restent aussi dans la
 *        source, comme ses pixels).
 * @param source Premier pixel du rectangle source.
 * @param source_pitch Octets d'une ligne de la source.
 * @param width Largeur.
 * @param height Hauteur.
 * @param destination Premier pixel du rectangle de destination.
 * @param destination_pitch Octets d'une ligne de la destination.
 */
void ft_render_copy_menu_sprites(const unsigned char *source, int source_pitch, int width, int height,
                                 const unsigned char *destination, int destination_pitch);

/**
 * @brief Montre une image que le jeu trace une fois puis présente telle quelle, d'une mise à jour à l'autre
 *        (écran de chargement) : suivie comme une image des menus, elle est l'image du jeu à chaque
 *        présentation, et ses sprites y restent jusqu'à son effacement. Ses sprites d'avant sont oubliés.
 * @param pixels Premier pixel de l'image, ou NULL pour ne plus la montrer (ses sprites sont oubliés).
 * @param pitch Octets d'une ligne.
 * @param height Nombre de lignes.
 */
void ft_render_show_screen_image(const unsigned char *pixels, int pitch, int height);

/**
 * @brief Met en attente, dans une image des menus, l'image du pack d'un rectangle d'une planche annoncée
 *        (ft_render_texture_pack_note_picture), à la place où le jeu en recopie les pixels.
 * @param anchor Pixel de l'image où le jeu pose le coin haut gauche du rectangle.
 * @param pitch Octets d'une ligne de cette image.
 * @param picture Premier pixel du rectangle dans la planche.
 * @param width Largeur.
 * @param height Hauteur.
 * @return Non nul si l'image est en attente (le pack l'a et les menus sont tracés par la carte graphique).
 */
int ft_render_add_menu_picture(const unsigned char *anchor, int pitch, const void *picture, int width, int height);

/**
 * @brief Oublie les sprites recopiés (ft_render_copy_menu_sprites) dont toute la partie visible est dans
 *        un rectangle que le jeu repeint (bande de la barre de progression) ; les sprites tracés, et les
 *        copies qui en débordent, restent.
 * @param pixels Premier pixel du rectangle.
 * @param pitch Octets d'une ligne.
 * @param width Largeur.
 * @param height Hauteur.
 */
void ft_render_drop_menu_copies(const unsigned char *pixels, int pitch, int width, int height);

/**
 * @brief Oublie les sprites en attente dans un rectangle effacé.
 * @param pixels Premier pixel du rectangle.
 * @param pitch Octets d'une ligne.
 * @param width Largeur.
 * @param height Hauteur.
 */
void ft_render_drop_menu_sprites(const unsigned char *pixels, int pitch, int width, int height);

/**
 * @brief Place dans l'image du monde du premier pixel de l'image visée par un sprite d'interface.
 * @param pixels Premier pixel de l'image visée.
 * @param column Reçoit sa colonne.
 * @param row Reçoit sa ligne.
 * @return Non nul s'il est dans l'image du monde.
 */
int ft_render_interface_sprite_origin(const unsigned char *pixels, int *column, int *row);

/**
 * @brief Attente du retour de balayage à chaque présentation, comme la bascule de DirectDraw (par
 *        défaut) ; le harnais la coupe pour avancer à son propre rythme. À régler avant ft_render_create.
 * @param waits Non nul pour attendre.
 */
void ft_render_set_waits_for_vblank(int waits);

/** @brief Remet toute l'image à la couleur 0. */
void ft_render_clear_image(void);

/**
 * @brief Indique si la scène 3D moderne est tracée (moteur WebGPU et mode 3D actif) : le jeu ne
 * trace alors plus le décor en logiciel, seulement le fond et l'interface.
 * @return Non nul en mode 3D.
 */
int ft_render_is_scene_3d(void);

/**
 * @brief Lancement rapide (docs/FAST_START_PLAN.md) : avancement de la préparation du moteur 3D, qui
 *        tourne sur un autre fil pendant que le moteur logiciel montre l'image.
 * @return De 0 à 100 pendant la préparation, -1 sans préparation en cours.
 */
int ft_render_pending_3d_progress(void);

/**
 * @brief Libellé posé au-dessus de la barre de préparation du moteur 3D (écrit par le jeu avec ses
 *        polices, dans sa langue) ; copié.
 * @param pixels Image en couleurs vraies (0xAARRGGBB ; alpha nul : transparent), ligne après ligne, à
 *        l'échelle d'une image de 320 pixels de large.
 * @param width Largeur en pixels.
 * @param height Hauteur en pixels.
 */
void ft_render_set_progress_label(const uint32_t *pixels, int width, int height);

/**
 * @brief Affiche l'image du jeu avec la palette courante.
 * @note Attend le retour de balayage de l'écran, comme la bascule de DirectDraw, sauf sous le
 * harnais de comparaison, qui avance à son propre rythme.
 */
void ft_render_present(void);

/**
 * @brief Images fluides (docs/SMOOTH_FRAMES_PLAN.md) : pendant que le jeu attend son pas suivant, trace
 *        la dernière image présentée avec ses caméras et ses objets mobiles avancés vers la scène que
 *        le jeu a finie pour son image suivante (moteur 3D, image de course, ligne IMAGES FLUIDES,
 *        hors harnais) ; sans synchronisation verticale, pas plus souvent que l'écran.
 * @param since_step Temps écoulé depuis le dernier pas, en pas du jeu.
 * @param step_delta Durée du dernier pas, en pas du jeu (1 ou plus : le jeu ne fait un pas qu'à une image
 *        de l'écran, au moins 1/36 s après le précédent ; sur un écran à 60 Hz, toutes les deux images,
 *        soit 1,2 pas).
 * @return 1 si une image a été tracée, 0 sinon.
 */
int ft_render_present_between(double since_step, double step_delta);

/**
 * @brief Pas du jeu que couvre l'image en cours de tracé, pour les effets du moteur 3D qui avancent à
 *        chaque image (ondes, pluie, feux) : 1 sans images fluides ; avec elles, la part du pas depuis
 *        l'image précédente (leur somme fait 1 par pas).
 * @return Part de pas, de 0 à 1.
 */
double ft_render_frame_steps(void);

/**
 * @brief Dit si l'image en cours de tracé est celle d'un pas du jeu, et non une image entre deux pas :
 *        les effets du moteur 3D qui suivent le jeu pas à pas (éclaboussures, gouttes sur l'objectif)
 *        n'avancent qu'avec elle.
 * @return 1 pour l'image d'un pas, 0 entre deux pas.
 */
int ft_render_is_step_frame(void);

/**
 * @brief Temps de jeu que couvre la prochaine image présentée, quand le jeu ne la présente pas à chaque
 *        pas : les menus, qui suivent le rythme de l'écran (effets du moteur 3D de la course de démo).
 * @param steps Pas du jeu écoulés depuis l'image précédente.
 * @param is_step Non nul si un pas du jeu a eu lieu depuis l'image précédente.
 */
void ft_render_set_frame_time(double steps, int is_step);

/**
 * @brief Images fluides de la course de démo des menus (docs/SMOOTH_FRAMES_PLAN.md) : les menus suivent
 *        le rythme de l'écran, la course avance par pas ; ses vues (vues de course de la scène en
 *        cours) montrent caméra et objets mobiles entre leurs positions des deux derniers pas (moteur
 *        3D, ligne IMAGES/SECONDE au-delà de 36). À appeler après avoir tracé ces vues.
 * @param is_new_step Non nul si un pas a eu lieu depuis l'image précédente.
 * @param since_step Temps écoulé depuis le dernier pas, en pas du jeu (0 juste après un pas).
 * @param step_delta Durée du dernier pas, en pas du jeu (voir ft_render_present_between).
 */
void ft_render_smooth_race_views(int is_new_step, double since_step, double step_delta);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_H */

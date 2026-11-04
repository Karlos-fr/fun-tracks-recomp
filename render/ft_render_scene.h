/**
 * @file ft_render_scene.h
 * @brief Scène 3D d'une image : caméra et objets visibles, donnés par le jeu au moteur GPU.
 *
 * Le jeu choisit lui-même les objets que la caméra voit, puis les projette pour son rastériseur
 * (ft_scene_build_world_renderer_polygon_commands, FUN_WIN.EXE 0x00449FA0). Juste avant cette
 * projection, il donne ici la caméra et ces objets ; le moteur GPU les trace en vraie 3D, le
 * moteur logiciel les ignore. Une image compte une vue, deux en écran partagé, une pour la
 * voiture des menus.
 *
 * Types de base du C seulement (int : 32 bits, short : 16 bits) : l'en-tête est inclus par le
 * code de 1997, qui définit lui-même int.
 */
#ifndef FT_RENDER_SCENE_H
#define FT_RENDER_SCENE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Nombre maximal de vues par image (écran partagé : deux ; menus : la course de démo et jusqu'à
 *  quatre voitures de l'aperçu pendant que le carrousel tourne). */
#define FT_RENDER_SCENE_MAX_VIEWS 8
/** Nombre maximal d'objets d'une vue (taille de la liste des objets visibles du jeu). */
#define FT_RENDER_SCENE_MAX_OBJECTS 1500

/**
 * Caméra d'une vue, dans les unités du jeu. Un sommet du monde (x, y, z), relatif à la caméra, va
 * à l'écran par la rotation des trois angles puis la projection : x_écran = center_x +
 * scale_x × projection_scale × X / Z, y_écran = center_y + scale_y × Y / Z (formule exacte dans
 * ft_scene_build_world_renderer_polygon_commands).
 */
typedef struct FtRenderCamera {
    double position[3];            /**< Position x, y, z dans le monde. */
    double angles_tenth_degree[3]; /**< Tangage, lacet, roulis, en dixièmes de degré. */
    double projection_scale;       /**< Facteur horizontal ; négatif : image retournée (rétroviseur). */
    int scale_x;               /**< Focale horizontale, en pixels. */
    int scale_y;               /**< Focale verticale, en pixels. */
    int depth_bias;            /**< Profondeur ajoutée à chaque sommet (plan proche). */
    int center_x;              /**< Centre de projection à l'écran, en pixels. */
    int center_y;              /**< Centre de projection à l'écran, en pixels. */
} FtRenderCamera;

/** Rectangle de l'écran où la vue est tracée, en pixels, bornes comprises. */
typedef struct FtRenderViewport {
    int left;   /**< Colonne de gauche. */
    int top;    /**< Ligne du haut. */
    int right;  /**< Colonne de droite. */
    int bottom; /**< Ligne du bas. */
} FtRenderViewport;

/** Objet visible : un maillage du jeu posé dans le monde. */
typedef struct FtRenderObject {
    const int *mesh;        /**< Maillage en mémoire (fichier MSH chargé) : nombre de sommets, puis sommets et faces. */
    int position[3];        /**< Position x, y, z dans le monde. */
    short angles[3];          /**< Rotations x, y, z de l'objet (toutes nulles : objet non tourné). */
    short tag;                /**< Moins de 100 : décor fixe ; 100 + rang : voiture ; 200, 210 : objets mobiles. */
    const unsigned char *texture_set; /**< Pages de texture de l'objet (niveau de détail le plus fin), ou NULL ;
                                     une face y choisit sa page par son décalage (multiple de 64 Ko). */
} FtRenderObject;

/** Tables de couleurs du jeu lues par les faces (64 Ko chacune, lues ligne × 256 + colonne). */
typedef struct FtRenderSceneTables {
    const unsigned char *translucent; /**< Faces translucides (codes 18 et 22) : [texel][écran]. */
    const unsigned char *overlay;     /**< Faces de code 19 et 23 et sprites de code 7 : [texel][écran] ;
                                     ombres (code 20) et points (code 2) : [ligne][écran]. */
    const unsigned char *color_blend; /**< Sprites de code 8 : [texel][écran]. */
    const unsigned char *shade;       /**< Table d'ombrage du circuit : couleur des faces de code 15. */
    const unsigned char *palette;     /**< Palette de la vue (256 couleurs RVB), ou NULL pour la palette
                                     affichée (course de démo des menus : celle du circuit). */
    const unsigned char *base_palette; /**< Palette des textures sans effet passager (256 couleurs RVB : celle
                                     du fichier .COL du circuit), ou NULL : un écart de la palette de la
                                     vue (flash d'un éclair, fondu) est reporté sur les images du pack. */
} FtRenderSceneTables;

/** Vue d'une image : rectangle d'écran, caméra et objets visibles. */
typedef struct FtRenderSceneView {
    FtRenderViewport viewport;  /**< Rectangle de l'écran. */
    FtRenderCamera camera;      /**< Caméra. */
    int object_count;           /**< Nombre d'objets dans objects. */
    int is_world_drawn;         /**< Non nul quand le jeu a fini le décor de la vue (ft_render_mark_world_image). */
    int is_race_view;           /**< Non nul pour une vue de course (élargie en écran large). */
    int background;             /**< Couleur de palette du fond de la vue (le jeu la remplit avant le
                                     décor), ou -1. */
    const FtRenderObject *objects; /**< Objets visibles, dans l'ordre du jeu. */
    FtRenderSceneTables tables; /**< Tables de couleurs du jeu pour cette vue. */
} FtRenderSceneView;

/**
 * @brief Ajoute une vue à l'image en cours (appelé par le jeu avant sa projection).
 * @param viewport Rectangle de l'écran de la vue.
 * @param camera Caméra de la vue.
 * @param tables Tables de couleurs du jeu (FtRenderSceneTables).
 * @return Tableau où le jeu range les objets de la vue (FT_RENDER_SCENE_MAX_OBJECTS places), ou
 *         NULL si l'image a déjà FT_RENDER_SCENE_MAX_VIEWS vues ; ft_render_scene_set_object_count
 *         en donne ensuite le nombre.
 */
FtRenderObject *ft_render_scene_add_view(const FtRenderViewport *viewport, const FtRenderCamera *camera,
                                         const FtRenderSceneTables *tables);

/**
 * @brief Donne le nombre d'objets rangés dans la dernière vue ajoutée.
 * @param object_count Nombre d'objets (borné à FT_RENDER_SCENE_MAX_OBJECTS).
 */
void ft_render_scene_set_object_count(int object_count);

/**
 * @brief Vues de l'image en cours (usage des moteurs).
 * @param view_count Reçoit le nombre de vues.
 * @return Les vues, dans l'ordre où le jeu les a tracées.
 */
const FtRenderSceneView *ft_render_scene_get_views(int *view_count);

/**
 * @brief Marque les vues ajoutées depuis le dernier appel : leur décor est tracé (usage de ft_render).
 * @param background Couleur de palette qui remplit leur fond, ou -1.
 */
void ft_render_scene_mark_world_drawn(int background);

/**
 * @brief Indique que les vues ajoutées ensuite, jusqu'à la fin de l'image, sont des vues de course :
 *        le moteur 3D les élargit en écran large (docs/WIDESCREEN_PLAN.md, étape 2). Les autres
 *        (voiture des menus) restent dans l'image 4:3.
 */
void ft_render_scene_begin_race_views(void);

/**
 * @brief Les vues ajoutées ensuite ne sont plus des vues de course ; l'image reste une image de course
 *        (course de démo des menus : sa vue est élargie, pas celles de l'aperçu des voitures).
 */
void ft_render_scene_end_race_views(void);

/**
 * @brief Vue à laquelle l'interface dessinée maintenant s'accroche : la dernière vue de course (en
 *        course, celle qui vient d'être tracée ; dans les menus, la course de démo, même après les
 *        vues de l'aperçu des voitures), sinon la dernière vue.
 * @return Rang de la vue, ou -1 s'il n'y en a pas.
 */
int ft_render_scene_anchor_view(void);

/**
 * @brief Dit si l'image en cours est une image de course (après ft_render_scene_begin_race_views, jusqu'à la
 *        fin de l'image).
 * @return Non nul dans une image de course.
 */
int ft_render_scene_is_race_frame(void);

/**
 * @brief Circuit chargé, déclaré par le jeu à son choix (docs/GRAPHICS_PLAN.md, étape 7) : le rendu
 *        en tire le soleil de l'éclairage dynamique. Gardé jusqu'au circuit suivant.
 * @param track_index Rang du circuit dans le jeu (0 Moosejaw Falls à 6 Tokyo Bullet).
 */
void ft_render_scene_set_track(int track_index);

/**
 * @brief Circuit chargé.
 * @return Rang du circuit, ou -1 avant le premier.
 */
int ft_render_scene_track(void);

/** Plus grand nombre de voitures dont le rendu connaît le freinage. */
#define FT_RENDER_SCENE_MAX_CARS 16

/**
 * @brief Maillage des lampadaires et éclats du circuit, déclaré par le jeu (docs/GRAPHICS_PLAN.md,
 *        étape 8) : la nuit, chaque objet qui le porte est une source de lumière.
 * @param mesh Maillage (descripteur de l'éclat de lentille), ou NULL.
 */
void ft_render_scene_set_lamp_mesh(const void *mesh);

/**
 * @brief Maillage des lampadaires et éclats.
 * @return Le maillage déclaré, ou NULL.
 */
const void *ft_render_scene_lamp_mesh(void);

/**
 * @brief Voiture de l'image de course en cours, déclarée par le jeu, qu'elle soit vue ou non : ses
 *        phares et feux éclairent la route même hors de l'écran (docs/GRAPHICS_PLAN.md, étape 8).
 *        Les déclarations sont oubliées après chaque image (ft_render_scene_clear).
 * @param car Rang de la voiture (son objet porte l'étiquette 100 + rang).
 * @param body Caisse de la voiture : maillage, position et angles, comme un objet de vue.
 * @param is_braking Non nul si la voiture freine : ses feux stop s'allument.
 * @param is_turbo Non nul pendant son turbo : ses étoiles éclairent derrière elle.
 */
void ft_render_scene_set_car(int car, const FtRenderObject *body, int is_braking, int is_turbo);

/**
 * @brief Voitures conduites par les joueurs du poste pour la course en cours : les premières (joueur n,
 *        voiture n). Gardé jusqu'à la déclaration suivante.
 * @param count Nombre de joueurs du poste.
 */
void ft_render_scene_set_player_car_count(int count);

/**
 * @brief Dit si une voiture est conduite par un joueur du poste (ft_render_scene_set_player_car_count).
 * @param car Rang de la voiture.
 * @return 1 pour une voiture d'un joueur du poste, 0 sinon.
 */
int ft_render_scene_is_player_car(int car);

/**
 * @brief Bascule les phares d'une voiture : allumés de nuit et éteints de jour au départ, chaque appel
 *        les inverse ; ft_render_scene_set_track les remet à l'heure.
 * @param car Rang de la voiture.
 */
void ft_render_scene_toggle_car_headlights(int car);

/**
 * @brief Dit si les phares d'une voiture sont inversés par rapport à l'heure.
 * @param car Rang de la voiture.
 * @return 1 si le joueur les a basculés (allumés de jour, éteints de nuit), 0 sinon.
 */
int ft_render_scene_car_headlights_flipped(int car);

/**
 * @brief Nombre de voitures déclarées pour l'image en cours.
 * @return Plus grand rang déclaré plus un ; 0 sans déclaration (course de démo des menus).
 */
int ft_render_scene_car_count(void);

/**
 * @brief Voiture déclarée pour l'image en cours.
 * @param car Rang de la voiture.
 * @param is_braking Reçoit 1 si elle freine, 0 sinon ; peut être NULL.
 * @param is_turbo Reçoit 1 pendant son turbo, 0 sinon ; peut être NULL.
 * @return Sa caisse, ou NULL si ce rang n'a pas été déclaré.
 */
const FtRenderObject *ft_render_scene_car(int car, int *is_braking, int *is_turbo);

/** Genres des feux dessinés sur une voiture (FtRenderCarLamp). */
typedef enum FtRenderCarLampKind {
    FT_RENDER_CAR_LAMP_HEAD,   /**< Phare : éclaire la route devant. */
    FT_RENDER_CAR_LAMP_TAIL,   /**< Feu arrière, feu stop au freinage : lueur rouge derrière. */
    FT_RENDER_CAR_LAMP_MARKER  /**< Feu de gabarit : brille sans éclairer. */
} FtRenderCarLampKind;

/** Formes des feux dessinés sur une voiture (FtRenderCarLamp). */
typedef enum FtRenderCarLampShape {
    FT_RENDER_CAR_LAMP_ROUND,    /**< Feu rond ou ovale. */
    FT_RENDER_CAR_LAMP_RECTANGLE /**< Feu aux bords droits. */
} FtRenderCarLampShape;

/** Feu dessiné sur la texture d'une voiture, en coordonnées de son maillage chargé (x vers l'avant,
 *  y vers le bas, z vers la droite) ; sa glace est tournée vers l'avant ou l'arrière. */
typedef struct FtRenderCarLamp {
    FtRenderCarLampKind kind;   /**< Genre du feu. */
    float position[3];          /**< Centre du feu dessiné. */
    float size[2];              /**< Largeur (selon z) et hauteur (selon y) du feu dessiné : son halo en
                                     prend la taille. */
    FtRenderCarLampShape shape; /**< Forme du feu dessiné : son halo la reprend. */
} FtRenderCarLamp;

/** Plus grand nombre de maillages de voitures dont les feux sont déclarés. */
#define FT_RENDER_SCENE_MAX_CAR_MODELS 16

/**
 * @brief Oublie les feux déclarés des voitures (avant de déclarer ceux d'une nouvelle course).
 */
void ft_render_scene_clear_car_lamps(void);

/**
 * @brief Feux d'un maillage de voiture, déclarés par le jeu (docs/GRAPHICS_PLAN.md, feux par
 *        véhicule) : ses phares et feux sont posés sur leurs dessins.
 * @param mesh Maillage de la caisse.
 * @param lamps Feux du modèle ; la table doit durer (elle n'est pas copiée).
 * @param count Nombre de feux.
 */
void ft_render_scene_set_car_lamps(const void *mesh, const FtRenderCarLamp *lamps, int count);

/**
 * @brief Feux déclarés d'un maillage de voiture.
 * @param mesh Maillage de la caisse.
 * @param count Reçoit le nombre de feux (0 sans déclaration).
 * @return Ses feux, ou NULL s'ils n'ont pas été déclarés.
 */
const FtRenderCarLamp *ft_render_scene_car_lamps(const void *mesh, int *count);

/**
 * @brief Visualiseur de voitures (outil de mise au point des feux, docs/GRAPHICS_PLAN.md) : avec la
 *        variable d'environnement FT_CAR_VIEWER, la première vue de course ne montre plus qu'une
 *        voiture, à la place de la voiture 0 sur la route, vue par une caméra qui tourne autour d'elle.
 *        « auto » : chaque modèle dont les feux sont déclarés à son tour (288 images, 8 s, chacun : un tour
 *        complet en partant de face),
 *        feux stop une seconde sur deux ; « modèle,angle,hauteur,distance,freinage » : vue fixe (angle
 *        en degrés, 0 de face et 180 de dos ; hauteur en degrés au-dessus de l'horizon ; distance en
 *        longueurs de caisse ; freinage 0 ou 1). Sans la variable, ne fait rien.
 */
void ft_render_scene_apply_car_viewer(void);

/** Plus grand nombre de sprites lumineux (ft_render_scene_set_glowing_mesh). */
#define FT_RENDER_SCENE_MAX_GLOWING_MESHES 256

/**
 * @brief Marque un maillage de sprite du jeu comme lumineux, ou non (docs/GRAPHICS_PLAN.md, étape 8) :
 *        ses faces brillent d'elles-mêmes (étoiles du turbo), ni assombries la nuit ni teintées par la
 *        météo. Le marquage reste jusqu'à ce que le jeu le change.
 * @param mesh Maillage du sprite.
 * @param is_glowing Non nul s'il est lumineux.
 */
void ft_render_scene_set_glowing_mesh(const void *mesh, int is_glowing);

/**
 * @brief Dit si un maillage de sprite est lumineux (ft_render_scene_set_glowing_mesh).
 * @param mesh Maillage.
 * @return 1 s'il est lumineux, 0 sinon.
 */
int ft_render_scene_is_glowing_mesh(const void *mesh);

/** Mélange 3dfx des sprites d'un atlas d'effets (docs/3DFX_PLAN.md ; codes de faces 26 et 27 du 3dfx). */
typedef enum FtRenderSpriteBlend {
    FT_RENDER_SPRITE_BLEND_GAME = 0, /**< Celui du jeu (table de surimpression). */
    FT_RENDER_SPRITE_BLEND_ADD,      /**< Additif : écran + couleur du texel (fumée, étincelles, éclats). */
    FT_RENDER_SPRITE_BLEND_DARKEN    /**< Assombrissant : écran × (1 - intensité du texel) (fumée sombre). */
} FtRenderSpriteBlend;

/** Plus grand nombre d'atlas d'effets déclarés (ft_render_scene_set_sprite_atlas). */
#define FT_RENDER_SCENE_MAX_SPRITE_ATLASES 8

/**
 * @brief Déclare le mélange des sprites qui lisent leur image dans un atlas d'effets du jeu
 *        (docs/3DFX_PLAN.md) : le jeu le pose au chargement d'une course, et la déclaration reste
 *        jusqu'à ce qu'il la change. Un mélange FT_RENDER_SPRITE_BLEND_GAME la retire.
 * @param slot Rang de l'atlas, de 0 à FT_RENDER_SCENE_MAX_SPRITE_ATLASES - 1.
 * @param pixels Premier octet de l'atlas.
 * @param bytes Taille de l'atlas.
 * @param blend Un FtRenderSpriteBlend.
 */
void ft_render_scene_set_sprite_atlas(int slot, const void *pixels, size_t bytes, int blend);

/**
 * @brief Mélange d'un sprite d'après l'adresse de son image (ft_render_scene_set_sprite_atlas).
 * @param pixels Adresse de l'image du sprite.
 * @return Un FtRenderSpriteBlend ; FT_RENDER_SPRITE_BLEND_GAME hors des atlas déclarés.
 */
int ft_render_scene_sprite_blend(const void *pixels);

/** Plus grand nombre de plots lumineux déclarés pour une image. */
#define FT_RENDER_SCENE_MAX_BEACONS 64

/**
 * @brief Plot lumineux de l'image de course en cours, déclaré par le jeu (docs/GRAPHICS_PLAN.md,
 *        étape 8) : il n'éclaire que pendant son éclat (clignotement). Oublié après l'image.
 * @param position Lampe, dans le repère du monde (comme la position d'un objet).
 * @param flash De 0 (lampe seule) à 1 (éclat).
 */
void ft_render_scene_add_beacon(const int position[3], float flash);

/**
 * @brief Nombre de plots lumineux déclarés pour l'image en cours.
 * @return Nombre de plots.
 */
int ft_render_scene_beacon_count(void);

/**
 * @brief Plot lumineux déclaré pour l'image en cours.
 * @param index Rang du plot (moins que ft_render_scene_beacon_count).
 * @param flash Reçoit la force de son éclat, de 0 à 1.
 * @return Sa lampe, dans le repère du monde.
 */
const int *ft_render_scene_beacon(int index, float *flash);

/** Plus grand nombre de faces d'eau déclarées. */
#define FT_RENDER_SCENE_MAX_WATER_FACES 8192

/**
 * @brief Faces d'eau du circuit, déclarées par le jeu (docs/MATERIALS_PLAN.md) : celles dont il fait
 *        glisser la texture à chaque image (rivières, mer, cascades). Remplace la liste précédente.
 * @param faces Adresses des faces dans les maillages du jeu.
 * @param count Nombre de faces (au plus FT_RENDER_SCENE_MAX_WATER_FACES ; le reste est ignoré).
 */
void ft_render_scene_set_water_faces(const void *const *faces, int count);

/** Plus grand nombre de tronçons du circuit déclarés (ft_render_scene_set_track_objects). */
#define FT_RENDER_SCENE_MAX_TRACK_OBJECTS 4096

/**
 * @brief Tronçons du circuit (objets de genre inférieur à 100), déclarés par le jeu une fois posés :
 *        les normales lissées (SURFACES LISSES) et les formes arrondies se calculent sur tout le circuit
 *        d'un coup, les sommets partagés par deux tronçons ont la même normale des deux côtés.
 *        Remplace la liste précédente.
 * @param objects Tronçons : maillage, position et étiquette (angles nuls).
 * @param count Nombre de tronçons (au plus FT_RENDER_SCENE_MAX_TRACK_OBJECTS ; le reste est ignoré).
 */
void ft_render_scene_set_track_objects(const FtRenderObject *objects, int count);

/**
 * @brief Tronçons du circuit déclarés (ft_render_scene_set_track_objects).
 * @param count Reçoit leur nombre.
 * @param generation Reçoit le numéro de la déclaration : il change à chaque déclaration.
 * @return Les tronçons.
 */
const FtRenderObject *ft_render_scene_track_objects(int *count, unsigned int *generation);

/**
 * @brief Numéro de la déclaration des faces d'eau : il change à chaque ft_render_scene_set_water_faces
 *        (les maillages convertis avant sont à reconvertir).
 * @return Numéro de la dernière déclaration.
 */
unsigned int ft_render_scene_water_generation(void);

/**
 * @brief Dit si une face d'un maillage du jeu est de l'eau (ft_render_scene_set_water_faces).
 * @param face Adresse de la face.
 * @return 1 si elle a été déclarée, 0 sinon.
 */
int ft_render_scene_is_water_face(const void *face);

/**
 * @brief Décale les vues ajoutées ensuite (rectangle et centre de projection) : le jeu trace
 * l'aperçu des menus avec une origine déplacée dans l'image.
 * @param x Décalage horizontal en pixels (0 pour revenir à l'origine de l'image).
 * @param y Décalage vertical en pixels.
 */
void ft_render_scene_set_image_offset(int x, int y);

/** Nombre maximal de sprites d'interface par image. */
#define FT_RENDER_SCENE_MAX_SPRITES 1024

/**
 * Bord auquel une partie de l'interface de course est accrochée en écran large
 * (docs/WIDESCREEN_PLAN.md, étape 3) : le jeu la place par rapport aux bords de sa vue dans l'image
 * 4:3 ; la vue élargie la déplace d'autant.
 */
typedef enum FtRenderAnchor {
    FT_RENDER_ANCHOR_NONE = 0,   /**< Hors de l'interface d'une vue : reste à sa place dans l'image 4:3. */
    FT_RENDER_ANCHOR_LEFT = 1,   /**< Bord gauche de la vue. */
    FT_RENDER_ANCHOR_CENTER = 2, /**< Milieu de la vue. */
    FT_RENDER_ANCHOR_RIGHT = 3   /**< Bord droit de la vue. */
} FtRenderAnchor;

/**
 * @brief Accroche des sprites que le jeu copie ensuite dans la dernière vue ajoutée
 *        (FT_RENDER_ANCHOR_NONE à chaque image ; le jeu passe par ft_render_set_interface_anchor,
 *        qui suit aussi les pixels du calque d'interface).
 * @param anchor Un FtRenderAnchor.
 */
void ft_render_scene_set_interface_anchor(int anchor);

/**
 * @brief Décalage horizontal d'une partie accrochée, en pixels de l'image du jeu, dans l'image
 *        élargie de largeur wide_width (image_width au milieu, la même marge de chaque côté).
 * @param view Vue (rang dans ft_render_scene_get_views), ou -1.
 * @param anchor Un FtRenderAnchor.
 * @param image_width Largeur de l'image du jeu.
 * @param wide_width Largeur de l'image élargie (image_width sans écran large).
 * @return La marge de l'image élargie plus le déplacement de la vue élargie à ce bord.
 */
float ft_render_scene_anchor_shift(int view, int anchor, int image_width, int wide_width);

/**
 * Sprite d'interface copié par le jeu après le décor (textes, compteurs, jauges), tracé par le
 * moteur GPU par-dessus la scène en mode 3D. Chaque pixel vaut, comme dans le noyau de copie,
 * table[texel × 256 + pixel à l'écran].
 */
typedef struct FtRenderSceneSprite {
    const unsigned char *page;  /**< Page de texture du jeu (256 × 256, alignée sur 64 Ko), ou NULL pour
                                     une image du pack (image). */
    const unsigned char *table; /**< Table de mélange (64 Ko). */
    int image;                  /**< Sans page : rang de l'image du pack posée, u et v en pixels de son
                                     original de image_width × image_height. */
    float image_width;
    float image_height;
    int color;                  /**< Sans page ni image (image < 0) : rectangle plein de cette couleur de
                                     la palette (barres des curseurs des menus). */
    float x[4];                 /**< Coins dans l'image du jeu, en pixels : haut gauche, haut droit,
                                     bas gauche, bas droit. */
    float y[4];                 /**< Ordonnées des coins. */
    float u[4];                 /**< Colonnes de la page aux coins, en texels. */
    float v[4];                 /**< Lignes de la page aux coins. */
    FtRenderViewport clip;      /**< Rectangle de découpe, bornes comprises. */
    int anchor;                 /**< Accroche en écran large (FtRenderAnchor), mise à l'ajout. */
    int view;                   /**< Vue de l'accroche, ou -1 ; mise à l'ajout. */
} FtRenderSceneSprite;

/**
 * @brief Ajoute un sprite d'interface à l'image en cours (ignoré au-delà de
 *        FT_RENDER_SCENE_MAX_SPRITES).
 * @param sprite Sprite, copié.
 */
void ft_render_scene_add_sprite(const FtRenderSceneSprite *sprite);

/**
 * @brief Sprites d'interface de l'image en cours (usage des moteurs).
 * @param sprite_count Reçoit leur nombre.
 * @return Les sprites, dans l'ordre où le jeu les a copiés.
 */
const FtRenderSceneSprite *ft_render_scene_get_sprites(int *sprite_count);

/** @brief Vide la scène : appelé après chaque présentation d'une image. */
void ft_render_scene_clear(void);

/**
 * @brief Images fluides (docs/SMOOTH_FRAMES_PLAN.md) : garde la scène de l'image qui vient d'être
 *        présentée, point de départ des images tracées avant la suivante (à appeler avant
 *        ft_render_scene_clear).
 */
void ft_render_scene_keep_shown(void);

/**
 * @brief Images fluides : met à la place de la scène en cours, le temps d'un tracé, la scène gardée
 *        (ft_render_scene_keep_shown) avec ses caméras et ses objets mobiles (voitures, roues, objets
 *        mobiles) placés vers ceux de la scène en cours, que le jeu a finie pour son image suivante.
 * @param t Avancée de 0 (scène gardée) à 1 (scène en cours).
 * @return 1 si la scène mélangée est en place (ft_render_scene_end_between la retire), 0 s'il n'y a
 *         rien à tracer : pas de scène gardée d'une course, ou vues différentes entre les deux.
 */
int ft_render_scene_begin_between(double t);

/** @brief Images fluides : remet la scène en cours après le tracé d'une scène mélangée. */
void ft_render_scene_end_between(void);

/**
 * @brief Images fluides de la course de démo des menus : les vues de course de la scène en cours
 *        montrent caméra et objets mobiles entre leurs positions des deux derniers pas (sauts exceptés).
 * @param is_new_step Non nul si la scène en cours est celle d'un nouveau pas.
 * @param t Temps écoulé depuis le dernier pas, en pas du jeu (de 0 à 1).
 */
void ft_render_scene_smooth_race_views(int is_new_step, double t);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_SCENE_H */

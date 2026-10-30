/**
 * @file ft_render_splashes.h
 * @brief Éclaboussures des voitures dans les flaques du rendu 3D (docs/SKY_PLAN.md, étape 5).
 *
 * Origine : aucune ; ajout de la recomp. Une voiture lancée dans une flaque (même contour fixe dans
 * le monde que le tracé 3D, puddle_shape) projette de l'eau : gerbes de côté des roues, traînée vers
 * l'arrière, gouttes qui retombent et rebondissent, et un voile de bruine ; à l'entrée dans l'eau, une
 * couronne. Chaque traversée tire son caractère (force, souffle de côté), et le vent pousse la bruine.
 * Les roues laissent aussi des rides à la surface (FtRenderWake), tracées par le rendu 3D. Simulé ici,
 * sur le processeur, à pas fixe (une image) ; dessiné par les particules du rendu 3D. Sans effet sur
 * la course ni sur le moteur logiciel.
 */
#ifndef FT_RENDER_SPLASHES_H
#define FT_RENDER_SPLASHES_H

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grand nombre de gouttes et de bouffées de bruine en vol. */
#define FT_RENDER_SPLASH_MAX 1600

/** Plus grand nombre de rides en cours sur les flaques, toutes voitures confondues (chaque vue en trace
 *  les plus proches de sa caméra). */
#define FT_RENDER_WAKE_MAX 256

/** Genres d'éclaboussure. */
typedef enum FtRenderSplashKind {
    FT_RENDER_SPLASH_DROP,  /**< Goutte : un trait court le long de sa vitesse. */
    FT_RENDER_SPLASH_MIST,  /**< Bruine : une bouffée floue qui grossit et s'efface. */
    FT_RENDER_SPLASH_SHEET  /**< Nappe : une tache d'eau floue et translucide qui vole et retombe ; ensemble,
                                 elles forment le voile de la gerbe. */
} FtRenderSplashKind;

/** Une éclaboussure en vol, pour le tracé. */
typedef struct FtRenderSplash {
    double position[3]; /**< Position dans le monde (y vers le haut). */
    double velocity[3]; /**< Vitesse, en unités par image. */
    float size;         /**< Gouttes : épaisseur en pixels ; bruine et nappe : rayon en unités du monde. */
    float opacity;      /**< Opacité, de 0 à 1 (s'efface en fin de vie). */
    int kind;           /**< Un FtRenderSplashKind. */
} FtRenderSplash;

/** Ride d'une roue dans une flaque : des ronds qui s'élargissent depuis son point de passage. */
typedef struct FtRenderWake {
    double position[2]; /**< Point de passage dans le monde (x, z). */
    float age;          /**< Âge, en secondes. */
    float strength;     /**< Force de départ, de 0 à 1 (vitesse et profondeur de l'eau). */
} FtRenderWake;

/**
 * @brief Part de flaque d'un point du sol : le contour du tracé 3D (puddle_shape), calculé de même.
 * @param x Position x dans le monde.
 * @param z Position z dans le monde.
 * @return Valeur du contour ; une flaque au-delà de 0,61.
 */
float ft_render_splashes_puddle_shape(double x, double z);

/**
 * @brief Avance les éclaboussures d'une image : fait naître celles des voitures déclarées
 *        (ft_render_scene_car) qui roulent dans une flaque, puis déplace et efface les autres.
 * @param is_wet Non nul quand le sol a ses flaques (pluie ou orage ajoutés, avec les reflets).
 */
void ft_render_splashes_update(int is_wet);

/**
 * @brief Éclaboussures en vol.
 * @param count Reçoit leur nombre.
 * @return Les éclaboussures.
 */
const FtRenderSplash *ft_render_splashes_get(int *count);

/**
 * @brief Rides en cours sur les flaques.
 * @param count Reçoit leur nombre (au plus FT_RENDER_WAKE_MAX).
 * @return Les rides.
 */
const FtRenderWake *ft_render_splashes_wakes(int *count);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_SPLASHES_H */

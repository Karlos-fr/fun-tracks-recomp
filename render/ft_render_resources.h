/**
 * @file ft_render_resources.h
 * @brief Zones de la mémoire du jeu que le rendu peut lire (docs/RECOMP_LAYER_PLAN.md, étape 1).
 *
 * Le jeu déclare chaque zone qu'un moteur de rendu lira (bloc de maillages, pages de texture, table de
 * couleurs, page d'images de l'interface), avec sa taille et son propriétaire, et la libère quand il
 * libère la mémoire. Le rendu ne lit rien d'autre : un pointeur reçu du jeu est d'abord retrouvé dans
 * une zone vivante (ft_render_resource_find). Une zone libérée est oubliée des moteurs
 * (FtRenderEngine.forget_resource), qui rangent leurs copies par numéro de zone.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_RESOURCES_H
#define FT_RENDER_RESOURCES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Sorte de données d'une zone. */
typedef enum FtRenderResourceKind {
    FT_RENDER_RESOURCE_MESHES = 0,        /**< Maillages (fichier MSH chargé, ou maillages réécrits par le jeu). */
    FT_RENDER_RESOURCE_TEXTURE_PAGES = 1, /**< Pages de texture de 256 × 256 octets, la première alignée sur 64 Ko. */
    FT_RENDER_RESOURCE_COLOR_TABLE = 2,   /**< Table de couleurs (lignes de 256 octets). */
    FT_RENDER_RESOURCE_IMAGE_PAGE = 3     /**< Page d'images de l'interface (registre d'images, 64 Ko). */
} FtRenderResourceKind;

/** Propriétaire d'une zone : ses zones sont libérées ensemble. */
typedef enum FtRenderResourceOwner {
    FT_RENDER_OWNER_PERMANENT = 0, /**< Mémoire du programme, jamais libérée. */
    FT_RENDER_OWNER_RACE = 1,      /**< Arène de la course. */
    FT_RENDER_OWNER_DEMO = 2,      /**< Arène de la course de démo des menus. */
    FT_RENDER_OWNER_MENUS = 3,     /**< Ressources des menus. */
    FT_RENDER_OWNER_IMAGES = 4     /**< Registre d'images de l'interface (une zone par page). */
} FtRenderResourceOwner;

/**
 * @brief Déclare une zone que le rendu pourra lire.
 * @param kind Un FtRenderResourceKind.
 * @param base Premier octet de la zone.
 * @param size Taille en octets.
 * @param owner Un FtRenderResourceOwner.
 * @param is_dynamic Non nul si le jeu en réécrit le contenu en cours de route (roues, ombres) : les
 *        moteurs la relisent à chaque image ; sinon, une fois.
 * @return Numéro de la zone (positif), ou -1 si la liste est pleine.
 * @note Une zone déjà déclarée à la même adresse avec la même sorte est remplacée.
 */
int ft_render_resource_declare(int kind, const void *base, size_t size, int owner, int is_dynamic);

/**
 * @brief Libère la zone qui commence à une adresse (page d'images du registre) ; les moteurs oublient
 *        ce qu'ils en avaient tiré.
 * @param base Premier octet de la zone, tel que déclaré ; sans effet si aucune zone n'y commence.
 */
void ft_render_resource_release_at(const void *base);

/**
 * @brief Libère toutes les zones d'un propriétaire, juste avant que le jeu ne libère leur mémoire.
 * @param owner Un FtRenderResourceOwner.
 */
void ft_render_resource_release_owner(int owner);

/**
 * @brief Retrouve la zone vivante d'une sorte qui contient [address, address + size).
 * @param kind Un FtRenderResourceKind.
 * @param address Premier octet lu ; NULL n'est dans aucune zone.
 * @param size Nombre d'octets lus à partir d'address.
 * @param offset Reçoit le décalage d'address dans la zone (peut être NULL).
 * @return Numéro de la zone, ou -1 : adresse non déclarée ou zone libérée (à ne pas lire).
 */
int ft_render_resource_find(int kind, const void *address, size_t size, size_t *offset);

/**
 * @brief Retrouve une zone vivante d'une sorte d'après le mot de 32 bits qui la désigne dans les
 *        données d'origine (une face de maillage ne garde que 32 bits d'adresse ; en 64 bits, ils ne
 *        suffisent plus à la lire).
 * @param kind Un FtRenderResourceKind.
 * @param word Les 32 bits bas du début de la zone.
 * @return Le début de la première zone de cette sorte dont l'adresse a ces 32 bits bas, ou NULL.
 */
const unsigned char *ft_render_resource_from_word(int kind, uint32_t word);

/**
 * @brief Début d'une zone vivante.
 * @param resource Numéro de zone (ft_render_resource_declare ou ft_render_resource_find).
 * @return Premier octet de la zone, ou NULL si le numéro ne désigne pas une zone vivante.
 */
const unsigned char *ft_render_resource_base(int resource);

/**
 * @brief Taille d'une zone vivante.
 * @param resource Numéro de zone.
 * @return Taille en octets, ou 0 si le numéro ne désigne pas une zone vivante.
 */
size_t ft_render_resource_size(int resource);

/**
 * @brief Dit si le jeu réécrit le contenu d'une zone en cours de route.
 * @param resource Numéro de zone.
 * @return Non nul pour une zone vivante déclarée dynamique, 0 sinon.
 */
int ft_render_resource_is_dynamic(int resource);

/**
 * @brief Écoute des libérations, pour le moteur de rendu actif.
 * @param listener Appelée avec le numéro de chaque zone libérée, avant que le numéro ne puisse
 *        resservir ; NULL : personne n'écoute.
 */
void ft_render_resource_set_release_listener(void (*listener)(int resource));

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_RESOURCES_H */

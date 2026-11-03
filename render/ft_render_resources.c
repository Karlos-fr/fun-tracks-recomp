/**
 * @file ft_render_resources.c
 * @brief Zones de la mémoire du jeu que le rendu peut lire (voir ft_render_resources.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/RECOMP_LAYER_PLAN.md, étape 1).
 */
#include "render/ft_render_resources.h"

#include <stdint.h>


/** Nombre maximal de zones vivantes (une course en déclare une dizaine, le registre une par page). */
#define MAX_RESOURCES 1024

/** Une zone déclarée. */
typedef struct FtRenderResource {
    const unsigned char *base; /* NULL : place libre. */
    size_t size;
    int kind;
    int owner;
    int is_dynamic;
} FtRenderResource;

static FtRenderResource s_resources[MAX_RESOURCES];
/** Places utilisées en tête de s_resources (les libres au milieu sont reprises d'abord). */
static int s_resource_count;
/** Écoute des libérations (ft_render_resource_set_release_listener), ou NULL. */
static void (*s_release_listener)(int resource);

/**
 * @brief Libère une place : l'écoute oublie ce qu'elle en avait tiré, puis la place redevient libre.
 * @param resource Numéro de la place, de 0 à s_resource_count - 1.
 */
static void release_slot(int resource)
{
    if (s_release_listener != NULL) {
        s_release_listener(resource);
    }
    s_resources[resource].base = NULL;
    while (s_resource_count > 0 && s_resources[s_resource_count - 1].base == NULL) {
        --s_resource_count;
    }
}

/** @brief Déclare une zone (voir ft_render_resources.h). */
int ft_render_resource_declare(int kind, const void *base, size_t size, int owner, int is_dynamic)
{
    int index;
    int free_slot = -1;

    if (base == NULL || size == 0) {
        return -1;
    }
    /* Une zone déjà déclarée là est remplacée : d'abord libérée, puis une place est choisie. */
    for (index = 0; index < s_resource_count; ++index) {
        if (s_resources[index].base == (const unsigned char *)base && s_resources[index].kind == kind) {
            release_slot(index);
        }
    }
    for (index = 0; index < s_resource_count; ++index) {
        if (s_resources[index].base == NULL) {
            free_slot = index;
            break;
        }
    }
    if (free_slot < 0) {
        if (s_resource_count == MAX_RESOURCES) {
            return -1;
        }
        free_slot = s_resource_count++;
    }
    s_resources[free_slot].base = (const unsigned char *)base;
    s_resources[free_slot].size = size;
    s_resources[free_slot].kind = kind;
    s_resources[free_slot].owner = owner;
    s_resources[free_slot].is_dynamic = is_dynamic != 0;
    return free_slot;
}

/** @brief Libère la zone qui commence à base (voir ft_render_resources.h). */
void ft_render_resource_release_at(const void *base)
{
    int index;

    for (index = 0; index < s_resource_count; ++index) {
        if (s_resources[index].base == (const unsigned char *)base) {
            release_slot(index);
            return;
        }
    }
}

/** @brief Libère les zones d'un propriétaire (voir ft_render_resources.h). */
void ft_render_resource_release_owner(int owner)
{
    int index;

    for (index = s_resource_count - 1; index >= 0; --index) {
        if (s_resources[index].base != NULL && s_resources[index].owner == owner) {
            release_slot(index);
        }
    }
}

/** @brief Retrouve la zone vivante qui contient une plage (voir ft_render_resources.h). */
int ft_render_resource_find(int kind, const void *address, size_t size, size_t *offset)
{
    uintptr_t start = (uintptr_t)address;
    int index;

    if (address == NULL) {
        return -1;
    }
    for (index = 0; index < s_resource_count; ++index) {
        const FtRenderResource *resource = &s_resources[index];
        uintptr_t base = (uintptr_t)resource->base;

        if (resource->base != NULL && resource->kind == kind && start >= base &&
            start - base <= resource->size && size <= resource->size - (start - base)) {
            if (offset != NULL) {
                *offset = (size_t)(start - base);
            }
            return index;
        }
    }
    return -1;
}

/** @brief Zone vivante désignée par un mot de 32 bits (voir ft_render_resources.h). */
const unsigned char *ft_render_resource_from_word(int kind, uint32_t word)
{
    int index;

    for (index = 0; index < s_resource_count; ++index) {
        const FtRenderResource *resource = &s_resources[index];

        if (resource->base != NULL && resource->kind == kind && (uint32_t)(uintptr_t)resource->base == word) {
            return resource->base;
        }
    }
    return NULL;
}

/** @brief Début d'une zone vivante (voir ft_render_resources.h). */
const unsigned char *ft_render_resource_base(int resource)
{
    return resource >= 0 && resource < s_resource_count ? s_resources[resource].base : NULL;
}

/** @brief Taille d'une zone vivante (voir ft_render_resources.h). */
size_t ft_render_resource_size(int resource)
{
    return ft_render_resource_base(resource) != NULL ? s_resources[resource].size : 0;
}

/** @brief Non nul si le jeu réécrit la zone (voir ft_render_resources.h). */
int ft_render_resource_is_dynamic(int resource)
{
    return ft_render_resource_base(resource) != NULL && s_resources[resource].is_dynamic;
}

/** @brief Écoute des libérations (voir ft_render_resources.h). */
void ft_render_resource_set_release_listener(void (*listener)(int resource))
{
    s_release_listener = listener;
}

/**
 * @file sprite_descriptor.h
 * @brief Description d'une image donnée au rendu logiciel pour en faire une ressource.
 */
#ifndef FT_SPRITE_DESCRIPTOR_H
#define FT_SPRITE_DESCRIPTOR_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push, 1)
typedef struct FtSpriteDescriptor {
    uint32_t reserved_00;  /* Jamais lu par le moteur. */
    int32_t width;         /* Largeur en pixels. */
    int32_t height;        /* Hauteur en pixels. */
    uint32_t reserved_0c;  /* Recopié par le moteur ; le jeu ne l'écrit jamais. */
    const uint8_t *pixels; /* Premier pixel de l'image source (8 bits par pixel). */
    int32_t pitch;         /* Octets d'une ligne de l'image source. */
    int32_t origin_x;      /* Point d'origine, en 1/256 de pixel (la moitié de la largeur fois 256 : centré). */
    int32_t origin_y;
} FtSpriteDescriptor;
#pragma pack(pop)

#if UINTPTR_MAX == 0xFFFFFFFFu
typedef char FtSpriteDescriptor_size_must_be_32[(sizeof(FtSpriteDescriptor) == 32) ? 1 : -1];
#endif

/* Image prête à tracer, rendue par ft_render_manage_software_resource_handle (définie par le rendu
 * logiciel, engine/renderer/software_renderer_resource.h). */
typedef struct FtSoftwareRendererResourceHandle FtSoftwareRendererResourceHandle;

#ifdef __cplusplus
}
#endif

#endif /* FT_SPRITE_DESCRIPTOR_H */

#ifndef FUNTRACKS_GRAPHICS_H
#define FUNTRACKS_GRAPHICS_H

#include "game/base_types.h"


/** Réserve d'une surface DirectDraw (champ pool de FtGraphicsSurfaceRecord). */
typedef enum FtGraphicsSurfacePool {
    FT_GRAPHICS_SURFACE_POOL_PRIMARY = 0,       /**< La surface primaire (l'écran). */
    FT_GRAPHICS_SURFACE_POOL_BACK_BUFFER = 1,   /**< Tampon arrière d'une chaîne de bascule. */
    FT_GRAPHICS_SURFACE_POOL_OFFSCREEN = 2      /**< Surface hors écran. */
} FtGraphicsSurfacePool;

/** Une surface DirectDraw suivie par le moteur, enregistrement d'origine de 48 octets. */
typedef struct FtGraphicsSurfaceRecord {
    int32_t active;                 /**< 1 si la surface existe. */
    int32_t restore_pending;        /**< 1 après création ou restauration (contenu à redessiner). */
    int32_t locked;                 /**< 1 pendant un Lock. */
    int32_t lock_mode;              /**< 0 libre, 1 lecture, 2 lecture-écriture, 3 écriture. */
    uint8_t *lock_address;          /**< Pixels rendus par Lock en mode 1 ou 2, sinon 0. */
    uint8_t *pixels;                /**< Pixels accessibles en écriture (mode 2 ou 3), sinon 0. */
    int32_t pitch_bytes;            /**< lPitch rendu par Lock : octets d'une ligne. */
    int32_t width;                  /**< Largeur en pixels. */
    int32_t height;                 /**< Hauteur en pixels. */
    int32_t color_depth;            /**< Bits par pixel. */
    uint32_t pool;                  /**< FtGraphicsSurfacePool. */
    void *surface;                  /**< +0x2C : IDirectDrawSurface. */
} FtGraphicsSurfaceRecord;

/** Nombre maximal de tampons arrière et de surfaces hors écran. */
#define FT_GRAPHICS_MAX_BACK_BUFFERS 5
#define FT_GRAPHICS_MAX_OFFSCREEN_SURFACES 20

/**
 * Toutes les surfaces du moteur, un seul bloc à l'origine : les boucles passent d'une réserve à
 * la suivante (adresses 0x0050E688, 0x0050E778 et 0x0050E7A8).
 */
typedef struct FtGraphicsSurfaceRecords {
    FtGraphicsSurfaceRecord back_buffers[FT_GRAPHICS_MAX_BACK_BUFFERS];
    FtGraphicsSurfaceRecord primary;
    FtGraphicsSurfaceRecord offscreen[FT_GRAPHICS_MAX_OFFSCREEN_SURFACES];
} FtGraphicsSurfaceRecords;

typedef char FtGraphicsSurfaceRecordSizeCheck[sizeof(FtGraphicsSurfaceRecord) == 48 ? 1 : -1];
typedef char FtGraphicsSurfaceRecordsSizeCheck[sizeof(FtGraphicsSurfaceRecords) == 1248 ? 1 : -1];

/** Surfaces DirectDraw du moteur. Origine : 0x0050E688. */
extern FtGraphicsSurfaceRecords g_graphics_surface_records;

#endif /* FUNTRACKS_GRAPHICS_H */

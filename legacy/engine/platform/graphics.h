#ifndef FUNTRACKS_GRAPHICS_H
#define FUNTRACKS_GRAPHICS_H

#include "base_types.h"

/*
 * 0x0045B7C0 writes 14 consecutive 32-bit callback addresses from
 * 0x0050EB68 through 0x0050EB9C.
 */
typedef struct FtGraphicsBackendDispatch14 {
    FtCodePtr32 slot_00;             /* +0x00 / 0x50EB68 -> 0x0045B860 */
    FtCodePtr32 initialize;           /* +0x04 / 0x50EB6C -> 0x0045B870 */
    FtCodePtr32 slot_08;              /* +0x08 / 0x50EB70 -> 0x0045BEA0 */
    FtCodePtr32 slot_0c;              /* +0x0C / 0x50EB74 -> 0x0045C190 */
    FtCodePtr32 slot_10;              /* +0x10 / 0x50EB78 -> 0x0045C280 */
    FtCodePtr32 slot_14;              /* +0x14 / 0x50EB7C -> 0x0045C290 */
    FtCodePtr32 slot_18;              /* +0x18 / 0x50EB80 -> 0x0045C300 */
    FtCodePtr32 slot_1c;              /* +0x1C / 0x50EB84 -> 0x0045C500 */
    FtCodePtr32 slot_20;              /* +0x20 / 0x50EB88 -> 0x0045C5E0 */
    FtCodePtr32 slot_24;              /* +0x24 / 0x50EB8C -> 0x0045C650 */
    FtCodePtr32 slot_28;              /* +0x28 / 0x50EB90 -> 0x0045C660 */
    FtCodePtr32 slot_2c;              /* +0x2C / 0x50EB94 -> 0x0045C7B0 */
    FtCodePtr32 palette_or_upload;    /* +0x30 / 0x50EB98 -> 0x0045C800 */
    FtCodePtr32 restore_surfaces;     /* +0x34 / 0x50EB9C -> 0x0045C860 */
} FtGraphicsBackendDispatch14;

/*
 * Extended renderer dispatch region. 0x00456F90 proves the immediate targets
 * for slots 00..20 and 34..4C. Slots 24..30 are read by wrappers but their
 * writer is not yet present in the recovered registration routine, so they
 * intentionally remain offset-named.
 */
typedef struct FtSoftwareRendererDispatch20 {
    FtCodePtr32 post_initialize;      /* +0x00 / A0 -> 0x00457050 */
    FtCodePtr32 slot_04;              /* +0x04 / A4 -> 0x00457060 */
    FtCodePtr32 slot_08;              /* +0x08 / A8 -> 0x00457070 */
    FtCodePtr32 slot_0c;              /* +0x0C / AC -> 0x00457080 */
    FtCodePtr32 configure_target;     /* +0x10 / B0 -> 0x00457090 */
    FtCodePtr32 slot_14;              /* +0x14 / B4 -> 0x00457150 */
    FtCodePtr32 slot_18;              /* +0x18 / B8 -> 0x00457380 */
    FtCodePtr32 slot_1c;              /* +0x1C / BC -> 0x004572E0 */
    FtCodePtr32 slot_20;              /* +0x20 / C0 -> 0x0045C960 */
    FtCodePtr32 slot_24;              /* +0x24 / C4 writer unresolved */
    FtCodePtr32 slot_28;              /* +0x28 / C8 writer unresolved */
    FtCodePtr32 slot_2c;              /* +0x2C / CC writer unresolved */
    FtCodePtr32 slot_30;              /* +0x30 / D0 writer unresolved */
    FtCodePtr32 slot_34;              /* +0x34 / D4 -> 0x0045CA50 */
    FtCodePtr32 slot_38;              /* +0x38 / D8 -> 0x00461490 */
    FtCodePtr32 slot_3c;              /* +0x3C / DC -> 0x0045CA70 */
    FtCodePtr32 slot_40;              /* +0x40 / E0 -> 0x0045CA90 */
    FtCodePtr32 slot_44;              /* +0x44 / E4 -> 0x00461BB0 */
    FtCodePtr32 slot_48;              /* +0x48 / E8 -> 0x004572A0 */
    FtCodePtr32 slot_4c;              /* +0x4C / EC -> 0x00457240 */
} FtSoftwareRendererDispatch20;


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
    FtAddress32 lock_address;       /**< Pixels rendus par Lock en mode 1 ou 2, sinon 0. */
    FtAddress32 pixels;             /**< Pixels accessibles en écriture (mode 2 ou 3), sinon 0. */
    int32_t pitch_bytes;            /**< lPitch rendu par Lock : octets d'une ligne. */
    int32_t width;                  /**< Largeur en pixels. */
    int32_t height;                 /**< Hauteur en pixels. */
    int32_t color_depth;            /**< Bits par pixel. */
    uint32_t pool;                  /**< FtGraphicsSurfacePool. */
    FtAddress32 surface;            /**< +0x2C : IDirectDrawSurface. */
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

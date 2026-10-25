#ifndef FUNTRACKS_GRAPHICS_H
#define FUNTRACKS_GRAPHICS_H

#include "base_types.h"

/* Proven absolute dispatch slots used by the original x86 binary. */
enum {
    FT_GFX_SLOT_REGISTER_BASE      = 0x0050EB68u,
    FT_GFX_SLOT_INITIALIZE         = 0x0050EB6Cu,
    FT_GFX_SLOT_PALETTE_OR_UPLOAD = 0x0050EB98u,
    FT_GFX_SLOT_RESTORE_SURFACES  = 0x0050EB9Cu,

    /* Extended renderer dispatch region beginning immediately after DirectDraw. */
    FT_SWRENDER_SLOT_BASE          = 0x0050EBA0u,
    FT_SWRENDER_SLOT_POST_INIT     = 0x0050EBA0u,
    FT_SWRENDER_SLOT_04            = 0x0050EBA4u,
    FT_SWRENDER_SLOT_08            = 0x0050EBA8u,
    FT_SWRENDER_SLOT_0C            = 0x0050EBACu,
    FT_SWRENDER_SLOT_CONFIG_TARGET = 0x0050EBB0u,
    FT_SWRENDER_SLOT_14            = 0x0050EBB4u,
    FT_SWRENDER_SLOT_18            = 0x0050EBB8u,
    FT_SWRENDER_SLOT_1C            = 0x0050EBBCu,
    FT_SWRENDER_SLOT_20            = 0x0050EBC0u,
    FT_SWRENDER_SLOT_24            = 0x0050EBC4u,
    FT_SWRENDER_SLOT_28            = 0x0050EBC8u,
    FT_SWRENDER_SLOT_2C            = 0x0050EBCCu,
    FT_SWRENDER_SLOT_30            = 0x0050EBD0u,
    FT_SWRENDER_SLOT_34            = 0x0050EBD4u,
    FT_SWRENDER_SLOT_38            = 0x0050EBD8u,
    FT_SWRENDER_SLOT_3C            = 0x0050EBDCu,
    FT_SWRENDER_SLOT_40            = 0x0050EBE0u,
    FT_SWRENDER_SLOT_44            = 0x0050EBE4u,
    FT_SWRENDER_SLOT_48            = 0x0050EBE8u,
    FT_SWRENDER_SLOT_4C            = 0x0050EBECu,

    /* Compatibility name retained for the initial backend reconstruction. */
    FT_GFX_SLOT_POST_INITIALIZE    = FT_SWRENDER_SLOT_POST_INIT
};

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


#endif /* FUNTRACKS_GRAPHICS_H */

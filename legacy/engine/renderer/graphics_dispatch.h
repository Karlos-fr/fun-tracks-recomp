#ifndef FUNTRACKS_GRAPHICS_DISPATCH_H
#define FUNTRACKS_GRAPHICS_DISPATCH_H
/*
 * Graphics backend and software renderer dispatch wrappers.
 *
 * Probable original compilation unit: 0x00456B70-0x00456F8F
 * Compiler profile: MSVC 4.2 /O2
 */
#include "platform/graphics.h"

typedef long (*FtFn1)(unsigned long);
typedef long (*FtFn2)(unsigned long, unsigned long);
typedef long (*FtFn3)(unsigned long, unsigned long, unsigned long);
typedef long (*FtFn4)(unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtFn5)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtFn8)(
    unsigned long, unsigned long, unsigned long, unsigned long,
    unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtFn9)(
    unsigned long, unsigned long, unsigned long, unsigned long, unsigned long,
    unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtNoArgInt32Fn)(void);
typedef int (*FtNoArgIntFn)(void);
typedef long (*FtConfigureTargetFn)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);

typedef struct FtDirectDrawSurfaceRecord {
    unsigned long fields[12];
} FtDirectDrawSurfaceRecord;


extern int ft_platform_register_direct_draw_backend_callbacks(void);
extern int ft_render_register_software_renderer_callbacks(void);
extern FtFn4 g_graphics_backend_slot00_by_offset;
extern FtNoArgInt32Fn g_graphics_backend_slot08_by_offset;
extern FtFn5 g_graphics_backend_slot10_by_offset;
extern FtFn8 g_graphics_backend_dispatch14;
extern FtFn9 g_graphics_backend_slot18_by_offset;
extern FtFn1 g_graphics_backend_slot1c_by_offset;
extern FtFn1 g_graphics_backend_slot20_by_offset;
extern FtFn2 g_graphics_backend_slot28_by_offset;
extern FtFn1 g_graphics_backend_slot2c_by_offset;
extern FtFn1 g_graphics_backend_palette_or_upload;
extern FtNoArgIntFn g_graphics_backend_initialize;
extern FtNoArgIntFn g_graphics_backend_slot0c_by_offset;
extern FtNoArgIntFn g_graphics_backend_restore_surfaces;
extern FtNoArgIntFn g_software_renderer_post_initialize;
extern FtNoArgIntFn g_software_renderer_slot04_by_offset;
extern FtNoArgInt32Fn g_software_renderer_slot08_by_offset;
extern FtFn1 g_software_renderer_slot0c_by_offset;
extern FtConfigureTargetFn g_software_renderer_configure_target;
extern FtFn4 g_software_renderer_set_viewport;
extern FtFn1 g_software_renderer_slot18_by_offset;
extern FtFn3 g_software_renderer_slot1c_by_offset;
extern FtFn2 g_software_renderer_slot20_by_offset;
extern FtFn2 g_software_renderer_slot24_by_offset;
extern FtFn1 g_software_renderer_slot28_by_offset;
extern FtFn2 g_software_renderer_slot2c_by_offset;
extern FtFn1 g_software_renderer_slot30_by_offset;
extern FtFn2 g_software_renderer_slot34_by_offset;
extern FtFn2 g_software_renderer_slot38_by_offset;
extern FtFn1 g_software_renderer_slot3c_by_offset;
extern FtFn2 g_software_renderer_slot40_by_offset;
extern FtFn1 g_software_renderer_slot44_by_offset;
extern FtFn1 g_software_renderer_apply_config;
extern FtFn1 g_software_renderer_get_config;

/* The three record pools are one datum owned by this unit (the loops run
 * from one pool into the next):
 * 5 first records (0x0050E688), the primary record (0x0050E778) and
 * 20 second records (0x0050E7A8..0x0050EB68). */
#define FT_DIRECTDRAW_FIRST_RECORDS \
    ((FtDirectDrawSurfaceRecord *)g_FtGraphicsSurfaceStateByOffset50E688)
#define FT_DIRECTDRAW_PRIMARY_RECORD \
    ((FtDirectDrawSurfaceRecord *)(g_FtGraphicsSurfaceStateByOffset50E688 + 240))
#define FT_DIRECTDRAW_SECOND_RECORDS \
    ((FtDirectDrawSurfaceRecord *)(g_FtGraphicsSurfaceStateByOffset50E688 + 288))
#define FT_DIRECTDRAW_SECOND_RECORDS_END \
    ((FtDirectDrawSurfaceRecord *)((g_FtGraphicsSurfaceStateByOffset50E688 + 288) + 960))

extern unsigned char g_FtGraphicsSurfaceStateByOffset50E688[1248];

static __inline void InitializeDirectDrawSurfaceRecord(
    FtDirectDrawSurfaceRecord *record,
    unsigned long field_28)
{
    record->fields[0] = 0;
    record->fields[1] = 0;
    record->fields[2] = 0;
    record->fields[3] = 0;
    record->fields[4] = 0;
    record->fields[5] = 0;
    record->fields[6] = 0;
    record->fields[7] = 0;
    record->fields[8] = 0;
    record->fields[9] = 0;
    record->fields[10] = field_28;
    record->fields[11] = 0;
}


long ft_render_initialize_direct_draw_surface_record_pools(void);
int ft_render_configure_graphics_backend(int backend);
long ft_render_graphics_backend_dispatch00(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);
long ft_render_graphics_backend_dispatch14(
    unsigned long a0,
    unsigned long a1,
    unsigned long a2,
    unsigned long a3,
    unsigned long a4,
    unsigned long a5,
    unsigned long a6,
    unsigned long a7);
long ft_render_graphics_backend_dispatch18(
    unsigned long a0,
    unsigned long a1,
    unsigned long a2,
    unsigned long a3,
    unsigned long a4,
    unsigned long a5,
    unsigned long a6,
    unsigned long a7,
    unsigned long a8);
long ft_render_graphics_backend_dispatch1c(unsigned long a0);
int ft_render_initialize_graphics_backend(void);
long ft_render_graphics_backend_dispatch08(void);
int ft_render_shutdown_graphics_backend(void);
long ft_render_graphics_backend_dispatch28(unsigned long a0, unsigned long a1);
long ft_render_graphics_backend_dispatch2c(unsigned long a0);
long ft_render_graphics_backend_dispatch30(unsigned long a0);
int ft_render_restore_graphics_surfaces(void);
long ft_render_graphics_backend_dispatch10(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3, unsigned long a4);
long ft_render_graphics_backend_dispatch20(unsigned long a0);
long ft_render_software_renderer_dispatch08(void);
long ft_render_software_renderer_dispatch0c(unsigned long a0);
long ft_render_configure_software_render_target(
    unsigned long target,
    unsigned long width,
    unsigned long height,
    unsigned long parameter4,
    unsigned long parameter5);
long ft_render_software_renderer_dispatch14(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);
long ft_render_software_renderer_dispatch18(unsigned long a0);
long ft_render_software_renderer_dispatch1c(
    unsigned long a0, unsigned long a1, unsigned long a2);
long ft_render_software_renderer_dispatch20(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch24(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch28(unsigned long a0);
long ft_render_software_renderer_dispatch2c(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch30(unsigned long a0);
long ft_render_software_renderer_dispatch38(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch34(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch3c(unsigned long a0);
long ft_render_software_renderer_dispatch40(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch44(unsigned long a0);
long ft_render_software_renderer_get_config_dispatch(unsigned long a0);
long ft_render_software_renderer_apply_config_dispatch(unsigned long a0);

extern int32_t g_graphics_width;
extern int32_t g_graphics_height;
extern int32_t g_graphics_color_depth;
extern int32_t g_FtGraphicsOptionByOffset4BA6E4;
extern long g_FtFramePresentationModeByOffset4949A4;
extern unsigned char g_FtGraphicsSurfaceStateByOffset50E688[1248];
#endif

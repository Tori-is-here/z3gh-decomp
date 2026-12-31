#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Motion {
    u8 unknown_00[0x20];
    s32 unknown_20, kind;
    u8 unknown_28[8];
    s32 unknown_30;
    u8 unknown_34[0x1C];
} Motion;

typedef struct Camera {
    u8 unknown_000[0xB0];
    f32 current[0x10], normal[0x10];
    f32 rate, unknown_134;
    s32 unknown_138;
    f32 clock;
    s32 unknown_140;
    u8 unknown_144[8];
    s32 unknown_14C;
    u8 unknown_150[0x10];
    Motion motion;
    f32 offset[4];
} Camera;

typedef struct RenderData {
    u8 unknown_0000[0xA0];
    Camera camera;
    f32 *selected, *shown;
    u8 unknown_0268[0x86C4];
    s32 is_halted;
    f32 speed;
} RenderData;

extern RenderData *g_render_data_base;
extern void (*D_0041F800[])(void);
extern void fill_default_view_projection_parameters(void *);
extern void func_001A9D10(void);
extern void initialize_view_transform_parameters(void *);
extern void *memset(void *, s32, u32);

static inline void initialize_camera(RenderData *render)
{
    Camera *camera = &render->camera;

    fill_default_view_projection_parameters(render);
    initialize_view_transform_parameters(camera->normal);
    initialize_view_transform_parameters(camera->current);
    camera->rate = 1.0f;
    camera->unknown_134 = 0.0f;
    camera->unknown_138 = 0;
    camera->clock = 0.0f;
    camera->unknown_140 = 0;
    camera->unknown_14C = 0;
    render->selected = camera->normal;
    memset(&camera->motion, 0, sizeof(Motion));
    camera->motion.unknown_20 = 0;
    camera->motion.kind = 0;
    camera->motion.unknown_30 = 0;
}

static inline s32 *get_kind(Camera *camera)
{
    return &camera->motion.kind;
}

static inline void move_camera(RenderData *render)
{
    Camera *camera = &render->camera;

    if (render->is_halted)
        return;
    D_0041F800[*get_kind(camera)]();
    camera->clock += camera->rate * render->speed;
}

static inline void update_camera(RenderData *render)
{
    Camera *camera = &render->camera;

    func_001A9D10();
    if (render->selected == camera->current)
        move_camera(g_render_data_base);
    render->shown = render->selected;
    if (render->is_halted == 0 ? 1 : 0)
        vu_clear(camera->offset);
}

void func_001AA260(void)
{
    initialize_camera(g_render_data_base);
    update_camera(g_render_data_base);
}

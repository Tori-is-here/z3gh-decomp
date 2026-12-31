#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Header {
    s32 count, mode;
    f32 width, height;
} Header;

typedef struct Panel {
    u8 unknown_00[4];
    s32 action;
    u8 unknown_08[0x14];
    f32 time;
    f32 held;
} Panel;

typedef struct Task {
    u8 unknown_00[0x30];
    Panel *panel;
} Task;

typedef struct Runtime {
    u8 unknown_0000[0x10B0];
    s32 flags;
} Runtime;

typedef struct Render {
    u8 unknown_0000[0x89B5];
    s8 mode;
} Render;

extern Runtime *D_00427A04;
extern Render *g_render_data_base;
extern Header D_004085B0;
extern s32 D_00541880[];
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern void func_0021FC80(f32, f32, s32);
extern void func_00223630(Panel *);
extern void func_00228C70(Panel *);
extern void func_002D8210(void);

static inline void draw_shade(f32 alpha)
{
    Vector4 color = {0.0f, 0.0f, 0.0f, 0.4f};

    if (alpha < 0.0f)
        alpha = 0.0f;
    if (!(alpha <= 1.0f))
        alpha = 1.0f;
    color.v[3] *= alpha;
    emit_tiled_quad_packet(0.0f, 0x902, &color, -1, 0x44, 0);
}

void func_00223170(Task *task)
{
    Runtime *runtime = D_00427A04;
    Header *header = &D_004085B0;
    Panel *panel = task->panel;
    f32 width;
    f32 height;
    f32 scale;

    if (g_render_data_base->mode == 1)
        func_002D8210();
    if (D_00541880[0] == 0) {
        if (!(panel->held < 18000.0f))
            draw_shade((panel->held - 18000.0f) / 8.0f);
        return;
    }
    width = header->width;
    height = 340.0f;
    switch (panel->action) {
    case 1:
        if (!(runtime->flags & 2))
            draw_shade(1.0f);
        func_0021FC80(width, height, 0);
        func_00223630(panel);
        if (runtime->flags & 2) {
            draw_shade(1.0f);
            func_00228C70(panel);
        }
        break;
    default:
        if (panel->action == 0)
            scale = panel->time / 8.0f;
        else
            scale = (8.0f - panel->time) / 8.0f;
        if (!(runtime->flags & 2))
            draw_shade(scale);
        width *= scale;
        height *= scale;
        func_0021FC80(width, height, 0);
        break;
    }
    if (!(panel->held < 18000.0f))
        draw_shade((panel->held - 18000.0f) / 8.0f);
}

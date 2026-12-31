#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Header {
    s32 count, mode;
    f32 width, height;
} Header;

typedef struct Panel {
    u8 unknown_00[4];
    s32 action;
    s16 kind;
    u8 unknown_0A[0x12];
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
extern s32 D_00541880[], D_00541888[];
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern void func_0021FC80(f32, f32, s32);
extern void func_002202D0(Panel *);
extern void func_00222550(Panel *);
extern void func_00223630(Panel *);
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

void func_00222DB0(Task *task)
{
    Runtime *runtime = D_00427A04;
    Panel *panel = task->panel;
    f32 width = D_004085B0.width;

    if (g_render_data_base->mode == 1)
        func_002D8210();
    if (D_00541880[0] == 0 || D_00541888[0] != 0) {
        if (!(panel->held < 18000.0f))
            draw_shade((panel->held - 18000.0f) / 8.0f);
        return;
    }
    if (panel->kind == 9 || panel->kind == 10) {
        func_0021FC80(width, 340.0f, 0);
        func_00223630(panel);
        if (!(runtime->flags & 2))
            draw_shade(1.0f);
        func_002202D0(panel);
    }
    if (panel->kind == 8) {
        if (!(runtime->flags & 2))
            draw_shade(1.0f);
        func_00222550(panel);
    }
    if (!(panel->held < 18000.0f))
        draw_shade((panel->held - 18000.0f) / 8.0f);
}

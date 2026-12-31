#include "m2c_prelude.h"
#include "vector4.h"

typedef struct RankHeader {
    s32 count, mode;
    f32 width, extent;
} RankHeader;

typedef struct Panel {
    s32 unknown_00;
    s32 state;
    u8 unknown_08[0x14];
    f32 progress;
    f32 time;
} Panel;

typedef struct Globals {
    u8 unknown_0000[0x1070];
    s16 page;
    u8 unknown_1072[0x3E];
    s32 flags;
    u8 unknown_10B4[0xE];
    s16 profile;
    s16 unknown_10C4, bank;
} Globals;

extern Globals *D_00427A04;
extern u8 *g_render_data_base;
extern const RankHeader D_00408570[];
extern const RankHeader *D_00427A18[2];

extern struct {
    s32 unknown_00, unknown_04, unknown_08, unknown_0C;
} D_00541880;

extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern void func_0021FC80(s32, f32, f32);
extern void func_002259D0(Panel *);
extern void func_00228C70(Panel *);
extern void func_002D8210(void);
extern void set_render_dispatch_mode(s32);

static inline const RankHeader *find_rank_header(Globals *globals)
{
    return globals->profile == -1 && !globals->bank ? D_00408570 : &D_00427A18[globals->bank][globals->page];
}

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

typedef struct PanelTask {
    u8 unknown_00[0x30];
    Panel *panel;
} PanelTask;

void func_00225410(PanelTask *task)
{
    Panel *panel = task->panel;
    Globals *globals = D_00427A04;
    const RankHeader *header = find_rank_header(globals);
    f32 width;
    f32 height;
    f32 scale;

    if (*(s8 *)(g_render_data_base + 0x89B5) == 1)
        func_002D8210();
    if (!D_00541880.unknown_00) {
        if (!(panel->time < 18000.0f))
            draw_shade((panel->time - 18000.0f) / 8.0f);
        return;
    }
    width = header->width;
    height = header->extent;
    set_render_dispatch_mode(1);
    switch (panel->state) {
    case 1:
        if (!(globals->flags & 2))
            draw_shade(1.0f);
        func_0021FC80(0, width, height);
        func_002259D0(panel);
        if (globals->flags & 2) {
            draw_shade(1.0f);
            func_00228C70(panel);
        }
        break;
    default:
        if (panel->state == 0)
            scale = panel->progress / 8.0f;
        else
            scale = (8.0f - panel->progress) / 8.0f;
        if (!(globals->flags & 2))
            draw_shade(scale);
        func_0021FC80(0, width * scale, height * scale);
        if (globals->flags & 2) {
            draw_shade(scale);
            func_00228C70(panel);
        }
    }
    if (!(panel->time < 18000.0f))
        draw_shade((panel->time - 18000.0f) / 8.0f);
    set_render_dispatch_mode(0);
}

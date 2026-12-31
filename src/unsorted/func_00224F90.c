#include "m2c_prelude.h"
#include "vector4.h"

typedef struct RankHeader {
    s32 count, mode;
    f32 width, extent;
} RankHeader;

typedef struct RankIcon {
    s32 kind, conditional, resource;
} RankIcon;

typedef struct RankOwner {
    u8 unknown_00[8];
    s16 selected;
    u8 unknown_0A[0x16];
    f32 time;
} RankOwner;

typedef struct RankTask {
    u8 unknown_00[0x30];
    RankOwner *owner;
} RankTask;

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
extern const RankIcon D_00408660[];
extern const RankHeader *D_00427A18[2];
extern const RankIcon **D_00427A20[2];

extern struct {
    s32 unknown_00, unknown_04, unknown_08, unknown_0C;
} D_00541880;

extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern void func_0021FC80(s32, f32, f32);
extern void func_002202D0(RankOwner *);
extern void func_00222550(RankOwner *);
extern void func_002259D0(RankOwner *);
extern void func_002D8210(void);
extern void set_render_dispatch_mode(s32);

static inline const RankHeader *find_rank_header(Globals *globals)
{
    return globals->profile == -1 && !globals->bank ? D_00408570 : &D_00427A18[globals->bank][globals->page];
}

static inline const RankIcon *find_rank_icons(Globals *globals)
{
    return globals->profile == -1 && !globals->bank ? D_00408660 : D_00427A20[globals->bank][globals->page];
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

void func_00224F90(RankTask *task)
{
    RankOwner *owner = task->owner;
    Globals *globals = D_00427A04;
    const RankHeader *header = find_rank_header(globals);
    const RankIcon *icons = find_rank_icons(globals);
    f32 width = header->width;
    f32 height = header->extent;

    if (*(s8 *)(g_render_data_base + 0x89B5) == 1)
        func_002D8210();
    if (!D_00541880.unknown_00 || D_00541880.unknown_08) {
        if (!(owner->time < 18000.0f))
            draw_shade((owner->time - 18000.0f) / 8.0f);
        return;
    }
    set_render_dispatch_mode(1);
    if (icons[owner->selected].conditional != 1 || globals->profile == -1) {
        func_0021FC80(0, width, height);
        func_002259D0(owner);
        if (!(globals->flags & 2))
            draw_shade(1.0f);
        func_002202D0(owner);
    } else {
        if (!(globals->flags & 2))
            draw_shade(1.0f);
        func_00222550(owner);
    }
    if (!(owner->time < 18000.0f))
        draw_shade((owner->time - 18000.0f) / 8.0f);
    set_render_dispatch_mode(0);
}

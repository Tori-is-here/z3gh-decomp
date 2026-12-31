#include "m2c_prelude.h"

typedef struct {
    u8 unknown00[0x28];
    s32 state;
    f32 time;
} Panel;

typedef struct {
    u8 unknown0000[0x10B0];
    s32 flags;
    u8 unknown10B4[0xC];
    s16 pad;
    s16 player;
    s16 unknown10C4;
    s16 is_closed;
} Work;

typedef struct {
    s32 is_connected;
    u8 unknown04[0xB4];
} Pad;

typedef struct {
    u8 unknown00[0x1A];
    s16 pad;
} Player;

typedef struct {
    u8 unknown0000[0x8918];
    s32 count;
} RenderData;

extern RenderData *g_render_data_base;
extern Work *D_00427A04;
extern Pad g_pads[];
extern u8 D_00541870[];
extern s32 D_00541880[], D_00541884[];
extern f32 D_004960D0[];
extern void *memset(void *, s32, u32);
extern Player *func_0021EA30(s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);

static inline void play_sound(s32 route, s32 id)
{
    func_00145200(route, 0, D_004960D0[0]);
    if (D_004960D0[0] > 0.0f)
        func_00145040(route, 0, id, 0);
}

static inline void open_panel(Panel *panel)
{
    panel->state = 0;
    panel->time = 0.0f;
    play_sound(0, 0x15);
}

static inline void close_panel(Panel *panel)
{
    if (panel->state != 2) {
        panel->state = 2;
        panel->time = 0.0f;
        play_sound(0, 0x16);
    }
}

void func_00228E60(Panel *panel)
{
    Work *work = D_00427A04;
    s32 is_found;
    s32 i;

    if (work->is_closed != 0) {
        work->flags &= ~2;
        return;
    }
    memset(D_00541870, 0, 0x10);
    if (work->pad != -1) {
        if (g_pads[work->pad].is_connected != 0) {
            if (work->flags & 2)
                close_panel(panel);
        } else {
            if (!(work->flags & 2))
                open_panel(panel);
            if (work->pad != -1) {
                D_00541884[0] = work->pad;
            } else if (work->player != -1) {
                Player *player = func_0021EA30(work->player);

                if (player->pad != -1)
                    D_00541884[0] = player->pad;
                else
                    D_00541884[0] = work->player;
            } else {
                D_00541884[0] = 0;
            }
            D_00541880[0] = 1;
            work->flags |= 2;
        }
    } else {
        is_found = 0;
        for (i = 0; i < g_render_data_base->count; i++) {
            s32 pad = func_0021EA30(i)->pad;

            if (pad != -1 && g_pads[pad].is_connected == 0) {
                if (!is_found)
                    D_00541884[0] = i;
                is_found = 1;
            }
        }
        if (!is_found) {
            if (work->flags & 2)
                close_panel(panel);
        } else {
            if (!(work->flags & 2))
                open_panel(panel);
            D_00541880[0] = 1;
            work->flags |= 2;
        }
    }
}

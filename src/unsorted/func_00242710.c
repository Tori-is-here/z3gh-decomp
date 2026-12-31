#include "m2c_prelude.h"

typedef struct {
    s32 flags;
    u8 unknown04[0xC];
    s32 previous;
    u8 unknown14[0x10];
    f32 time;
    u8 unknown28[8];
    f32 bar_time;
    u8 unknown34[0xC];
    f32 blink_time;
} State;

typedef struct {
    s16 unknown00;
    s16 value;
} Meter;

typedef struct {
    f32 color[4];
    u8 unknown10[0x10];
    f32 position[4];
    u8 unknown30[0x10];
    s32 value;
    u8 unknown44[0x1C];
} Panel;

typedef struct {
    u8 unknown00[0x90];
    Panel panels[2];
} Panels;

typedef struct {
    u8 unknown00[0x1C];
    void **nodes;
} Resource;

typedef struct {
    u8 unknown0000[0x1128];
    Resource *resource;
} Work;

extern Work *D_00427A04;
extern Panels D_00541CE0;
extern const s32 D_00422270[];
extern f32 D_00428304;
extern s32 func_0021EA20(s32);
extern Meter *func_0021EC70(s32);
extern State *func_0021EC40(s32);
extern void sample_render_track_b_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);

void func_00242710(s32 side)
{
    Work *work = D_00427A04;
    s32 player = func_0021EA20(side);
    Meter *meter = func_0021EC70(player);
    State *state = func_0021EC40(player);
    Panel *panel = &D_00541CE0.panels[side];

    if (state->flags & 0x80) {
        if (state->bar_time <= 50.0f)
            sample_render_track_c_from_segment_chain(state->bar_time, work->resource->nodes[side + 10],
                                                     panel->color, -1);
        else
            sample_render_track_c_from_segment_chain(state->bar_time - 50.0f,
                                                     work->resource->nodes[side + 12], panel->color, -1);
        sample_render_track_b_from_segment_chain(0.0f, work->resource->nodes[D_00422270[0] + side],
                                                 &panel->value, -1);
    } else if (state->flags & 0x1000) {
        sample_render_track_c_from_segment_chain(state->time, work->resource->nodes[D_00422270[1] + side],
                                                 panel->color, -1);
        sample_render_track_b_from_segment_chain(state->time, work->resource->nodes[D_00422270[1] + side],
                                                 &panel->value, -1);
    } else {
        sample_render_track_c_from_segment_chain(0.0f, work->resource->nodes[D_00422270[0] + side],
                                                 panel->color, 0);
        sample_render_track_b_from_segment_chain(0.0f, work->resource->nodes[D_00422270[0] + side],
                                                 &panel->value, 0);
    }
    D_00541CE0.panels[side].value = meter->value;
    if (state->flags & 0x80) {
        if (state->bar_time <= 50.0f)
            sample_render_track_d_from_segment_chain(state->bar_time, work->resource->nodes[side + 10],
                                                     panel->position, -1);
        else
            sample_render_track_d_from_segment_chain(state->bar_time - 50.0f,
                                                     work->resource->nodes[side + 12], panel->position, -1);
    } else if (state->flags & 0x10) {
        state->blink_time += D_00428304;
        if (!(state->blink_time < 27.0f)) {
            state->flags ^= 0x10;
            state->blink_time = 0.0f;
            sample_render_track_d_from_segment_chain(0.0f, work->resource->nodes[D_00422270[0] + side],
                                                     panel->position, 0);
        } else {
            if (state->blink_time < 10.0f) {
                sample_render_track_d_from_segment_chain(
                    state->blink_time, work->resource->nodes[D_00422270[3] + side], panel->position, -1);
                D_00541CE0.panels[side].value = state->previous;
            } else {
                sample_render_track_d_from_segment_chain(state->blink_time - 10.0f,
                                                         work->resource->nodes[D_00422270[4] + side],
                                                         panel->position, -1);
            }
        }
    } else {
        sample_render_track_d_from_segment_chain(0.0f, work->resource->nodes[D_00422270[0] + side],
                                                 panel->position, 0);
    }
}

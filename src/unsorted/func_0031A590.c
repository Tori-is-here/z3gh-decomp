#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Position {
    f32 x, y, z, w;
} Position;

typedef struct State {
    u8 unknown_00[0x18];
    f32 alpha;
    u8 step;
} State;

typedef struct Task {
    u8 unknown_00[0x30];
    State *state;
} Task;

typedef struct Pad {
    u16 pressed;
    u8 unknown_02[0xB6];
} Pad;

extern f32 D_0042803C;
extern f32 D_004280AC;
extern f32 D_004280B0;
extern s8 D_0046A5D6[];
extern Pad D_0058664E[];
extern void append_two_projected_render_records(Position *, Position *);
extern void flush_render_packet_batch(void);
extern void func_00137930(s32, f32 *, s32, s32, s32);
extern void func_002B0460(void);
extern void func_003192F0(State *);
extern void func_0031A530(void *);

static inline s32 update_state(State *state)
{
    s32 is_done = 0;
    switch (state->step) {
    case 6:
        state->alpha -= 0.01f * D_0042803C;
        if (state->alpha <= 0.0f) {
            state->alpha = 0.0f;
            state->step = 7;
        }
        break;
    case 7:
        state->alpha = 0.0f;
        if (D_0058664E[D_0046A5D6[0]].pressed & 8)
            state->step = 8;
        break;
    case 8:
        state->alpha += 0.01f * D_0042803C;
        if (state->alpha >= 1.0f) {
            state->alpha = 1.0f;
            is_done = 1;
        }
        break;
    }
    return is_done;
}

static inline void draw_cover(State *state)
{
    Position start = {0.0f, 0.0f, 0.0f, 1.0f};
    Position end = {0.0f, 0.0f, 0.0f, 1.0f};
    end.x = D_004280AC;
    end.y = D_004280B0;
    {
        f32 color[4] = {0};
        color[3] = state->alpha;
        func_00137930(0x900, color, -1, 0x44, 5);
    }
    append_two_projected_render_records(&start, &end);
    flush_render_packet_batch();
}

/* Fades a dark cover out, waits for a button and fades it in again. */
void func_0031A590(void *task)
{
    State *state = ((Task *)task)->state;
    s32 is_done = update_state(state);
    func_003192F0(state);
    draw_cover(state);
    if ((s16)is_done) {
        state->step = 9;
        func_002B0460();
        set_task_callback(task, func_0031A530);
    }
}

#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Position;

typedef struct Fade {
    u8 unknown_00[0x14];
    f32 time;
    f32 opacity;
    u8 mode;
    u8 unknown_1D;
    u8 skip;
} Fade;

typedef struct Task {
    u8 unknown_00[0x30];
    Fade *fade;
} Task;

extern s8 D_0046A5D6[];
extern u16 D_0058664E[][0x5C];
extern f32 D_0042803C;
extern f32 D_004280AC;
extern f32 D_004280B0;
extern void func_00319510(Fade *);
extern void func_00137930(s32, f32 *, s32, u64, u64);
extern void append_two_projected_render_records(Position *, Position *);
extern void flush_render_packet_batch(void);
extern void func_002B0460(void);
extern void func_0031A530(void *);
extern void func_0031A590(void *);

static inline s32 update_fade(Fade *fade)
{
    s32 done = 0;

    switch (fade->mode) {
    case 3:
        fade->opacity -= 0.01f * D_0042803C;
        if (fade->opacity <= 0.0f) {
            fade->opacity = 0.0f;
            fade->mode = 4;
        }
        break;
    case 4:
        fade->opacity = 0.0f;
        fade->time -= D_0042803C;
        if ((D_0058664E[D_0046A5D6[0]][0] & 8) || fade->time <= 0.0f)
            fade->mode = 5;
        break;
    case 5:
        fade->opacity += 0.01f * D_0042803C;
        if (fade->opacity >= 1.0f) {
            fade->opacity = 1.0f;
            done = 1;
        }
        break;
    }
    return done;
}

static inline void draw_fade(Fade *fade)
{
    Position start = {0.0f, 0.0f, 0.0f, 1.0f};
    Position end = {0.0f, 0.0f, 0.0f, 1.0f};

    end.x = D_004280AC;
    end.y = D_004280B0;
    {
        f32 color[4] = {0};

        color[3] = fade->opacity;
        func_00137930(0x900, color, -1, 0x44, 5);
    }
    append_two_projected_render_records(&start, &end);
    flush_render_packet_batch();
}

void func_0031A7B0(Task *task)
{
    Fade *fade = task->fade;
    s32 done = update_fade(fade);

    func_00319510(fade);
    draw_fade(fade);
    if ((s16)done) {
        if (fade->skip) {
            fade->mode = 6;
            set_task_callback(task, func_0031A590);
        } else {
            fade->mode = 9;
            func_002B0460();
            set_task_callback(task, func_0031A530);
        }
    }
}

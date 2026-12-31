#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Player {
    s32 index;
    s32 unknown_04;
    s32 unknown_08;
    s32 mode;
} Player;
typedef struct Script {
    Player *player;
    u8 unknown_04[0xC];
    void *callback;
} Script;
typedef struct Command {
    u8 unknown_00[0x2C];
    s32 *arguments;
} Command;
typedef struct Fade {
    u8 unknown_00[0x1C];
    f32 time;
    u8 unknown_20[0x70];
    f32 color[4];
    f32 goal[4];
    u8 unknown_B0[0x20];
} Fade;
extern Fade D_005710B0[][2];
extern f32 D_004284C0;

static inline void vu_scale(void *vector, f32 x, f32 y, f32 z, f32 w)
{
    u32 x_bits;
    u32 y_bits;
    u32 z_bits;
    u32 w_bits;

    asm volatile {
        mfc1 x_bits, x
        mfc1 y_bits, y
        mfc1 z_bits, z
        mfc1 w_bits, w
        lqc2 vf5, 0(vector)
        qmtc2 x_bits, vf1
        qmtc2 y_bits, vf2
        qmtc2 z_bits, vf3
        qmtc2 w_bits, vf4
        vmulx.x vf5, vf5, vf1x
        vmulx.y vf5, vf5, vf2x
        vmulx.z vf5, vf5, vf3x
        vmulx.w vf5, vf5, vf4x
        sqc2 vf5, 0(vector)
    }
}

static inline void vu_add_all(void *out, void *first, void *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vadd.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

s32 func_002B2320(Script *script, Command *command)
{
    s32 *arguments = command->arguments;
    Player *player = script->player;
    Fade *fade = &D_005710B0[player->index][arguments[5]];
    f32 color[4];
    f32 goal[4];
    f32 rate;
    f32 one;
    f32 time;

    time = fade->time;
    if (time <= 0.0f) {
        script->callback = 0;
        return 1;
    }
    one = 1.0f;
    rate = one / time;
    if (!(rate < one))
        rate = one;
    if (player->mode != 3)
        fade->time = time - D_004284C0;
    else
        rate = 0.0f;
    color[0] = fade->color[0];
    color[1] = fade->color[1];
    color[2] = fade->color[2];
    color[3] = fade->color[3];
    goal[0] = fade->goal[0];
    goal[1] = fade->goal[1];
    goal[2] = fade->goal[2];
    goal[3] = fade->goal[3];
    vu_scale(goal, rate, rate, rate, rate);
    vu_scale(color, one - rate, one - rate, one - rate, one - rate);
    vu_add_all(fade->color, color, goal);
    return 3;
}

#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

typedef struct Point {
    f32 x, y, z;
} Point;

typedef struct Parameters {
    Point target;
    Point start;
    u32 flags;
    s32 player;
} Parameters;

typedef struct Script {
    u8 unknown_00[0x2C];
    Parameters *parameters;
} Script;

typedef struct Data {
    u8 unknown_0000[0x8974];
    void *actors[2];
} Data;

extern Data *g_render_data_base;
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern void func_001DB280(void *, s32, s32, s32, void *, void *);

static inline void subtract(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

/* Script command: starts an effect that flies from one point towards another. */
s32 func_001CC9D0(void *unused, Script *script)
{
    Parameters *parameters = script->parameters;
    f32 target_x = parameters->target.x;
    f32 target_y = parameters->target.y;
    f32 target_z = parameters->target.z;
    f32 start_x = parameters->start.x;
    f32 start_y = parameters->start.y;
    f32 start_z = parameters->start.z;
    u32 flags = parameters->flags;
    s32 player = parameters->player;
    Vector4 start, step;
    s32 mode = (flags & 1) ? 0 : 2;
    s32 is_far = (flags & 0x10) != 0;
    void *actor = g_render_data_base->actors[player];

    start.x = start_z;
    start.y = start_y;
    start.z = start_x;
    start.w = 1.0f;
    step.x = target_z;
    step.y = target_y;
    step.z = target_x;
    step.w = 1.0f;
    subtract(&start, &step, &step);
    scale_normalize_xyz_copy_and_return_length(3.8f, &step, &step);
    func_001DB280(actor, 1, mode, is_far, &start, &step);
    return 1;
}

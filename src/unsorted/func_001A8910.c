#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Look {
    f32 rotation[4];
    f32 position[4];
    u8 unknown_20[0x14];
    f32 angle;
    s32 flags;
} Look;
typedef struct Camera {
    f32 points[15][4];
    Look look;
    u8 unknown_12C[0x14];
    f32 time;
    u8 unknown_144[0x44];
    s32 target;
} Camera;
typedef struct Render {
    u8 unknown_0000[0xA0];
    Camera camera;
    u8 unknown_022C[0x8700];
    s32 is_paused;
    f32 frame_time;
} Render;
extern Render *g_render_data_base;
extern void func_001A9160(void);
extern f32 sinf(f32);

static inline void vu_blend(void *out, void *first, void *second, f32 rate)
{
    u32 bits;

    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, rate
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz acc, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}

static inline f32 blend(f32 first, f32 second, f32 rate)
{
    return first * (1.0f - rate) + rate * second;
}

void func_001A8910(void)
{
    Camera *camera;
    Look *look;
    void *render;

    render = g_render_data_base;
    camera = &((Render *)render)->camera;
    look = &camera->look;

    if (((Render *)render)->is_paused == 0) {
        f32 position[4];
        f32 rate;
        f32 angle;

        func_001A9160();
        rate = camera->time / 50.0f;
        rate = rate < 0.6f ? rate : 0.6f;
        rate = sinf(3.1415927f * (0.4f + rate));
        vu_blend(position, look->position, camera->points[camera->target], rate);
        vu_copy(look->position, position);
        look->flags |= 1;
        angle = blend(look->angle, 0.5235988f, rate);
        if (angle < 0.08726647f)
            angle = 0.08726647f;
        if (angle > 3.0543263f)
            angle = 3.0543263f;
        look->angle = angle;
        camera->time += ((Render *)render)->frame_time;
    }
}

#include "m2c_prelude.h"
#include "vu_inline.h"
typedef f32 Vector[4];
typedef struct Look { Vector position; Vector target; u8 unknown_20[0x14]; f32 angle; s32 flags; } Look;
typedef struct Camera { u8 unknown_000[0xB0]; Look look; u8 unknown_0EC[0x50]; f32 time; u8 unknown_140[0x48]; s32 winner; } Camera;
typedef struct Actor {
    u8 unknown_0000[0x40]; Vector ground; u8 unknown_0050[0x600]; Vector center; u8 unknown_0660[0x20]; Vector position; u8 unknown_0690[0xCC4];
    struct Actor *opponent; u8 unknown_1358[0xCD8];
} Actor;
typedef struct Render { u8 unknown_0000[0xA0]; Camera camera; u8 unknown_022C[0x604]; Actor actors[4]; } Render;
extern Render *g_render_data_base;
extern f32 sinf(f32);
extern f32 cosf(f32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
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
static inline void vu_store(void *out)
{
    asm volatile {
        sqc2 vf1, 0(out)
    }
}
static inline void vu_add_loaded(void *out, void *vector)
{
    asm volatile {
        lqc2 vf2, 0(vector)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}
static inline f32 limit_angle(f32 angle)
{
    if (angle < 0.08726647f)
        angle = 0.08726647f;
    if (angle > 3.0543263f)
        angle = 3.0543263f;
    return angle;
}
static inline void vu_add_to(void *vector, void *out)
{
    asm volatile {
        lqc2 vf1, 0(out)
        lqc2 vf2, 0(vector)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}
static inline void vu_cross2(void *first, void *out, void *second)
{
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        vopmula.xyz acc, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}
void func_001A85C0(void)
{
    Vector start;
    Vector target;
    Render *render = g_render_data_base;
    Camera *camera = &render->camera;
    Look *look = &camera->look;
    s32 winner = camera->winner;
    void *actor = &render->actors[winner];
    f32 seconds = 3.1f;

    vu_blend(start, ((Actor *)actor)->position, ((Actor *)actor)->center, camera->time / 186.0f);
    vu_store(target);
    target[1] -= 2.0f;
    if (camera->time != 0.0f)
        vu_blend(target, look->target, target, 0.015f);
    vu_copy(look->target, target);
    look->flags |= 1;
    {
    struct { f32 x, y, z, w; } up = {0.0f, 1.0f, 0.0f, 1.0f};
    Vector back;
    Vector side;
    f32 angle;
    f32 distance;
    f32 width;

    vu_subtract(back, ((Actor *)actor)->ground, ((Actor *)actor)->opponent->ground);
    vu_cross2(&up, side, back);
    angle = 1.8849558f * (camera->time / (60.0f * seconds + 20.0f));
    distance = -20.0f * sinf(angle);
    width = (winner == 1 ? -1.0f : 1.0f) * (20.0f * cosf(angle));
    scale_normalize_xyz_copy_and_return_length(distance, back, back);
    scale_normalize_xyz_copy_and_return_length(width, side, side);
    vu_add_to(side, back);
    vu_add_loaded(back, ((Actor *)actor)->ground);
    back[1] += 4.0f;
    back[1] += 10.0f * (camera->time / (60.0f * seconds));
    vu_copy(look->position, back);
    look->flags |= 1;
    look->angle = limit_angle(3.1415927f * (2.0f * (35.0f + 35.0f * (camera->time / (60.0f * seconds)))) / 360.0f);
    }
}

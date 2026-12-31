#include "m2c_prelude.h"
#include "vu_inline.h"
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
typedef struct Character { u8 unknown_0000[0x2015]; s8 is_hidden; u8 unknown_2016[0x1A]; } Character;
typedef struct View { f32 position[4]; f32 target[4]; u8 unknown_20[0x18]; s32 flags; u8 unknown_3C[0x14]; } View;
typedef struct Camera { f32 points[2][4]; u8 unknown_020[0xD0]; View view; f32 time; } Camera;
typedef struct Battle {
    u8 unknown_0000[0xA0];
    Camera camera;
    u8 unknown_01E4[0x64C];
    Character characters[2];
    u8 unknown_4890[0x40A0];
    f32 time_step;
    u8 unknown_8934[0xC];
    s32 loser;
    u8 unknown_8944[0x40];
    s16 is_paused;
} Battle;
extern Battle *g_render_data_base;
extern f32 length_xyz(const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);
static inline void vu_mix(void *out, void *first, f32 amount, void *second)
{
    u32 bits;

    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, amount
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
static inline void add(void *a, void *b, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}
static inline f32 limit(f32 value)
{
    return value > 1.0f ? 1.0f : value < 0.0f ? 0.0f : value;
}
void func_001A8A90(void)
{
    Battle *battle = g_render_data_base;
    Camera *camera = &battle->camera;
    View *view = &camera->view;
    s32 side = 1 - battle->loser;
    f32 *point;
    f32 position[4];
    f32 target[4];
    f32 delta[4];
    f32 length;
    f32 height;
    f32 amount;

    if (battle->characters[side].is_hidden)
        side = 1 - side;
    if (battle->is_paused)
        return;
    point = camera->points[side];
    vu_subtract(delta, view->position, view->target);
    delta[1] = 0.0f;
    length = length_xyz(delta);
    vu_subtract(delta, view->position, point);
    delta[1] = 0.0f;
    length = length > 50.0f ? length : 50.0f;
    scale_normalize_xyz_copy_and_return_length(length, delta, delta);
    add(point, delta, position);
    position[1] = view->position[1];
    amount = limit(camera->time / 120.0f);
    vu_copy(target, point);
    vu_mix(target, view->target, 0.15f + 0.15f * amount, target);
    vu_store(view->target);
    view->flags |= 1;
    vu_subtract(delta, position, target);
    delta[1] = 0.0f;
    length = normalize_vector3_in_place(delta);
    height = 1.5f * ABS(position[1] - target[1]);
    if (length < height) {
        scale_vector4(height - length, delta, delta);
        add(position, delta, position);
    }
    vu_mix(position, view->position, 0.15f + 0.15f * amount, position);
    vu_store(view->position);
    view->flags |= 1;
    camera->time += battle->time_step;
}

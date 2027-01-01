#include "m2c_prelude.h"
#include "vu_inline.h"

/* Height of the ground below a point that is given in world coordinates,
 * measured from the scene's centre: its own position when one is set, otherwise
 * the middle of its two corners. */

typedef union Vector {
    u128 q;
    f32 v[4];
} Vector;

typedef struct Scene {
    u8 unknown_000[0xA0];
    Vector first;
    Vector second;
    u8 unknown_0C0[0x1A4];
    Vector *position;
} Scene;

extern s32 g_scene_resource_context_clear_target[];
extern s32 D_00427D50;
extern Scene *g_render_data_base;

extern f32 query_collision_height(f32, f32, void *);

static inline void vu_interpolate(f32 fraction, void *a, void *b, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 v0, fraction
        nop
        qmtc2 v0, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline void get_center(f32 fraction, Scene *scene, Vector *center)
{
    vu_interpolate(fraction, &scene->first, &scene->second, center);
}

f32 func_002D6A20(f32 x, f32 z, void *contact)
{
    f32 height;
    Vector center;

    g_scene_resource_context_clear_target[0] = 0;
    if (D_00427D50 != 0)
        vu_copy(&center, g_render_data_base->position);
    else
        get_center(0.5f, g_render_data_base, &center);
    height = query_collision_height(x - center.v[0], z - center.v[2], contact);
    g_scene_resource_context_clear_target[0] = 1;
    return height;
}

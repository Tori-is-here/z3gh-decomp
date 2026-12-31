#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Look {
    Vector position;
    Vector target;
    u8 unknown_20[0x14];
    f32 angle;
    s32 flags;
    u8 unknown_3C[4];
} Look;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
    u8 unknown_1354[0x6E4];
    s16 power;
} Actor;

typedef struct Camera {
    Vector places[2];
    u8 unknown_020[0x60];
    Look previous;
    u8 unknown_0C0[0x30];
    Look look;
} Camera;

typedef struct Render {
    u8 unknown_0000[0xA0];
    Camera camera;
    u8 unknown_01D0[0x875C];
    s32 is_paused;
    u8 unknown_8930[0x44];
    Actor *active[4];
} Render;

extern Render *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void save_vu_matrix_and_load_optional(void *);
extern void func_0013C030(f32);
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

static inline void vu_sum(void *b, void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void set_target(Look *look, void *target)
{
    vu_copy(&look->target, target);
    look->flags |= 1;
}

static inline void set_position(Look *look, void *position)
{
    vu_copy(&look->position, position);
    look->flags |= 1;
}

static inline void set_angle(Look *look, f32 angle)
{
    if (angle < 0.08726647f)
        angle = 0.08726647f;
    if (angle > 3.0543263f)
        angle = 3.0543263f;
    look->angle = angle;
}

static inline void vu_middle(void *out, void *first, void *second)
{
    f32 rate = 0.5f;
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

static inline f32 to_radians(f32 degrees)
{
    return 3.1415927f * (2.0f * degrees) / 360.0f;
}

void func_001A8D80(void)
{
    Render *render = g_render_data_base;
    Camera *camera;
    Look *look;
    Vector *first;
    Vector *second;
    Vector center;
    Vector eye;
    Vector across;
    Vector up;
    Vector offset;
    Vector target;
    f32 sign;
    f32 amount;
    s32 difference;
    s32 size;
    if (render->is_paused)
        return;
    camera = &render->camera;
    look = &camera->look;
    first = &camera->places[render->active[0]->side];
    second = &camera->places[render->active[1]->side];
    vu_copy(&render->camera.previous.position, &render->camera.look.position);
    vu_copy(&render->camera.previous.target, &render->camera.look.target);
    vu_middle(&center, first, second);
    vu_subtract(&across, second, first);
    vu_subtract(&up, &render->camera.look.target, &render->camera.look.position);
    across.y = 0.0f;
    up.y = 0.0f;
    vu_cross(&up, &across, &up);
    sign = up.y > 0.0f ? 1.0f : -1.0f;
    up.x = 0.0f;
    up.y = sign;
    up.z = 0.0f;
    up.w = 1.0f;
    vu_cross(&up, &across, &up);
    up.y = 0.0f;
    difference = render->active[0]->power - render->active[1]->power;
    size = difference < 0 ? -difference : difference;
    if (difference > 0)
        sign = -sign;
    amount = 0.01f * size;
    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
    func_0013C030(to_radians(65.0f * amount * sign));
    vu_transform_direction(&offset, &up);
    vu_restore_transform();
    scale_normalize_xyz_copy_and_return_length(30.0f + 2.0f * amount, &offset, &offset);
    offset.y += 8.0f * amount;
    vu_sum(&offset, &eye, &center);
    vu_blend(&eye, &look->position, &eye, 0.08f);
    vu_blend(&target, first, second, 0.5f);
    target.y += 1.0f;
    vu_blend(&target, &look->target, &target, 0.09f);
    set_target(look, &target);
    set_position(look, &eye);
    set_angle(look, 0.99f * look->angle + 0.0095993103f);
}

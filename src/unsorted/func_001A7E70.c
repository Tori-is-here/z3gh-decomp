#include "m2c_prelude.h"
#include "vu_inline.h"
typedef f32 Vector[4];

typedef struct Look {
    Vector position;
    Vector target;
    u8 unknown_20[0x14];
    f32 angle;
    s32 flags;
} Look;

typedef struct Shot {
    Vector position;
    Vector target;
    u8 unknown_20[8];
    s32 target_mode;
    s32 position_mode;
    u8 unknown_30[0x10];
    f32 length;
} Shot;

typedef struct Camera {
    u8 unknown_000[0xB0];
    Look look;
    u8 unknown_0EC[0x44];
    f32 speed;
    u8 unknown_134[8];
    f32 time;
    u8 unknown_140[0x20];
    Shot shot;
} Camera;

typedef struct Actor {
    u8 unknown_0000[0x650];
    Vector center;
    u8 unknown_0660[0x20];
    Vector position;
    u8 unknown_0690[0xCC4];
    struct Actor *opponent;
    u8 unknown_1358[0x44C];
    s32 yaw;
} Actor;

typedef struct Point {
    Vector position;
    u8 unknown_10[0x20];
} Point;

typedef struct Render {
    u8 unknown_0000[0xA0];
    Camera camera;
    u8 unknown_0244[0x8686];
    u8 unknown_88CA[0x66];
    f32 frame_time;
    u8 unknown_8934[0x40];
    Actor *actors[4];
} Render;

extern Render *g_render_data_base;
extern Point *D_004279CC;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern s32 func_00200A80(void *, void *);
extern f32 squared_distance_between_xyz_points(const void *, const void *);

static inline void rotate(void *vector, void *out)
{
    asm volatile {
        lqc2 vf1, 0(vector)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(out)
    }
}

static inline void vu_blend(f32 rate, void *second, void *first, void *out)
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

static inline void add(void *a, void *b, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline s32 is_near(void *a, void *b)
{
    return squared_distance_between_xyz_points(a, b) < 4.0f;
}

static inline void snap_to_point(void *start, void *end, void *out)
{
    s32 count = func_00200A80(start, end);
    Point *points = D_004279CC;
    s32 i;
    for (i = 0; i < count; i++) {
        if (is_near(points[i].position, end)) {
            vu_copy(out, points[i].position);
            return;
        }
    }
    vu_copy(out, end);
}

static inline u8 *index_pointers(s32 number, Render *render)
{
    return (u8 *)(4 * number) + (s32)render;
}

static inline u8 *offset_pointer(s32 number, Render *render, s32 offset)
{
    return index_pointers(number, render) + (u32)offset;
}

static inline void *get_slot(Render *render, s32 number)
{
    s32 offset = 0x8974;

    return offset_pointer(number, render, offset);
}

static inline void vu_store(void *out)
{
    asm volatile {
        sqc2 vf1, 0(out)
    }
}

static inline void vu_interpolate(void *dst, void *a, void *b, f32 amount)
{
    u32 value;
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 value, amount
        nop
        qmtc2.ni value, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

/* Sets the camera like func_001A8250, but moves the target smoothly and snaps the position to a point. */
void func_001A7E70(void)
{
    Camera *camera;
    Look *look;
    Shot *shot;
    Render *render;
    Actor *actor;
    Vector offset;
    Vector target;
    Vector position;
    f32 rate;
    render = g_render_data_base;
    actor = render->actors[0];
    camera = &render->camera;
    look = &camera->look;
    shot = &camera->shot;
    switch (shot->target_mode) {
    case 0:
    case 1:
        vu_copy(target, (*(Actor **)get_slot(render, shot->target_mode))->center);
        push_vu_register_state(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y(render->actors[shot->target_mode]->yaw);
        rotate(shot->position, offset);
        pop_vu_register_states(1);
        break;
    case 2:
        vu_clear(target);
        vu_copy(offset, shot->position);
        break;
    case 3: {
        Actor *opponent = actor->opponent;
        vu_blend(0.5f, opponent->center, actor->center, target);
        vu_copy(offset, shot->position);
        break;
    }
    }
    add(target, offset, target);
    rate = camera->time == 0.0f ? 1.0f : 0.15f * (camera->speed * render->frame_time);
    vu_interpolate(target, look->target, target, rate);
    vu_store(look->target);
    look->flags |= 1;
    if (camera->time == 0.0f) {
        switch (shot->position_mode) {
        case 0:
        case 1:
            vu_copy(position, (*(Actor **)get_slot(render, shot->position_mode))->center);
            push_vu_register_state(g_mode_vu_render_state_context_003A7000);
            rotate_loaded_vu_matrix_pair_about_y(render->actors[shot->position_mode]->yaw);
            rotate(shot->target, offset);
            pop_vu_register_states(1);
            break;
        case 2:
            vu_clear(position);
            vu_copy(offset, shot->target);
            break;
        case 3:
            vu_blend(0.5f, actor->opponent->center, actor->center, target);
            vu_copy(offset, shot->target);
            break;
        }
        add(position, offset, position);
        snap_to_point(target, position, position);
        vu_copy(look->position, position);
        look->flags |= 1;
        look->angle = 0.7853982f;
    }
}

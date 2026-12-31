#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

typedef struct Actor {
    u8 unknown_0000[0x650];
    Vector4 center;
    u8 unknown_0660[0x1144];
    s32 yaw;
} Actor;

typedef struct View {
    Vector4 position;
    Vector4 target;
    u8 unknown_20[0x18];
    s32 flags;
} View;

typedef struct Goal {
    Vector4 position;
    Vector4 target;
    u8 unknown_20[8];
    s32 position_owner;
    s32 target_owner;
    u8 unknown_30[0x18];
    f32 speed;
} Goal;

typedef struct Camera {
    u8 unknown_000[0xB0];
    View view;
    u8 unknown_0EC[0x50];
    f32 delay;
    u8 unknown_140[0x20];
    Goal goal;
} Camera;

typedef struct Data {
    u8 unknown_0000[0xA0];
    Camera camera;
    u8 unknown_024C[0x86E4];
    f32 time_step;
    u8 unknown_8934[0x40];
    Actor *actors[2];
} Data;

extern Data *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);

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

static inline void set_position(View *view, Vector4 *position)
{
    vu_copy(&view->position, position);
    view->flags |= 1;
}

static inline void set_target(View *view, Vector4 *target)
{
    vu_copy(&view->target, target);
    view->flags |= 1;
}

/* Moves the camera towards its goal, which can stay at a place relative to a fighter. */
void func_001A7900(void)
{
    Data *data = g_render_data_base;
    Camera *camera = &data->camera;
    View *view = &camera->view;
    Goal *goal = &camera->goal;
    Vector4 offset_b, offset_a, position, target;
    f32 amount;

    *(f32 *)&((u8 *)data)[0x184] = 0.7853982f;
    if (camera->delay == 0.0f) {
        switch (goal->position_owner) {
        case 0:
        case 1: {
            push_vu_register_state(g_mode_vu_render_state_context_003A7000);
            rotate_loaded_vu_matrix_pair_about_y(data->actors[goal->position_owner]->yaw);
            vu_transform_direction(&offset_a, &goal->position);
            pop_vu_register_states(1);
            vu_add(&goal->position, &offset_a, &data->actors[goal->position_owner]->center);
        } break;
        }
        switch (goal->target_owner) {
        case 0:
        case 1: {
            push_vu_register_state(g_mode_vu_render_state_context_003A7000);
            rotate_loaded_vu_matrix_pair_about_y(data->actors[goal->target_owner]->yaw);
            vu_transform_direction(&offset_b, &goal->target);
            pop_vu_register_states(1);
            vu_add(&goal->target, &offset_b, &data->actors[goal->target_owner]->center);
        } break;
        }
    }
    amount = goal->speed * data->time_step;
    amount = amount < 1.0f ? amount : 1.0f;
    vu_interpolate(&position, &view->position, &goal->target, amount);
    vu_interpolate(&target, &view->target, &goal->position, amount);
    set_target(view, &target);
    set_position(view, &position);
}

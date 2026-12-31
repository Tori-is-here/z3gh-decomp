#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Record {
    u8 unknown_00[0x1C];
    f32 distance;
    u8 unknown_20[8];
    f32 speed;
    s32 joint;
    u8 unknown_30[0x28];
    s16 first;
    u8 unknown_5A[4];
    s16 first_index;
    u8 unknown_60[4];
    s16 second;
    u8 unknown_66[4];
    s16 second_index;
} Record;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Shot {
    u8 unknown_00[6];
    s16 angle;
    u8 *character;
    Record *record;
    f32 position[4];
    f32 previous[4];
    f32 velocity[4];
    s32 owner;
    void *effects[2];
    s32 unknown_4C;
    s32 unknown_50;
} Shot;

typedef struct State {
    u8 unknown_00[0x30];
    s32 owner;
    void *tasks[2][4];
    s32 active[2][4];
} State;

extern State *D_00427A64;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void func_0020F730(void *, void *, u32);
extern void retire_tcb_record(void *);
extern void func_0024E2F0(Shot *, s32);
extern void func_0024DEF0(void *, void *, u8 *, void *, f32);
extern void scale_vector4(f32, void *, void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, void *);
extern u8 *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern f32 normalize_xyz_copy_and_return_length(void *, void *);
extern void build_half_angle_quaternion(f32 *, f32 *, f32 *);
extern void func_0020C220(void *, f32 *, s32);
extern void func_0020BF40(void *, f32 *);

static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

static inline void *create_effect(s32 side, s16 *kind)
{
    void *root = func_0020D630(side, kind[0], kind[3]);
    return create_ordered_resource_record_with_children(root, side ? 0x4000020 : 0x4000010, 0);
}

static inline void turn_effects(Shot *shot)
{
    f32 rotation[4];
    Vector axis;
    f32 direction[4];
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    axis.w = 1.0f;
    normalize_xyz_copy_and_return_length(direction, shot->velocity);
    vu_negate(direction, direction);
    build_half_angle_quaternion(rotation, (f32 *)&axis, direction);
    func_0020BF40(shot->effects[0], rotation);
    func_0020C220(shot->effects[1], shot->previous, 0);
    func_0020BF40(shot->effects[1], rotation);
}

void func_00250F20(Shot *shot)
{
    Record *record;
    u8 *character;
    s32 side;
    s32 i;
    f32 step[4];

    character = shot->character;
    record = shot->record;
    side = *(s32 *)(character + 0x1350);
    shot->owner = D_00427A64->owner;
    func_0020F730(shot->position, character, record->joint);
    vu_copy(shot->previous, shot->position);
    func_0024DEF0(shot->velocity, shot->position, character, record, 30.0f);
    scale_vector4(record->speed * frame_step(), shot->velocity, shot->velocity);
    scale_normalize_xyz_copy_and_return_length(record->distance, step, shot->velocity);
    vu_add(shot->position, shot->position, step);
    vu_add(shot->previous, shot->previous, step);
    shot->unknown_50 = 0;
    for (i = 0; i < 4; i++) {
        if (D_00427A64->tasks[side][i])
            retire_tcb_record(D_00427A64->tasks[side][i]);
        D_00427A64->tasks[side][i] = 0;
        D_00427A64->active[side][i] = 0;
    }
    func_0024E2F0(shot, 0);
    shot->effects[0] = create_effect(side, &record->first);
    shot->effects[1] = create_effect(side, &record->second);
    turn_effects(shot);
}

#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Record { u8 unknown_00[0x1C]; f32 distance; u8 unknown_20[8]; f32 speed; s32 joint; s16 first; u8 unknown_32[4]; s16 first_index; u8 unknown_38[0x20]; s16 second; u8 unknown_5A[4]; s16 second_index; s16 unknown_60[2]; s16 third; s16 unknown_66[2]; s16 third_index; } Record;
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Shot { u8 unknown_00[6]; s16 angle; u8 *character; Record *record; f32 position[4]; f32 previous[4]; f32 velocity[4]; s32 unknown_50; void *effects[2]; } Shot;
typedef struct Side { u8 unknown_00[0x10]; u8 unknown_10[0x470]; } Side;
extern Side *D_00427A5C;
extern u8 *D_00427A64, *g_render_data_base;
extern s8 D_00428074;
extern void func_0020F730(void *, void *, u32);
extern f32 normalize_vector3_in_place(void *);
extern void func_0024DEF0(void *, void *, u8 *, void *, f32);
extern void scale_vector4(f32, void *, void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, void *);
extern u8 *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern f32 normalize_xyz_copy_and_return_length(void *, void *);
extern void build_half_angle_quaternion(f32 *, f32 *, f32 *);
extern void func_0020BF40(void *, f32 *);
extern void func_0020C220(void *, void *, s32);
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
    if (shot->effects[1]) {
        func_0020C220(shot->effects[1], shot->previous, 0);
        func_0020BF40(shot->effects[1], rotation);
    }
}
void func_00255190(Shot *shot)
{
    Record *record;
    s32 side;
    f32 step[4];
    u8 *target;
    u8 *character;
    record = shot->record;
    character = shot->character;
    side = *(s32 *)(character + 0x1350);
    target = D_00427A5C[side].unknown_10;
    shot->unknown_50 = *(s32 *)(D_00427A64 + 0x30);
    if (*(s16 *)(D_00427A64 + 0x80) & 0x100) {
        func_0020F730(shot->position, character, record->joint);
        vu_copy(target, shot->position);
        vu_subtract(shot->velocity, *(u8 **)(character + 0x1354) + 0x740, shot->position);
        normalize_vector3_in_place(shot->velocity);
        *(s16 *)(target + 0x34) = shot->angle;
    } else {
        func_0020F730(shot->position, character, record->joint);
        func_0024DEF0(shot->velocity, shot->position, character, record, 30.0f);
    }
    vu_copy(shot->previous, shot->position);
    scale_vector4(record->speed * frame_step(), shot->velocity, shot->velocity);
    scale_normalize_xyz_copy_and_return_length(record->distance, step, shot->velocity);
    vu_add(shot->position, shot->position, step);
    vu_add(shot->previous, shot->previous, step);
    shot->effects[0] = create_effect(side, &record->second);
    if (record->third_index)
        shot->effects[1] = create_effect(side, &record->third);
    turn_effects(shot);
}

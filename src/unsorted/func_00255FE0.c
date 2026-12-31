#include "m2c_prelude.h"
#include "vu_inline.h"

typedef f32 Vector[4];

typedef struct Actor {
    u8 unknown_0000[0x740];
    Vector center;
    u8 unknown_0750[0xC00];
    s32 side;
    struct Actor *opponent;
} Actor;

typedef struct Shot {
    u8 unknown_00[0x1C];
    f32 distance;
    u8 unknown_20[8];
    f32 speed;
    u32 bone;
    s16 kind;
    u8 unknown_32[4];
    s16 number;
    u8 unknown_38[0x20];
    s16 trail_kind;
    u8 unknown_5A[4];
    s16 trail_number;
    u8 unknown_60[4];
    s16 flash_kind;
    u8 unknown_66[4];
    s16 flash_number;
    u8 unknown_6C[0x74];
    s16 aim;
    u8 unknown_E2[6];
    u32 aim_bone;
} Shot;

typedef struct Effect {
    u8 unknown_00[6];
    s16 slot;
    Actor *owner;
    Shot *shot;
    Vector position;
    Vector previous;
    Vector direction;
    s32 time;
    u8 unknown_44[4];
    void *body;
    void *trail;
    void *flash;
} Effect;

typedef struct Beam {
    Vector position;
    u8 unknown_10[0x24];
    s16 slot;
} Beam;

typedef struct Beams {
    u8 unknown_000[0x10];
    Beam beam;
    u8 unknown_046[0x438];
} Beams;

typedef struct Battle {
    u8 unknown_00[0x30];
    s32 time;
    u8 unknown_34[0x4C];
    s16 flags;
} Battle;

typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 speed;
    u8 unknown_8934[0x50];
    s16 mode;
} Render;

extern Render *g_render_data_base;
extern Battle *D_00427A64;
extern u8 *D_00427A5C;
extern s8 D_00428074;
extern void func_0020F730(void *, Actor *, u32);
extern void func_0024DEF0(void *, void *, Actor *, Shot *, f32);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern void *func_0020D630(s32, s32, s16);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void build_half_angle_quaternion(f32 *, f32 *, f32 *);
extern void func_0020BF40(void *, f32 *);
extern void func_0020C220(void *, f32 *, s32);

static inline s32 get_mode(void)
{
    s32 mode = 0;
    if (g_render_data_base != 0)
        mode = g_render_data_base->mode;
    return mode;
}

static inline f32 get_speed(void)
{
    if (g_render_data_base != 0)
        return g_render_data_base->speed;
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

static inline void *create_effect(void *resource, s32 side)
{
    return create_ordered_resource_record_with_children(resource, side ? 0x4000020 : 0x4000010, 0);
}

/* Creates a shot: takes its place and direction from a fighter and starts its body, trail and flash. */
void func_00255FE0(Effect *effect)
{
    Shot *shot = effect->shot;
    Actor *owner = effect->owner;
    s32 side = owner->side;
    s32 number;
    Beam *beam = &((Beams *)D_00427A5C)[side].beam;
    Vector other;
    Vector step;
    Vector rotation;
    Vector axis;
    Vector back;
    effect->time = D_00427A64->time;
    if (D_00427A64->flags & 0x100) {
        func_0020F730(effect->position, owner, shot->bone);
        vu_copy(beam->position, effect->position);
        vu_subtract(effect->direction, owner->opponent->center, effect->position);
        normalize_vector3_in_place(effect->direction);
        beam->slot = effect->slot;
    } else if (get_mode() != 0) {
        if (shot->aim == 2) {
            func_0020F730(effect->position, owner->opponent, shot->bone);
            func_0024DEF0(effect->direction, effect->position, owner->opponent, shot, 30.0f);
        } else if (shot->aim == 3) {
            func_0020F730(effect->position, owner, shot->bone);
            func_0020F730(other, owner, shot->aim_bone);
            vu_subtract(effect->direction, other, effect->position);
            normalize_vector3_in_place(effect->direction);
        } else if (shot->aim == 4) {
            func_0020F730(effect->position, owner, shot->bone);
            func_0020F730(other, owner, shot->aim_bone);
            vu_subtract(effect->direction, effect->position, other);
            normalize_vector3_in_place(effect->direction);
        } else {
            func_0020F730(effect->position, owner, shot->bone);
            func_0024DEF0(effect->direction, effect->position, owner, shot, 30.0f);
        }
    } else {
        func_0020F730(effect->position, owner, shot->bone);
        func_0024DEF0(effect->direction, effect->position, owner, shot, 30.0f);
    }
    vu_copy(effect->previous, effect->position);
    scale_vector4(shot->speed * get_speed(), effect->direction, effect->direction);
    scale_normalize_xyz_copy_and_return_length(shot->distance, step, effect->direction);
    vu_add(effect->position, effect->position, step);
    vu_add(effect->previous, effect->previous, step);
    effect->body = create_effect(func_0020D630(side, shot->kind, shot->number), side);
    number = shot->trail_number;
    if (number)
        effect->trail = create_effect(func_0020D630(side, shot->trail_kind, number), side);
    number = shot->flash_number;
    if (number)
        effect->flash = create_effect(func_0020D630(side, shot->flash_kind, number), side);
    axis[0] = 0.0f;
    axis[1] = 1.0f;
    axis[2] = 0.0f;
    axis[3] = 1.0f;
    normalize_xyz_copy_and_return_length(back, effect->direction);
    vu_negate(back, back);
    build_half_angle_quaternion(rotation, axis, back);
    func_0020BF40(effect->body, rotation);
    if (effect->trail != 0) {
        func_0020BF40(effect->trail, rotation);
        if (effect->flash != 0) {
            func_0020C220(effect->flash, effect->previous, 0);
            func_0020BF40(effect->flash, rotation);
        }
    }
}

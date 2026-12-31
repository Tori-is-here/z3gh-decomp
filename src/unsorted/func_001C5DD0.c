#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Actor Actor;

typedef struct Body {
    u8 unknown_00[0x10];
    f32 radius;
    f32 low_radius;
    f32 radii[22];
} Body;

struct Actor {
    u8 unknown_00[0x80];
    Vector4 position;
    Vector4 last_position;
    u8 unknown_A0[0x5B0];
    Vector4 bones[22];
    u8 unknown_7B0[0x404];
    Body *body;
    u8 unknown_BB8[0xF4];
    s16 action;
    u8 unknown_CAE[0x6A6];
    Actor *opponent;
    u8 unknown_1358[0x6AC];
    f32 speed;
};

extern void apply_character_animation_constraint_transform(Actor *, s32);
extern s32 func_001C5C20(Actor *, Actor *, Vector4 *);
extern f32 squared_distance_between_xyz_points(const Vector4 *, const Vector4 *);
extern void shift_character_animation_pair_along_direction(Actor *, Vector4 *, f32);

static inline f32 get_root(f32 value)
{
    asm volatile {
        sqrt.s value, value
    }
    return value;
}

static inline void vu_interpolate(float amount, Vector4 *dst, Vector4 *a, Vector4 *b)
{
    unsigned int bits;
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 bits, amount
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_copy4(Vector4 *dst, Vector4 *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_subtract4(Vector4 *dst, Vector4 *a, Vector4 *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

/* Pushes two fighters apart until their bodies no longer overlap. */
void func_001C5DD0(Actor *actor, Actor *other)
{
    Body *own;
    Body *theirs;
    s32 count = 0;
    s32 is_moved = 0;
    Vector4 direction;
    Vector4 second;
    Vector4 first;
    s32 i;
    f32 reach;
    Vector4 *a;
    Vector4 *b;
    f32 distance;
    f32 extra;
    if (other == 0)
        other = actor->opponent;
    a = &first;
    b = &second;
    own = actor->body;
    theirs = other->body;
    apply_character_animation_constraint_transform(actor, 1);
    apply_character_animation_constraint_transform(other, 1);
    count += func_001C5C20(actor, other, a);
    count += func_001C5C20(other, actor, b);
    vu_subtract4(&direction, b, a);
    reach = own->radius + theirs->radius;
    for (i = 1; i <= 8; i++) {
        vu_interpolate(0.125f * i, a, &actor->last_position, &actor->position);
        vu_copy4(b, &other->position);
        distance = squared_distance_between_xyz_points(a, b);
        if (reach * reach <= distance)
            break;
        shift_character_animation_pair_along_direction(actor, &direction,
                                                       0.5f * (reach - get_root(distance)));
        apply_character_animation_constraint_transform(actor, 1);
        apply_character_animation_constraint_transform(other, 1);
        is_moved = 1;
    }
    extra = 0.0f;
    extra += 2.0f * actor->speed;
    extra += 2.0f * other->speed;
    reach = extra + (own->radius + theirs->low_radius);
    for (i = 1; i <= 8; i++) {
        vu_interpolate(0.125f * i, a, &actor->last_position, &actor->position);
        vu_copy4(b, &other->position);
        b->v[1] -= 1.2f * theirs->radius;
        distance = squared_distance_between_xyz_points(a, b);
        if (reach * reach <= distance)
            break;
        shift_character_animation_pair_along_direction(actor, &direction,
                                                       0.5f * (reach - get_root(distance)));
        apply_character_animation_constraint_transform(actor, 1);
        apply_character_animation_constraint_transform(other, 1);
        is_moved = 1;
    }
    vu_copy4(a, &actor->position);
    a->v[1] -= 1.4f * own->radius;
    vu_copy4(b, &other->position);
    reach = extra + (own->low_radius + theirs->radius);
    distance = squared_distance_between_xyz_points(a, b);
    if (!(reach * reach <= distance)) {
        shift_character_animation_pair_along_direction(actor, &direction,
                                                       0.5f * (reach - get_root(distance)));
        apply_character_animation_constraint_transform(actor, 1);
        apply_character_animation_constraint_transform(other, 1);
        is_moved = 1;
    }
    vu_copy4(a, &actor->position);
    a->v[1] -= 1.2f * own->radius;
    vu_copy4(b, &other->position);
    b->v[1] -= 1.2f * theirs->radius;
    reach = own->low_radius + theirs->low_radius;
    distance = squared_distance_between_xyz_points(a, b);
    if (!(reach * reach <= distance)) {
        shift_character_animation_pair_along_direction(actor, &direction,
                                                       0.5f * (reach - get_root(distance)));
        is_moved = 1;
    }
    apply_character_animation_constraint_transform(actor, 8);
    apply_character_animation_constraint_transform(other, 8);
    distance = squared_distance_between_xyz_points(&actor->bones[3], &other->bones[3]);
    if (!(25.0f <= distance)) {
        shift_character_animation_pair_along_direction(actor, &direction, 0.5f * (5.0f - get_root(distance)));
        is_moved = 1;
    }
    if (is_moved) {
        apply_character_animation_constraint_transform(actor, -1);
        apply_character_animation_constraint_transform(other, -1);
    }
    if (count < 2)
        return;
    {
        s32 i;
        f32 scale = 0.75f;
        f32 step = 0.05f;
        if ((actor->action == 9 || actor->action == 11) && (other->action == 9 || other->action == 11))
            step = scale = 0.9f;
        for (i = 1; i < 22; i++) {
            if (!(theirs->radii[i] <= 0.0f)) {
                s32 is_hit = 0;
                s32 j;
                b = &other->bones[i];
                for (j = 0; j < 22; j++) {
                    if (!(own->radii[j] <= 0.0f)) {
                        a = &actor->bones[j];
                        if (is_hit)
                            apply_character_animation_constraint_transform(actor, 1 << j);
                        reach = scale * (own->radii[j] + theirs->radii[i]);
                        distance = squared_distance_between_xyz_points(a, b);
                        if (!(reach * reach <= distance)) {
                            f32 amount = 0.5f * (reach - get_root(distance));
                            amount *= step;
                            shift_character_animation_pair_along_direction(actor, &direction, amount);
                            is_hit = 1;
                        }
                    }
                }
                if (is_hit) {
                    apply_character_animation_constraint_transform(actor, -1);
                    apply_character_animation_constraint_transform(other, -1);
                }
            }
        }
    }
}

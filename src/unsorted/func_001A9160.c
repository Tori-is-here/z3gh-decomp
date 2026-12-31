#include "m2c_prelude.h"
#include "vu_inline.h"
#include <math.h>

#define CLAMP(x, low, high) ((x) > (high) ? (high) : (x) < (low) ? (low) : (x))

typedef struct Character {
    u8 unknown_0000[0xCAC];
    s16 state;
    u8 unknown_0CAE[0x1382];
} Character;

typedef struct View {
    f32 position[4];
    f32 target[4];
    u8 unknown_20[0x10];
    f32 roll;
    f32 angle;
    s32 flags;
    u8 unknown_3C[0xC];
} View;

typedef struct Camera {
    f32 points[2][4];
    u8 unknown_020[0x20];
    f32 speeds[2][4];
    u8 unknown_060[0x90];
    View view;
    f32 time;
    u8 unknown_13C[0x10];
    s32 hit_count;
    f32 free_time;
} Camera;

typedef struct Battle {
    u8 unknown_0000[0xA0];
    Camera camera;
    u8 unknown_01F4[0x63C];
    Character characters[2];
    u8 unknown_4890[0x409C];
    s32 is_paused;
    f32 time_step;
} Battle;

typedef struct Contact {
    f32 position[4];
    f32 normal[4];
    u8 unknown_20[0x10];
} Contact;

extern Battle *g_render_data_base;
extern Contact *D_004279CC;
extern const f32 D_003DF420[4];
extern f32 dot_product_xyz(const void *, const void *);
extern f32 length_xyz(const void *);
extern f32 normalize_vector3_in_place(void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern void scale_vector4(void *, const void *, f32);
extern f32 squared_distance_between_xyz_points(const void *, const void *);
extern f32 squared_length_xyz(const void *);
extern s32 func_00200A80(void *, void *);
extern f32 func_00200FE0(f32, f32);

static inline void add(void *b, void *a, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void subtract(void *b, void *a, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void cross(void *b, void *a, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}

static inline void copy(void *a, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(out)
    }
}

static inline void mix(void *first, void *second, f32 amount, void *out)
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

static inline void limit_length(f32 *position, f32 *center, f32 length, f32 *direction)
{
    subtract(center, position, direction);
    if (squared_length_xyz(direction) > length * length) {
        scale_normalize_xyz_copy_and_return_length(length, direction, direction);
        add(direction, center, position);
    }
}

/* Keeps the camera beside the two fighters and moves it around walls. */
void func_001A9160(void)
{
    Battle *battle = g_render_data_base;
    Camera *camera = &battle->camera;
    f32 *first = camera->points[0];
    f32 *second;
    f32 *first_speed;
    f32 *second_speed;
    Character *characters = battle->characters;
    View *view = &camera->view;
    f32 center[4];
    f32 position[4];
    f32 target[4];
    f32 across[4];
    f32 side[4];
    f32 direction[4];
    f32 move_rate;
    f32 turn_rate;
    f32 distance;
    f32 first_length;
    f32 second_length;
    f32 height;
    f32 old_height;
    f32 new_height;
    f32 ratio;
    f32 first_dot;
    s32 count;

    if (battle->is_paused)
        return;
    first_speed = camera->speeds[0];
    second_speed = camera->speeds[1];
    second = camera->points[1];
    if (view->roll) {
        ratio = camera->time <= 0.0f ? 1.0f : camera->time / 15.0f;
        ratio = 1.0f < ratio ? 1.0f : ratio;
        view->roll *= 1.0f - ratio;
        view->flags |= 1;
    }
    if (camera->time <= 0.0f) {
        camera->hit_count = 0;
        turn_rate = move_rate = 1.0f;
        camera->free_time = 30.0f;
    } else if (characters[0].state == 11 || characters[1].state == 11) {
        move_rate = 0.1f;
        turn_rate = 0.25f;
    } else {
        move_rate = 0.08f;
        turn_rate = 0.2f;
    }
    mix(first, second, 0.5f, center);
    subtract(first, second, across);
    subtract(view->position, view->target, side);
    across[1] = 0.0f;
    side[1] = 0.0f;
    cross(side, across, side);
    ratio = camera->time <= 0.0f ? 1.0f : side[1] > 0.0f ? 1.0f : -1.0f;
    direction[0] = 0.0f;
    direction[1] = ratio;
    direction[2] = 0.0f;
    direction[3] = 1.0f;
    cross(direction, across, side);
    side[1] = 0.0f;
    normalize_vector3_in_place(side);
    distance = normalize_vector3_in_place(across);
    distance = 20.0f + (distance > 20.0f ? distance : 20.0f);
    copy(center, target);
    scale_vector4(position, side, distance);
    add(center, position, position);
    for (count = 0; count < 5; count++) {
        f32 end[4];
        f32 start[4];
        s32 hits;
        s32 best;
        s32 found;
        s32 i;
        f32 best_dot;
        f32 dot;
        Contact *contacts;

        subtract(center, position, direction);
        normalize_vector3_in_place(direction);
        scale_vector4(start, direction, distance > 75.0f ? distance : 75.0f);
        add(center, start, start);
        scale_vector4(end, direction, distance);
        subtract(end, center, end);
        hits = func_00200A80(end, start);
        contacts = D_004279CC;
        best = -1;
        best_dot = 0.0f;
        found = 0;
        for (i = 0; i < hits; i++) {
            dot = dot_product_xyz(contacts[i].normal, direction);
            if (dot <= 0.0f && (best == -1 || best_dot > dot)) {
                best = i;
                best_dot = dot;
            }
        }
        if (best >= 0) {
            f32 tangent[4];
            f32 old_position[4];
            f32 old_direction[4];
            Contact *contact;

            tangent[0] = D_003DF420[0];
            tangent[1] = D_003DF420[1];
            tangent[2] = D_003DF420[2];
            tangent[3] = D_003DF420[3];
            if (count == 0) {
                copy(view->position, old_position);
                old_position[1] = center[1];
                subtract(center, old_position, old_direction);
                normalize_vector3_in_place(old_direction);
            }
            contact = &contacts[best];
            cross(tangent, contact->normal, tangent);
            dot = dot_product_xyz(tangent, direction);
            if (count != 0)
                dot = first_dot;
            else
                first_dot = dot;
            if (dot < 0.0f)
                vu_negate(tangent, tangent);
            dot = squared_distance_between_xyz_points(position, contact->position);
            if (dot < distance * distance) {
                scale_vector4(tangent, tangent, distance - sqrtf(dot));
                add(tangent, contact->position, position);
            }
            limit_length(position, center, distance, direction);
            if (count == 0) {
                f32 length;

                subtract(center, position, direction);
                length = normalize_vector3_in_place(direction);
                dot = dot_product_xyz(direction, across);
                if (dot * dot_product_xyz(across, old_direction) < 0.0f) {
                    length = 150.0f - length;
                    scale_vector4(direction, contact->normal, length > 0.0f ? length : 0.0f);
                    add(direction, old_position, position);
                }
                limit_length(position, center, distance, direction);
            }
            found = 1;
        }
        if (!found)
            break;
    }
    if (count != 0)
        camera->free_time = 0.0f;
    camera->hit_count = count;
    camera->free_time += battle->time_step;
    if (camera->free_time < 30.0f)
        move_rate *= 0.4f + 0.6f * (camera->free_time / 30.0f);
    subtract(first, position, direction);
    direction[1] = 0.0f;
    first_length = length_xyz(direction);
    subtract(second, position, direction);
    direction[1] = 0.0f;
    second_length = length_xyz(direction);
    if (first_length > 1.5f * second_length || second_length > 1.5f * first_length)
        height = (first_length < second_length ? first : second)[1] - center[1];
    else if (first[1] > second[1])
        height = 1.5f * (first[1] - center[1]);
    else
        height = 1.5f * (second[1] - center[1]);
    position[1] += height;
    {
        f32 old_offset[4];
        f32 new_offset[4];

        subtract(target, view->position, old_offset);
        subtract(target, position, new_offset);
        old_height = old_offset[1];
        new_height = new_offset[1];
        old_offset[1] = 0.0f;
        new_offset[1] = 0.0f;
        first_length = length_xyz(old_offset);
        second_length = length_xyz(new_offset);
        mix(old_offset, new_offset, move_rate, old_offset);
        scale_normalize_xyz_copy_and_return_length(
            first_length * (1.0f - move_rate) + second_length * move_rate, old_offset, old_offset);
        if (camera->time > 0.0f)
            move_rate *= 0.5f;
        old_offset[1] = old_height * (1.0f - move_rate) + new_height * move_rate;
        add(target, old_offset, position);
    }
    if (count != 0) {
        f32 first_offset[4];
        f32 second_offset[4];

        subtract(first, position, first_offset);
        first_offset[1] = 0.0f;
        subtract(second, position, second_offset);
        second_offset[1] = 0.0f;
        first_length = length_xyz(first_offset);
        second_length = length_xyz(second_offset);
        if (first_length < second_length)
            ratio = 0.5f - 0.25f * (second_length / first_length - 1.0f);
        else
            ratio = 0.5f + 0.25f * (first_length / second_length - 1.0f);
        ratio = CLAMP(ratio, 0.3f, 0.7f);
    } else {
        first_length = 0.001f + length_xyz(first_speed);
        second_length = 0.001f + length_xyz(second_speed);
        if (first_length > second_length)
            ratio = 0.5f - 0.5f * (first_length / second_length - 1.0f);
        else
            ratio = 0.5f + 0.5f * (second_length / first_length - 1.0f);
        ratio = CLAMP(ratio, 0.45f, 0.55f);
    }
    mix(first, second, ratio, target);
    mix(view->target, target, turn_rate, target);
    height = 5.0f + func_00200FE0(position[0], position[2]);
    if (height > position[1])
        position[1] = height;
    copy(position, view->position);
    view->flags |= 1;
    copy(target, view->target);
    view->flags |= 1;
    view->angle = 0.7853982f;
}

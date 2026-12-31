#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Actor Actor;

struct Actor {
    u8 unknown_0000[0xD0];
    f32 velocity[3];
    f32 unknown_00DC;
    Vector4 throw_velocity;
    u8 unknown_00F0[0x10];
    Vector4 contact;
    Vector4 normal;
    u8 unknown_0120[0x530];
    Vector4 center;
    u8 unknown_0660[0x654];
    s16 is_front;
    s16 step;
    u8 unknown_0CB8[0x698];
    s32 index;
    Actor *opponent;
    u8 unknown_1358[0x44C];
    s32 heading;
    u8 unknown_17A8[4];
    s32 phase;
    s32 angle;
    u8 unknown_17B4[4];
    s32 turn;
    u8 unknown_17BC[0x58];
    f32 speed_y;
    f32 speed_x;
    u8 unknown_181C[6];
    s16 was_front;
    u8 unknown_1824[8];
    f32 distance;
    u8 unknown_1830[8];
    s32 throw_pitch;
    s32 throw_angle;
    s8 side;
    s8 unknown_1841;
    s8 is_flat;
    s8 place;
    s32 event;
    u8 unknown_1848[0x224];
    s32 sound;
    u8 unknown_1A70[0x588];
    s8 state;
    u8 unknown_1FF9[2];
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004;
    u8 unknown_2005;
    s8 unknown_2006;
    u8 unknown_2007[0xC];
    s8 unknown_2013;
    u8 unknown_2014[0x1C];
};

typedef struct Render {
    u8 unknown_0000[0x7EA];
    s16 flags;
    u8 unknown_07EC[0x44];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x68];
    s16 is_demo;
    u8 unknown_8986[0x168];
    s8 is_running;
} Render;

typedef struct Contact {
    Vector4 position;
    Vector4 normal;
    s32 kind;
    s32 place;
    s32 event;
    s32 sound;
} Contact;

extern Render *g_render_data_base;
extern s32 g_scene_resource_context_clear_target[];
extern void (*D_0041FB10[])(Actor *);
extern void (*D_0041FB20[])(Actor *);
extern void (*D_0041FB28[])(Actor *);
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void apply_character_animation_constraint_transform(Actor *, s32);
extern void update_character_animation_heading(Actor *, s32, f32);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void func_0013BFB0(s32);
extern f32 normalize_vector3_in_place(f32 *);
extern s32 func_00201910(void *, void *, void *);
extern f32 dot_product_xyz(const f32 *, const f32 *);
extern f32 query_collision_height(f32, f32, s32);
extern f32 length_xyz(const void *);
extern f32 atan2f(f32, f32);
extern void record_character_animation_status_event(s32, Actor *);
extern f32 scale_normalize_xyz_copy_and_return_length(void *, f32, const void *);

static inline void vu_sum(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_difference(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline f32 absolute(f32 value)
{
    return value < 0.0f ? -value : value;
}

static inline f32 at_least(f32 value, f32 low)
{
    if (!(low <= value))
        value = low;
    return value;
}

static inline s32 is_running(Render *render)
{
    s32 result = 1;
    if (render->is_demo != 0 && render->is_running == 0)
        result = 0;
    return result;
}

static inline void start_action(Actor *actor, void (**action)(Actor *))
{
    actor->unknown_2004 = 1;
    actor->unknown_1FFB = 1;
    actor->step = 0;
    actor->unknown_2006 = 0;
    action[0](actor);
    record_character_animation_status_event(1, actor);
}

static inline void set_offset(f32 *offset, f32 distance)
{
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = distance;
    offset[3] = 1.0f;
}

static inline void place_target(Actor *actor, Vector4 *target, Vector4 *offset, Vector4 *origin,
                                Contact *result)
{
    vu_difference(origin, &result->position, offset);
    scale_normalize_xyz_copy_and_return_length(offset, actor->distance, offset);
    vu_sum(offset, origin, target);
}

/* Moves a fighter who was thrown or blown away: looks ahead for collisions, then bounces, hits a wall or
 * flies on. */
void func_001C1430(Actor *actor, s32 kind)
{
    Render *render = g_render_data_base;
    Vector4 origin;
    Vector4 target;
    Vector4 start;
    Vector4 end;
    s32 sides[6] = {1, 0, 1, 4, 3, 5};
    Vector4 offset;
    Vector4 direction;
    Contact result;
    s32 is_blocked;
    s32 is_behind;
    s32 i;

    apply_character_animation_constraint_transform(actor, 1);
    apply_character_animation_constraint_transform(actor->opponent, 1);
    update_character_animation_heading(actor, 0, 0.000001f);
    update_character_animation_heading(actor->opponent, 0, 0.000001f);
    is_behind = is_phase_in_window_centered_at_180(actor->phase, 180.0f);
    if (is_behind) {
        actor->is_front = 1;
        actor->side = sides[actor->side];
    } else {
        actor->is_front = 0;
    }
    vu_copy(&origin, &actor->center);
    actor->is_flat = 0;
    switch (kind) {
    case 0:
        set_offset(offset.v, actor->distance);
        save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y(
            (u16)(actor->throw_angle + (actor->opponent->angle + actor->opponent->turn)));
        func_0013BFB0(actor->throw_pitch);
        vu_transform_direction(&offset, &offset);
        vu_restore_transform();
        break;
    case 2:
        set_offset(offset.v, actor->distance);
        save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y((u16)(actor->opponent->angle + actor->throw_angle));
        func_0013BFB0(actor->throw_pitch);
        vu_transform_direction(&offset, &offset);
        vu_restore_transform();
        break;
    case 1:
        vu_copy(&offset, &actor->throw_velocity);
        offset.v[1] *= 0.35f;
        scale_normalize_xyz_copy_and_return_length(&offset, actor->distance, &offset);
        if (absolute(offset.v[1]) < 1.7f)
            offset.v[1] = 0.0f;
        actor->is_flat = 1;
        break;
    }
    vu_sum(&offset, &origin, &target);
    result.event = 0;
    is_blocked = 0;
    i = 0;
    for (;;) {
        Vector4 reach;
        s32 count;
        f32 facing;
        f32 height;

        i++;
        if (i > 4) {
            is_blocked = 1;
            break;
        }
        vu_difference(&origin, &target, &direction);
        normalize_vector3_in_place(direction.v);
        scale_normalize_xyz_copy_and_return_length(&reach, 20.0f, &direction);
        vu_difference(&reach, &origin, &start);
        vu_sum(&reach, &target, &end);
        count = func_00201910(&result, &start, &end);
        facing = dot_product_xyz((f32 *)&result.normal, direction.v);
        if (!is_running(render))
            break;
        if (count <= 0)
            break;
        if (!(facing < 0.0f))
            break;
        height = 9.0f + query_collision_height(result.position.v[0], result.position.v[2], 0);
        if (result.position.v[1] < height) {
            result.position.v[1] = height;
            place_target(actor, &target, &offset, &origin, &result);
        } else {
            f32 rise = actor->center.v[1] - result.position.v[1];
            f32 limit;

            vu_subtract(&offset, &result.position, &actor->opponent->center);
            offset.v[1] = 0.0f;
            limit = at_least(0.6f * length_xyz(&offset) - 15.0f, 0.0f);
            if (!(absolute(rise) <= 5.0f + limit)) {
                if (!(rise <= 0.0f))
                    limit = -limit;
                rise += limit;
                result.position.v[1] += rise;
                place_target(actor, &target, &offset, &origin, &result);
            } else {
                is_blocked = 1;
                break;
            }
        }
    }
    if ((result.event == 0 || g_scene_resource_context_clear_target[0] != 0) &&
        (actor->state == -1 || actor->opponent->state == -1 || actor->unknown_2013 == 1)) {
        f32 angle;

        normalize_vector3_in_place(direction.v);
        actor->was_front = actor->is_front;
        actor->is_front = 1;
        actor->speed_x = 0.03f * actor->distance;
        actor->speed_y = 3.0f * direction.v[1];
        angle = atan2f(direction.v[0], direction.v[2]);
        if (is_behind)
            actor->speed_x = -actor->speed_x;
        start_action(actor, D_0041FB10);
        if (is_behind)
            angle += 3.1415927f;
        actor->heading = ((s32)(65536.0f * (angle / 6.2831855f)) + 0x8000) & 0xFFFF;
        {
            struct {
                f32 x, y, z, w;
            } forward = {0.0f, 0.0f, -1.0f, 1.0f};

            Vector4 push;

            save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
            rotate_loaded_vu_matrix_pair_about_y(actor->heading);
            vu_transform_direction(&forward, &forward);
            vu_restore_transform();
            actor->velocity[0] = forward.x;
            actor->velocity[2] = forward.z;
            vu_copy(&push, actor->velocity);
            push.v[1] = 0.0f;
            scale_normalize_xyz_copy_and_return_length(&push, actor->speed_x, &push);
            actor->velocity[0] = push.v[0];
            actor->velocity[2] = push.v[2];
        }
    } else if (is_blocked) {
        Actor *other;

        scale_normalize_xyz_copy_and_return_length(actor->velocity, 3.0f, &direction);
        vu_copy(&actor->contact, &result.position);
        vu_copy(&actor->normal, &result.normal);
        actor->unknown_2004 = 1;
        actor->unknown_1FFB = 1;
        actor->step = 0;
        actor->unknown_2006 = 0;
        actor->side = actor->is_front;
        D_0041FB28[0](actor);
        record_character_animation_status_event(1, actor);
        other = actor->opponent;
        if (other->place < 0 && (result.kind == 2 || result.kind == 3) && !(render->flags & 2)) {
            s32 i;

            actor->place = result.place;
            actor->event = result.event;
            actor->sound = result.sound;
            other->sound = result.sound;
            for (i = 0; i < render->count; i++) {
                if (actor->index != i && render->actors[i].state != -1)
                    render->actors[i].state = 0;
            }
        } else {
            actor->event = 0;
            actor->place = -1;
            actor->sound = 0;
            actor->opponent->sound = 0;
        }
    } else {
        scale_normalize_xyz_copy_and_return_length(actor->velocity, 3.0f, &direction);
        start_action(actor, D_0041FB20);
    }
}

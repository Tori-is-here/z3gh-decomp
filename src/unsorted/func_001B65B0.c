#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Size {
    u8 unknown_00[0x10];
    f32 radius;
} Size;

typedef struct Actor {
    u8 unknown_0000[0x40];
    Vector position;
    u8 unknown_0050[0x600];
    Vector center;
    u8 unknown_0660[0x510];
    s32 motion;
    u8 unknown_0B74[0x30];
    s32 rule;
    u8 unknown_0BA8[0xC];
    Size *size;
    u8 unknown_0BB8[0xEC];
    f32 rate;
    f32 unknown_0CA8;
    s16 state;
    s16 previous_state;
    s16 repeats;
    u16 mask;
    s16 is_special;
    s16 unknown_0CB6;
    f32 time;
    u8 unknown_0CBC[0x1];
    s8 is_plain;
    u8 unknown_0CBE[0x692];
    s32 side;
    struct Actor *opponent;
    u8 unknown_1358[0x8];
    u8 queue[0x10];
    u8 unknown_1370[0x4B0];
    s16 unknown_1820;
    u8 unknown_1822[0x46];
    s32 step;
    u8 unknown_186C[0x1D8];
    f32 unknown_1A44;
    u8 unknown_1A48[0x5B1];
    s8 is_flying;
    u8 unknown_1FFA[0x3];
    s8 unknown_1FFD;
    u8 unknown_1FFE[0x5];
    s8 unknown_2003;
    s8 unknown_2004;
    u8 unknown_2005[0x7];
    s8 unknown_200C;
    u8 unknown_200D[0x3];
    s8 is_first;
    s8 is_second;
} Actor;

typedef struct Message {
    s32 unknown_00[3];
    s32 kind, side;
    s32 unknown_14[7];
} Message;

extern u8 g_mode_vu_render_state_context_003A7000[];
extern s32 is_special_character_motion_variant(Actor *);
extern void func_0021A570(s32, Message *);
extern void set_character_animation_transform(Actor *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void func_0013C030(f32);
extern s32 func_00201910(void *, void *, void *);
extern void update_character_contact_query_state(Actor *, s32);
extern void apply_character_animation_constraint_transform(Actor *, s32);
extern void snapshot_character_animation_cached_state(Actor *);
extern void push_vu_register_state(Actor *);
extern void pop_vu_register_states(s32);
extern void invert_affine_matrix_or_current_vu_transform(void *);
extern void reset_character_animation_action_state(Actor *);
extern void update_character_animation_heading(Actor *, s32, f32);
extern s32 lookup_character_animation_transition_rule(Actor *, s32);
extern void reset_character_animation_request_state(Actor *);
extern void func_001D97E0(Actor *);
extern void release_character_animation_rpc_state_if_active(Actor *);
extern void func_001B25E0(s32, f32, f32);
extern void func_001AD910(void *);
extern void func_001DE180(Actor *, s32);
extern void add_character_status_property_value(Actor *, s32, s32);
extern void set_character_status_property_value_if_valid(Actor *, s32, s32);

static inline void set_state(Actor *actor, s32 state)
{
    actor->previous_state = actor->state;
    actor->state = state;
    if (actor->previous_state == actor->state)
        actor->repeats++;
    else
        actor->repeats = 0;
}

static inline void set_mask(Actor *actor)
{
    switch (actor->state) {
    case 0:
        actor->mask = 1;
        break;
    case 1:
        actor->mask = 2;
        break;
    case 4:
        actor->mask = 4;
        break;
    case 5:
        actor->mask = 8;
        break;
    case 6:
        actor->mask = 0x10;
        break;
    case 7:
    case 8:
        actor->mask = 0x20;
        break;
    case 9:
        actor->mask = 0x40;
        break;
    case 11:
        actor->mask = 0x80;
        break;
    default:
        actor->mask = 0;
        break;
    }
    if (actor->is_first)
        actor->mask |= 0x8000;
    if (actor->is_second)
        actor->mask |= 0x4000;
}

static inline f32 to_radians(f32 degrees)
{
    return 3.1415927f * (2.0f * degrees) / 360.0f;
}

static inline void turn(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(dst)
    }
}

static inline void place_behind(Actor *actor)
{
    Vector start;
    Vector end;
    Vector offset;
    Vector turned;
    s32 number, i;

    vu_subtract(&offset, &actor->opponent->center, &actor->center);
    offset.y = 0.0f;
    scale_normalize_xyz_copy_and_return_length(actor->size->radius + actor->opponent->size->radius, &offset,
                                               &offset);
    {
        f32 angles[7] = {0.0f, 45.0f, -45.0f, 90.0f, -90.0f, 135.0f, -135.0f};
        u8 hit[0x30];

        number = 0;
        vu_copy(&start, &actor->opponent->center);
        start.y = actor->center.y;
        for (i = 0; i < 7; i++, number++) {
            save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
            func_0013C030(to_radians(angles[number]));
            turn(&offset, &turned);
            vu_restore_transform();
            vu_add(&end, &start, &turned);
            if (!func_00201910(hit, &start, &end))
                break;
        }
    }
    if (number <= 6) {
        actor->is_flying = actor->opponent->is_flying;
        vu_copy(&actor->position, &actor->opponent->center);
        vu_add(&actor->position, &actor->position, &turned);
        update_character_contact_query_state(actor, 0);
        if (!actor->is_flying) {
            actor->step = 8;
            set_character_animation_transform(actor);
        }
    }
}

static inline s32 is_left(Actor *actor)
{
    Vector point = {0.0f, 0.0f, 0.0f, 1.0f};

    push_vu_register_state(actor);
    invert_affine_matrix_or_current_vu_transform(NULL);
    vu_transform_point(&point, &point);
    pop_vu_register_states(1);
    return point.x < 0.0f;
}

void func_001B65B0(Actor *actor)
{
    s32 side = 0;
    s32 is_special;

    set_state(actor, 0x27);
    set_mask(actor);
    actor->is_special = is_special_character_motion_variant(actor);
    if (actor->is_special == 0) {
        Message message;

        message.kind = 0;
        message.side = actor->side;
        func_0021A570(14, &message);
        actor->step = 1;
        set_character_animation_transform(actor);
        place_behind(actor);
        apply_character_animation_constraint_transform(actor, -1);
        snapshot_character_animation_cached_state(actor);
    } else {
        actor->step = 1;
        set_character_animation_transform(actor);
        if (is_left(actor))
            side = 1;
    }
    actor->motion = side + 0xEC;
    if (actor->is_flying)
        actor->motion += 0x100;
    reset_character_animation_action_state(actor);
    actor->rate = 1.0f;
    actor->unknown_0CA8 = 0.0f;
    update_character_animation_heading(actor, 0, 1.0f);
    actor->time = 0.0f;
    actor->unknown_2003 = 0;
    actor->unknown_1FFD = 0;
    actor->unknown_1820 = 0;
    actor->unknown_0CB6 = 0;
    is_special = actor->is_special != 0;
    actor->unknown_2004 = is_special;
    actor->is_plain = is_special ^ 1;
    if (lookup_character_animation_transition_rule(actor, actor->rule) == 1)
        actor->unknown_1A44 *= 1.25f;
    reset_character_animation_request_state(actor);
    func_001D97E0(actor);
    release_character_animation_rpc_state_if_active(actor);
    func_001B25E0(0, 0.8f, 0.08f);
    func_001AD910(actor->queue);
    actor->opponent->unknown_200C = 1;
    func_001DE180(actor, 0);
    add_character_status_property_value(actor, 9, 1);
    set_character_status_property_value_if_valid(actor, 0x1F, 0);
}

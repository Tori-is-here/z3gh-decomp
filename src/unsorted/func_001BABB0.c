#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

typedef struct Actor {
    u8 unknown_0000[0x40];
    Vector4 position;
    u8 unknown_0050[0x80];
    Vector4 velocity;
    u8 unknown_00E0[0x44];
    f32 facing;
    u8 unknown_0128[0x54C];
    f32 foot_height;
    u8 unknown_0678[0x624];
    f32 rate;
    u8 unknown_0CA0[0xC];
    s16 state;
    u8 unknown_0CAE[6];
    s16 animation;
    s16 step;
    u8 unknown_0CB8[0x69C];
    struct Actor *partner;
    u8 unknown_1358[0x44C];
    s32 heading;
    u8 unknown_17A8[0x6C];
    f32 unknown_1814;
    f32 unknown_1818;
    u8 unknown_181C[6];
    s16 unknown_1822;
    f32 start_height;
    f32 height;
    f32 unknown_182C;
    f32 duration;
    f32 elapsed;
    u8 unknown_1838[8];
    s8 kind;
    s8 unknown_1841;
    u8 unknown_1842[6];
    f32 ground;
    u8 unknown_184C[0x7AC];
    s8 unknown_1FF8;
    s8 is_flying;
    s8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004;
    s8 unknown_2005;
    s8 unknown_2006;
    u8 unknown_2007[0x12];
    s8 unknown_2019;
} Actor;

extern u8 *g_render_data_base;
extern void (*D_0041FAD0[])(Actor *);
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern void scale_vector4(f32, void *, void *);
extern void apply_character_animation_constraint_transform(Actor *, s32);
extern void update_character_contact_query_state(Actor *, s32);
extern void update_character_animation_forward_vector(Actor *);
extern void record_character_animation_status_event(s32, Actor *);
extern f32 measure_maximum_context_planar_distance(s32);

static inline void set_state(Actor *actor, s32 state)
{
    actor->unknown_2004 = 1;
    actor->unknown_1FFB = 1;
    actor->step = 0;
    actor->unknown_2006 = 0;
    D_0041FAD0[state](actor);
    record_character_animation_status_event(1, actor);
}

static inline void move(Actor *actor, Vector4 *offset, f32 step, f32 scale)
{
    scale_vector4(scale * step, offset, &actor->velocity);
    vu_add(&actor->position, &actor->position, offset);
}

static inline void turn(Actor *actor)
{
    actor->kind = 1;
    actor->animation = 1;
    actor->heading = (actor->heading + 0x8000) & 0xFFFF;
}

static inline void turn_back(Actor *actor)
{
    actor->kind = 0;
    actor->animation = 0;
}

void func_001BABB0(Actor *actor)
{
    u8 *render = g_render_data_base;
    Vector4 offset;
    f32 rate = actor->elapsed / actor->duration;
    f32 remaining;
    f32 step = *(f32 *)(render + 0x8930) * actor->rate;
    f32 height;
    Actor *partner;

    rate = rate < 1.0f ? rate : 1.0f;
    remaining = actor->duration - actor->elapsed;
    advance_character_frame_state_with_unit_scale(actor, 0);
    actor->height = actor->start_height * (1.0f - rate * rate);
    move(actor, &offset, step, 1.0f);
    apply_character_animation_constraint_transform(actor, -1);
    update_character_contact_query_state(actor, 0);
    height = actor->height + actor->ground;
    if (actor->unknown_1841 != 1 && actor->position.y - actor->ground <= 15.0f)
        actor->position.y = actor->position.y < height ? actor->position.y : height;
    actor->elapsed += step;
    if (*(s32 *)(render + 0x8938) == 4) {
        partner = actor->partner;
        if (partner->state == 0x28)
            return;
        if (partner->state == 0xF && partner->unknown_2019 != 0)
            return;
    }
    if (actor->position.y <= 2.0f + actor->ground || actor->foot_height <= 2.0f + actor->ground) {
        actor->position.y = actor->ground;
        if (actor->kind == 5) {
            update_character_animation_forward_vector(actor);
            if (actor->facing >= 0.0f)
                turn_back(actor);
            else
                turn(actor);
        }
        if (rate >= 0.6f) {
            scale_vector4(0.75f, &actor->velocity, &actor->velocity);
            set_state(actor, 17);
        } else {
            set_state(actor, 23);
        }
    }
    if (!(remaining < 0.5f) || actor->position.y - actor->ground <= 15.0f) {
        if (*(s16 *)(render + 0x8984) != 0)
            return;
        if (measure_maximum_context_planar_distance(0) < 150.0f)
            return;
    }
    actor->is_flying = 1;
    if (actor->kind == 5) {
        update_character_animation_forward_vector(actor);
        if (actor->facing > 0.0f)
            turn_back(actor);
        else
            turn(actor);
    }
    if (actor->unknown_1FF8 <= -1) {
        actor->unknown_1822 = 0;
        actor->animation = 1;
        actor->unknown_1818 = 0.03f * (actor->unknown_182C * rate);
        actor->unknown_1814 = 3.0f * offset.y;
        set_state(actor, 16);
    } else {
        set_state(actor, 21);
    }
}

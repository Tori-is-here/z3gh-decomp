#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector4;

typedef struct Body {
    u8 unknown_00[0xC];
    f32 height;
} Body;

typedef struct Actor {
    u8 unknown_0000[0x40];
    Vector4 position;
    u8 unknown_0050[0x80];
    Vector4 velocity;
    u8 unknown_00E0[0x20];
    Vector4 contact;
    Vector4 normal;
    u8 unknown_0120[0x530];
    Vector4 foot;
    u8 unknown_0660[0x554];
    Body *body;
    u8 unknown_0BB8[0xE4];
    f32 rate;
    u8 unknown_0CA0[0xC];
    s16 state;
    s16 previous_state;
    u8 unknown_0CB0[4];
    s16 animation;
    s16 step;
    f32 frame;
    u8 unknown_0CBC[0x694];
    s32 slot;
    struct Actor *partner;
    u8 unknown_1358[0x4C];
    s16 unknown_13A4;
    u8 unknown_13A6[0xA];
    s32 timing;
    u8 unknown_13B4[0x3F0];
    s32 heading;
    u8 unknown_17A8[0x6C];
    f32 unknown_1814;
    f32 unknown_1818;
    u8 unknown_181C[6];
    s16 unknown_1822;
    u8 unknown_1824[0xC];
    f32 duration;
    u8 unknown_1834[0xC];
    s8 kind;
    s8 unknown_1841;
    s8 unknown_1842;
    s8 combo;
    s32 combo_value;
    f32 ground;
    u8 unknown_184C[0x1C];
    s32 unknown_1868;
    u8 unknown_186C[0x200];
    s32 unknown_1A6C;
    u8 unknown_1A70[0x588];
    s8 unknown_1FF8;
    s8 is_flying;
    s8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004;
    s8 unknown_2005;
    s8 unknown_2006;
    u8 unknown_2007[0xC];
    s8 unknown_2013;
} Actor;

typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 speed;
    u8 unknown_8934[4];
    s32 mode;
    s32 phase;
    s32 winner;
    u8 unknown_8944[0x40];
    s16 is_paused;
    u8 unknown_8986[2];
    s16 result;
} Render;

typedef struct Action {
    Actor *partner;
    Actor *actor;
    s32 value;
    s32 number;
    s32 (*start)(void *);
    void (*finish)(void *);
} Action;

extern Render *g_render_data_base;
extern s32 g_scene_resource_context_clear_target[];
extern void (*D_0041FB10[])(Actor *);
extern void (*D_0041FB24[])(Actor *);
extern void (*D_0041FB54[])(Actor *);
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern void scale_vector4(f32, void *, void *);
extern void apply_character_animation_constraint_transform(Actor *, s32);
extern void update_character_contact_query_state(Actor *, s32);
extern s32 query_character_animation_random_probability(Actor *);
extern void record_character_animation_status_event(s32, Actor *);
extern void func_001D97E0(Actor *);
extern s32 func_001B2B00(void *);
extern void func_001B27F0(void *);
extern void dispatch_character_action_callback(s32, void *);
extern void clear_collision_dispatch_flag_8(void);
extern void set_character_animation_transform(Actor *);
extern void apply_character_health_delta(Actor *, s32, s32);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern f32 dot_product_xyz(const void *, const void *);
extern void func_001D9C50(Actor *, void *);
extern void dispatch_collision_event_slot(s32, s32, void *, void *, s32);
extern void func_001EA470(s32, s32, s32, void *, f32, f32);
extern void add_character_status_property_value(Actor *, s32, s32);

static inline s32 is_in_time(s32 timing)
{
    if (timing == 0)
        return 0;
    if (timing < -5)
        return 0;
    if (timing > 10)
        return 0;
    return 1;
}

static inline void move(Actor *actor, f32 step)
{
    Vector4 offset;

    scale_vector4(step, &offset, &actor->velocity);
    vu_add(&actor->position, &actor->position, &offset);
}

static inline void dispatch_action(Actor *actor)
{
    Action action;

    action.partner = actor->partner;
    action.actor = actor;
    action.value = actor->combo_value;
    action.number = actor->combo;
    action.start = func_001B2B00;
    action.finish = func_001B27F0;
    dispatch_character_action_callback(4, &action);
}

static inline s32 is_match_over(Render *render, Actor *actor)
{
    s32 over = 0;

    if ((render->phase == 3 || render->phase == 1) && render->winner < 0)
        over = 1;
    if (g_scene_resource_context_clear_target[0] && actor->partner->unknown_1FF8 == -1)
        over = 1;
    return over;
}

static inline f32 get_height(Actor *actor)
{
    f32 top = actor->position.y + actor->body->height;

    return top - actor->ground;
}

static inline void cross_product(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(dst)
    }
}

static inline void hit_wall(Actor *actor)
{
    Vector4 direction;
    Vector4 normal;
    Vector4 cross;
    f32 facing;

    func_001D97E0(actor);
    actor->unknown_1868 = 1;
    set_character_animation_transform(actor);
    apply_character_health_delta(actor, 100, 0x6020);
    normalize_xyz_copy_and_return_length(&direction, &actor->velocity);
    normalize_xyz_copy_and_return_length(&normal, &actor->normal);
    facing = dot_product_xyz(&direction, &normal);
    if (actor->unknown_1FF8 <= -1 || !(facing <= -0.7f)) {
        actor->unknown_1FFB = 1;
        actor->unknown_1814 = 1.2f;
        actor->unknown_1818 = 1.2f;
        actor->unknown_1822 = actor->animation;
        cross_product(&normal, &direction, &cross);
        if (actor->kind)
            actor->unknown_1818 = -actor->unknown_1818;
        if (!(cross.y <= 0.0f))
            actor->heading = (actor->heading + 0x2AAA) & 0xFFFF;
        else
            actor->heading = (actor->heading - 0x2AAA) & 0xFFFF;
        {
            f32 height = get_height(actor);

            actor->is_flying = 1;
            if (height <= 25.0f)
                actor->is_flying = 0;
        }
        vu_add(&actor->position, &actor->position, &actor->contact);
        vu_subtract(&actor->position, &actor->position, &actor->foot);
        apply_character_animation_constraint_transform(actor, -1);
        actor->animation = 1;
        actor->unknown_1822 = actor->kind != 0;
        actor->unknown_2004 = 1;
        actor->unknown_1FFB = 1;
        actor->step = 0;
        actor->unknown_2006 = 0;
        D_0041FB10[0](actor);
        record_character_animation_status_event(1, actor);
    } else {
        actor->animation = actor->kind != 0;
        actor->unknown_2004 = 1;
        actor->unknown_1FFB = 1;
        actor->step = 0;
        actor->unknown_2006 = 0;
        D_0041FB54[0](actor);
        record_character_animation_status_event(1, actor);
    }
    func_001D9C50(actor, NULL);
    dispatch_collision_event_slot(actor->slot, 7, &actor->contact, &actor->normal, 0);
    func_001EA470(1, 0x2D, 0, NULL, 0.0f, 1.0f);
    add_character_status_property_value(actor, 0x13, 1);
}

void func_001BA120(Actor *actor)
{
    Render *render = g_render_data_base;
    f32 step = render->speed * actor->rate;

    advance_character_frame_state_with_unit_scale(actor, 0);
    if (!(actor->frame <= 0.0f)) {
        move(actor, step);
        apply_character_animation_constraint_transform(actor, -1);
    }
    update_character_contact_query_state(actor, 0);
    switch (actor->animation) {
    case 0:
        if (actor->unknown_1FF8 == -1 || actor->unknown_2013 > 0 || actor->previous_state == 43 ||
            actor->previous_state == 51) {
            actor->animation = -1;
            break;
        }
        actor->animation = 1;
    case 1: {
        s32 can_react;

        if (actor->duration - actor->frame < 5.0f) {
            actor->animation = -1;
            break;
        }
        if (actor->unknown_13A4 > -1) {
            can_react = is_in_time(actor->timing);
        } else {
            can_react = query_character_animation_random_probability(actor);
            if (can_react == 0)
                actor->animation = -1;
        }
        if (can_react != 0)
            actor->animation = 2;
        break;
    }
    case 2:
        if (actor->duration - actor->frame < 5.0f) {
            actor->is_flying = 1;
            actor->kind += 18;
            actor->animation = 0;
            actor->unknown_2004 = 1;
            actor->unknown_1FFB = 1;
            actor->step = 0;
            actor->unknown_2006 = 0;
            D_0041FB24[0](actor);
            record_character_animation_status_event(1, actor);
            actor->kind -= 18;
            func_001D97E0(actor);
            return;
        }
        break;
    }
    if (!(actor->duration < actor->frame))
        return;
    if (is_match_over(render, actor))
        func_001D97E0(actor);
    if (actor->combo >= 0 && render->is_paused == 0 && (render->mode == 4 || render->mode == 5)) {
        dispatch_action(actor);
        actor->combo = -1;
        if (render->result >= 0) {
            actor->combo_value = 0;
            actor->unknown_1A6C = 0;
            clear_collision_dispatch_flag_8();
            return;
        }
    }
    if (render->is_paused == 0 && actor->combo < 0) {
        hit_wall(actor);
    }
}

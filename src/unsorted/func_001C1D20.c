#include "m2c_prelude.h"
#include "vu_inline.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Attack {
    s16 damage;
    u16 reaction;
    s16 kind;
    s16 level;
    f32 speed;

    union {
        f32 rise;
        s16 throw_angles[2];
    } motion;
} Attack;

typedef struct Command {
    s32 flags;
    u8 unknown_04[0xC];
} Command;

typedef struct Input {
    u8 unknown_000[0x44];
    s16 pad;
    u8 unknown_046[0xA];
    s32 timing;
    u8 unknown_054[0x1A4];
    Command commands[32];
    s32 previous;
    s32 current;
} Input;

typedef struct Motion {
    u8 unknown_00[0x10];
    s32 flags;
} Motion;

typedef struct Item {
    u8 unknown_00[0x10];
    s16 level;
} Item;

typedef struct Actor {
    u8 unknown_0000[0xD0];
    Vector velocity;
    u8 unknown_00E0[0x50];
    Vector center;
    s32 unknown_0140;
    u8 unknown_0144[0x50C];
    Vector position;
    u8 unknown_0660[0x484];
    s16 unknown_0AE4;
    u8 unknown_0AE6[0x8A];
    s32 track;
    Motion *motion;
    u8 unknown_0B78[0x134];
    s16 state;
    u8 unknown_0CAE[6];
    s16 animation;
    s16 step;
    u8 unknown_0CB8[5];
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x692];
    s32 index;
    u8 unknown_1354[0xC];
    Input input;
    u8 unknown_1760[0x40];
    Item *item;
    u8 unknown_17A4[8];
    s32 phase;
    u8 unknown_17B0[0x44];
    struct Actor *attacker;
    Attack *attacks;
    s16 hit;
    s16 level;
    u16 buttons;
    u8 unknown_1802[2];
    f32 unknown_1804;
    f32 unknown_1808;
    u8 unknown_180C[4];
    f32 unknown_1810;
    f32 speed_y;
    f32 speed_x;
    u8 unknown_181C[6];
    s16 unknown_1822;
    u8 unknown_1824[8];
    f32 distance;
    u8 unknown_1830[8];
    s32 throw_pitch;
    s32 throw_angle;
    s8 side;
    u8 unknown_1841[0x27];
    s32 unknown_1868;
    u8 unknown_186C[0x67C];
    s32 unknown_1EE8;
    u8 unknown_1EEC[0x10C];
    s8 unknown_1FF8;
    s8 is_flying;
    s8 unknown_1FFA;
    s8 unknown_1FFB;
    s8 unknown_1FFC;
    s8 unknown_1FFD;
    u8 unknown_1FFE[3];
    s8 unknown_2001;
    u8 unknown_2002[2];
    s8 unknown_2004;
    s8 unknown_2005;
    s8 unknown_2006;
    u8 unknown_2007;
    s8 unknown_2008;
    u8 unknown_2009[7];
    s8 unknown_2010;
    u8 unknown_2011[2];
    s8 unknown_2013;
    u8 unknown_2014[7];
    s8 unknown_201B;
    u8 unknown_201C[4];
    s8 unknown_2020;
} Actor;

typedef struct Render {
    u8 unknown_0000[0x8938];
    s32 mode;
    u8 unknown_893C[0x48];
    s16 is_over;
    u8 unknown_8986[2];
    s16 result;
    u8 unknown_898A[0x2D];
    s8 unknown_89B7;
    u8 unknown_89B8[2];
    s8 unknown_89BA;
    u8 unknown_89BB[0x132];
    s8 unknown_8AED;
} Render;

typedef struct Burst {
    Vector *position;
    Vector *direction;
    s32 speed;
    s32 unknown_0C[9];
} Burst;

typedef struct Message {
    s32 values[4];
} Message;

typedef struct Action {
    Actor *attacker;
    Actor *actor;
    s32 value;
    s32 level;
    s32 (*start)(s32 *);
    s32 (*finish)(s32 *);
} Action;

extern Render *g_render_data_base;
extern s8 D_0041FD40[];
extern const s8 D_0041FD78[];
extern void (*const D_0041FB0C[])(Actor *);
extern void (*const D_0041FB10[])(Actor *);
extern void (*const D_0041FB14[])(Actor *);
extern void (*const D_0041FB34[])(Actor *);
extern void (*const D_0041FB38[])(Actor *);
extern void (*const D_0041FB68[])(Actor *);
extern void (*const D_0041FB6C[])(Actor *);
extern s32 try_dispatch_character_transition_action(Actor *);
extern s32 func_001D88E0(Actor *);
extern s32 try_begin_character_motion_response(Actor *, Actor *, u16);
extern s32 try_begin_character_motion_response_for_selector(Actor *, Actor *, s32, u16);
extern s32 func_001C3B10(Actor *);
extern s32 query_character_animation_mode_gate(Actor *, s32);
extern f32 get_fixed_character_motion_duration(Actor *);
extern void apply_character_animation_distance_delta(Actor *, s32, f32);
extern void apply_character_animation_value_delta(Actor *, f32, s32);
extern void record_character_animation_status_event(s32, Actor *);
extern f32 normalize_vector3_in_place(Vector *);
extern void func_0021A570(s32, Burst *);
extern void func_0022AA80(s32, Message *);
extern void reset_character_meta_control_state(Actor *);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern s32 evaluate_character_resource_selector(Actor *, s32);
extern s32 is_character_pair_motion_action_ready(Actor *);
extern void func_001AD8A0(Input *);
extern void func_001AD910(Input *);
extern s32 select_character_render_action_callback(Actor *);
extern s32 select_character_render_callback_from_animation_state(Actor *);
extern void add_character_status_property_value(Actor *, s32, s32);
extern s32 query_linked_character_animation_gate(Actor *);
extern s32 apply_character_health_delta(Actor *, s32, s32);
extern void func_001D9890(Actor *, u8, u8, f32);
extern void func_001EA470(s32, s32, s32, s32, f32, f32);
extern s32 enqueue_character_animation_word_and_report_duplicate(Actor *);
extern void apply_character_animation_mode_three_adjustment(Actor *);
extern void set_character_animation_transform(Actor *);
extern void func_001DE180(Actor *, s32);
extern void func_001DE540(Actor *);
extern void func_001C1430(Actor *, s32);
extern void func_001C0A90(Actor *, s32, s32, f32);
extern s32 is_selected_character_pair_value_below_bounds(Actor *);
extern s32 query_character_animation_mode_rate_gate(Actor *);
extern void update_character_meta_control_target(Actor *);
extern s32 func_001B2B00(s32 *);
extern s32 func_001B27F0(s32 *);
extern void dispatch_character_action_callback(s32, Action *);
extern u32 advance_pseudorandom_state(s32);

static inline f32 get_random_angle(void)
{
    return 3.14159265358979323846 * (f32)advance_pseudorandom_state(32) / 4294967294.0;
}

static inline void start_action(Actor *actor, void (*const *action)(Actor *))
{
    actor->unknown_2004 = 1;
    actor->unknown_1FFB = 1;
    actor->step = 0;
    actor->unknown_2006 = 0;
    action[0](actor);
    record_character_animation_status_event(1, actor);
}

static inline s32 can_respond(Actor *actor)
{
    if (actor->input.pad > -1)
        return func_001C3B10(actor);
    return query_character_animation_mode_gate(actor, 0);
}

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

static inline s32 can_block(Actor *actor)
{
    if (actor->input.pad > -1)
        return is_in_time(actor->input.timing);
    return query_linked_character_animation_gate(actor);
}

static inline s32 select_callback(Actor *actor)
{
    if (actor->input.pad > -1)
        return select_character_render_action_callback(actor);
    return select_character_render_callback_from_animation_state(actor);
}

static inline void show_block(Actor *actor, Actor *attacker)
{
    Burst burst;
    Vector direction;

    vu_subtract(&direction, &actor->position, &attacker->position);
    normalize_vector3_in_place(&direction);
    burst.position = &actor->center;
    burst.direction = &direction;
    burst.speed = 0;
    func_0021A570(8, &burst);
}

static inline void show_burst(Actor *actor, f32 speed)
{
    Vector direction;
    Burst burst;

    direction.x = get_random_angle();
    direction.y = get_random_angle();
    direction.z = get_random_angle();
    direction.w = 1.0f;
    normalize_vector3_in_place(&direction);
    burst.position = &actor->center;
    burst.direction = &direction;
    burst.speed = speed;
    func_0021A570(0, &burst);
}

static inline void send_message(s32 kind, Actor *actor)
{
    Message message;

    message.values[0] = actor->index;
    func_0022AA80(kind, &message);
}

static inline f32 take_damage(Actor *actor, Actor *attacker, s32 damage, s32 flags)
{
    f32 result = apply_character_health_delta(actor, damage, flags);

    func_001D9890(attacker, 0x80, 0x20, 3.0f);
    return result;
}

static inline void fall(Actor *actor)
{
    actor->speed_x = 0.3f * 0.85f;
    actor->speed_y = 0.9f * 0.95f;
    start_action(actor, D_0041FB10);
}

static inline void throw_back(Actor *actor, Attack *current, s32 attack)
{
    actor->unknown_1868 = 1;
    set_character_animation_transform(actor);
    if (actor->is_flying) {
        f32 speed = 1.5f * 0.85f;

        actor->animation = 1;
        actor->unknown_1822 = current->level != 0;
        actor->speed_x = speed;
        if (attack == 3)
            actor->speed_x = -speed;
        actor->speed_y = 0.0f;
        start_action(actor, D_0041FB10);
    } else {
        actor->animation = 1;
        actor->track = is_phase_in_window_centered_at_180(actor->phase, 180.0f) ? 0x22 : 0x23;
        actor->unknown_2004 = 1;
        actor->unknown_1FFB = 1;
        actor->unknown_2006 = 0;
        D_0041FB0C[0](actor);
        record_character_animation_status_event(1, actor);
        actor->unknown_1FFD = 1;
    }
}

static inline void mark_command(void *data)
{
    Input *input = data;

    if (input->current != input->previous)
        input->commands[input->current].flags |= 4;
}

static inline f32 with_default(f32 value, f32 other)
{
    return value == 0.0f ? other : value;
}

static inline void set_rise(Actor *actor, Attack *current)
{
    f32 rise = current->motion.rise;

    if (rise) {
        if (rise > 0.0f) {
            actor->unknown_1808 = rise;
        } else {
            actor->unknown_1808 = -rise;
            actor->unknown_1810 = -current->motion.rise;
        }
    }
}

static inline s32 get_clash(Actor *actor, s32 hit, s32 is_back)
{
    s32 result = -1;

    if (hit == 2) {
        result = 0;
        if (!is_back && actor->unknown_2013 == 0) {
            if (actor->input.pad > -1) {
                if (is_selected_character_pair_value_below_bounds(actor))
                    result = 1;
            } else if (query_character_animation_mode_rate_gate(actor)) {
                result = 1;
            }
        }
    }
    return result;
}

static inline void set_clash_track(Actor *actor, s32 track)
{
    actor->unknown_1868 = 1;
    set_character_animation_transform(actor);
    actor->track = track;
    if (actor->is_flying)
        actor->track += 0x100;
}

static inline void request_action(Actor *actor, Actor *attacker, Attack *current)
{
    Action action;
    s32 value = attacker->unknown_1EE8;

    action.attacker = attacker;
    action.value = value;
    action.actor = actor;
    action.level = current->level;
    action.start = func_001B2B00;
    action.finish = func_001B27F0;
    dispatch_character_action_callback(4, &action);
}

/* Handles a hit on a character: guards, counters and clashes first, then the damage and the reaction. */
s32 func_001C1D20(void *data)
{
    s32 can_counter;
    s32 hit;
    Render *render;
    Attack *current;
    s32 flags;
    s32 is_strong;
    Actor *actor;
    Actor *attacker;
    s32 attack;
    u16 buttons;
    s32 first_attack;
    s32 is_boosted;
    s32 is_back;
    s32 is_blocked;
    f32 strength;

    actor = data;
    render = g_render_data_base;
    attacker = actor->attacker;
    hit = actor->hit;
    buttons = actor->buttons;
    actor->unknown_2008 = 0;
    actor->buttons = 0;
    if (try_dispatch_character_transition_action(actor))
        return 0;
    if (attacker == NULL)
        return 0;
    actor->attacker = NULL;
    if (hit == 0)
        return 0;
    actor->hit = 0;
    if (render->is_over)
        return 0;
    render->unknown_8AED = 0;
    flags = 0;
    strength = 1.0f;
    is_strong = 0;
    is_boosted = 0;
    if (attacker->unknown_201B)
        flags |= 4;
    can_counter = func_001D88E0(actor);
    attack = -1;
    if (actor->unknown_2004)
        attack = D_0041FD40[actor->state];
    if (try_begin_character_motion_response(actor, attacker, buttons)) {
        if (can_respond(actor)) {
            apply_character_animation_distance_delta(actor, 8, get_fixed_character_motion_duration(actor));
            apply_character_animation_value_delta(actor, 100.0f, 0);
            apply_character_animation_distance_delta(attacker, 0, -200.0f);
            actor->animation = 0;
            start_action(actor, D_0041FB6C);
            return 0;
        }
    }
    if (attack <= -1) {
        show_block(actor, attacker);
        return 0;
    }
    reset_character_meta_control_state(NULL);
    actor->unknown_0CBD = 0;
    if (actor->input.pad <= -1 && g_render_data_base->unknown_89B7 != 3 &&
        g_render_data_base->unknown_89BA != 0 && attack == 0)
        attack = 1;
    if (actor->unknown_0AE4 & 0x40)
        attack = 2;
    if (attack != -1 && attack != 4 && is_phase_in_window_centered_at_180(actor->phase, 180.0f) &&
        !is_phase_in_window_centered_at_180(attacker->phase, 180.0f)) {
        if (attack != 2)
            attack = 3;
        flags |= 2;
    }
    if (attack == 1) {
        if (actor->state == 15) {
            if (actor->unknown_2006)
                flags |= 1;
        } else {
            flags |= 1;
        }
    }
    if (attacker->item != NULL && attacker->item->level > 0) {
        flags |= 0x8040;
        strength = 1.0f + 0.25f * (evaluate_character_resource_selector(attacker, attacker->item->level) - 1);
        strength = MAX(strength, 1.0f);
        is_boosted = 1;
        attacker->unknown_2020 = 1;
    }
    if (hit == 2) {
        if (is_character_pair_motion_action_ready(actor) <= 0)
            return 0;
        attack = 0;
    }
    is_back = flags & 2;
    if (is_back)
        func_001AD8A0(&actor->input);
    if (attack == 5) {
        if (select_callback(actor) != 1)
            attack = 0;
    }
    first_attack = attack;
    if (attacker->unknown_2001) {
        attack = D_0041FD78[attack];
        attacker->unknown_2001 = 0;
        is_strong = 1;
        first_attack = attack;
        strength *= 1.5f;
        add_character_status_property_value(attacker, 0x15, 1);
        record_character_animation_status_event(2, attacker);
    } else if (buttons & 0x20) {
        attack = D_0041FD78[attack];
    }
    if (!is_strong && hit != 2 &&
        try_begin_character_motion_response_for_selector(actor, attacker, attack, buttons)) {
        if (can_block(actor)) {
            apply_character_animation_distance_delta(actor, 8, 300.0f);
            apply_character_animation_distance_delta(attacker, 0, -200.0f);
            actor->animation = actor->unknown_0140;
            start_action(actor, D_0041FB68);
            return 0;
        }
        send_message(13, actor);
    }
    current = &actor->attacks[attack];
    if (can_counter) {
        if (is_strong)
            can_counter = 0;
        if (is_boosted)
            can_counter = 0;
        if (hit == 2)
            can_counter = 0;
        if (buttons & 0x20)
            can_counter = 0;
        if (current->kind == 2)
            can_counter = 0;
    }
    if (actor->state == 18) {
        strength = take_damage(actor, attacker, (f32)(current->damage / 2) * strength, 0x2028);
        if (actor->motion->flags & 1)
            actor->animation = 0;
        if (actor->motion->flags & 2)
            actor->animation = 1;
        if (actor->is_flying) {
            actor->unknown_1822 = actor->animation;
            actor->animation = 0;
            fall(actor);
        } else {
            actor->velocity.x = 0.0f;
            actor->velocity.y = 0.0f;
            actor->velocity.z = 0.0f;
            actor->velocity.w = 1.0f;
            start_action(actor, D_0041FB14);
        }
        show_burst(actor, strength);
        func_001EA470(1, 2, 0, 0, 0.0f, 1.0f);
        return 1;
    }
    is_blocked = 0;
    if (current->kind == 0 && enqueue_character_animation_word_and_report_duplicate(actor))
        is_blocked = !can_counter;
    if (current->kind == 3 && actor->unknown_1FF8 <= -1)
        is_blocked = 1;
    if (current->kind == 3 && render->mode == 5 && hit < 2)
        is_blocked = 1;
    if (is_blocked) {
        actor->animation = 0;
        fall(actor);
        strength = take_damage(actor, attacker, current->damage * strength, flags | 0x6028);
        func_001C0A90(actor, attack, is_strong, strength);
        return 1;
    }
    if (actor->unknown_2013 == 3) {
        apply_character_animation_mode_three_adjustment(actor);
        func_001AD8A0(&actor->input);
    }
    if (can_counter && attacker->unknown_2010 == 0) {
        func_001EA470(1, 2, 0, 0, 0.0f, 1.0f);
        strength = take_damage(actor, attacker, current->damage * strength, flags | 0x6028);
        show_burst(actor, strength);
        if (actor->unknown_1FF8 == -1)
            throw_back(actor, current, attack);
        func_001DE180(actor, 0);
        return 0;
    }
    if (current->kind != 4)
        mark_command(&attacker->input);
    actor->unknown_1808 = 10000.0f;
    actor->unknown_1810 = 5.0f;
    switch (current->kind) {
    case 0: {
        f32 speed;

        actor->level = current->level;
        speed = with_default(current->speed, 1.0f);
        speed *= 0.85f;
        actor->unknown_1804 = speed;
        set_rise(actor, current);
        actor->animation = attack == 3;
        if (first_attack == 5) {
            actor->unknown_2008 = 1;
            send_message(15, attacker);
            record_character_animation_status_event(3, attacker);
            flags |= 0x80;
        }
        strength = take_damage(actor, attacker, current->damage * strength, flags | 0x6028);
        if (current->damage == 0) {
            attack = 5;
            is_strong = 0;
        }
        if (actor->unknown_1FF8 == -1 || actor->unknown_2013 == 1)
            throw_back(actor, current, attack);
        else
            start_action(actor, D_0041FB34);
        func_001C0A90(actor, attack, is_strong, strength);
        break;
    }
    case 1: {
        f32 speed;

        actor->unknown_1822 = attack != 4 ? current->level : actor->animation;
        actor->animation = 0;
        speed = with_default(current->speed, 0.3f);
        actor->speed_x = speed;
        speed = with_default(current->motion.rise, 1.5f);
        actor->speed_y = speed;
        if (attack != 3 && is_back) {
            if (actor->unknown_1822 < 2)
                actor->unknown_1822 = 1 - actor->unknown_1822;
            actor->unknown_1822 = actor->unknown_1822 > 5   ? 5
                                  : actor->unknown_1822 < 0 ? 0
                                                            : actor->unknown_1822;
        }
        actor->speed_y *= 0.95f;
        actor->speed_x *= 0.85f;
        strength = take_damage(actor, attacker, current->damage * strength, flags | 0x6028);
        start_action(actor, D_0041FB10);
        func_001C0A90(actor, attack, is_strong, strength);
        break;
    }
    case 2: {
        f32 distance = current->speed;

        if (distance == 0.0f)
            distance = 60.0f;
        actor->distance = distance;
        actor->throw_pitch = current->motion.throw_angles[0];
        actor->throw_angle = current->motion.throw_angles[1];
        actor->side = current->level;
        strength = take_damage(actor, attacker, current->damage * strength, flags | 0x6028);
        func_001C1430(actor, 2);
        func_001C0A90(actor, attack, is_strong, strength);
        break;
    }
    case 4: {
        f32 speed;

        actor->level = current->level;
        speed = with_default(current->speed, 1.0f);
        actor->unknown_1804 = speed;
        set_rise(actor, current);
        actor->unknown_1804 *= 0.85f;
        start_action(actor, D_0041FB38);
        apply_character_animation_distance_delta(actor, 0, -200.0f);
        apply_character_animation_distance_delta(attacker, 0, -200.0f);
        strength = take_damage(actor, attacker, actor->attacks[0].damage, 0x3024);
        func_001DE180(actor, 0);
        func_001C0A90(actor, attack, is_strong, strength);
        break;
    }
    case 3:
        if (render->is_over)
            break;
        if (render->mode != 4 && render->mode != 5)
            break;
        if (attacker->state != 15)
            break;
        {
            s32 clash = get_clash(actor, hit, is_back);

            if (clash > 0) {
                set_clash_track(actor, 0x17);
                actor->animation = 1;
                actor->unknown_2004 = 1;
                actor->unknown_1FFB = 1;
                actor->step = 0;
                actor->unknown_0CBD = 0;
                actor->unknown_2006 = 0;
                D_0041FB0C[0](actor);
                record_character_animation_status_event(1, actor);
                func_001AD910(&actor->input);
                set_clash_track(attacker, 0x16);
                attacker->animation = 1;
                attacker->step = 0;
                attacker->unknown_2004 = 1;
                attacker->unknown_1FFB = 1;
                attacker->unknown_2006 = 0;
                D_0041FB0C[0](attacker);
                record_character_animation_status_event(1, attacker);
                func_001AD910(&attacker->input);
                add_character_status_property_value(actor, 0x11, 1);
                return 0;
            }
            if (clash == 0) {
                add_character_status_property_value(attacker, 0x10, 1);
                record_character_animation_status_event(5, attacker);
            }
            update_character_meta_control_target(actor);
            request_action(actor, attacker, current);
            if (render->result >= 0) {
                if (hit == 2) {
                    func_001EA470(1, 0x41, 0, 0, 0.0f, 1.0f);
                } else {
                    func_001DE540(actor);
                    func_001C0A90(actor, attack, is_strong, 0.0f);
                }
            } else {
                render->is_over = 0;
            }
        }
        break;
    }
    return 1;
}

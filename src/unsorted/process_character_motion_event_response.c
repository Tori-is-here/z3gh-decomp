#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0xE0];
    f32 direction[4];
    u8 unknown_00F0[0x40];
    f32 middle[4];
    u8 unknown_0140[0x510];
    f32 points[0x66][4];
    u8 unknown_0CB0[4];
    s16 animation, step;
    u8 unknown_0CB8[0x69C];
    struct Actor *partner;
    u8 unknown_1358[0x4C];
    s16 action;
    u8 unknown_13A6[0x46E];
    f32 unknown_1814, unknown_1818;
    u8 unknown_181C[6];
    s16 unknown_1822;
    u8 unknown_1824[8];
    f32 unknown_182C;
    u8 unknown_1830[0x10];
    s8 unknown_1840;
    u8 unknown_1841[0x7BA];
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004, unknown_2005, unknown_2006;
} Actor;

typedef struct Event {
    f32 position[4], origin[4];
    s32 unknown_20, kind;
    s32 (*callback)(void *, s32, s32);
    void *data;
    s16 strength;
    u8 unknown_32[4];
    s16 unknown_36;
    s32 flags;
} Event;

typedef struct RenderData {
    u8 unknown_0000[0x8AED];
    s8 unknown_8AED;
    u8 unknown_8AEE[0xB];
    s8 unknown_8AF9;
} RenderData;

extern RenderData *g_render_data_base;
extern void (*const D_0041FAD0[])(Actor *);
extern s32 apply_character_animation_distance_delta(f32, Actor *, u32);
extern void apply_character_animation_mode_three_adjustment(Actor *);
extern s32 apply_character_animation_value_delta(f32, Actor *, u32);
extern void cancel_character_animation_transition(Actor *);
extern void dispatch_character_action_callback(s32, void *);
extern void dispatch_character_animation_action(Actor *, s32);
extern void func_001C1430(Actor *, void *);
extern s32 func_001C3B10(Actor *);
extern void func_001D9C50(Actor *, s32);
extern s32 func_001DB5A0(Actor *, s32, s32, s32);
extern void func_001DE180(Actor *, s32);
extern void func_001EA470(s32, s32, u32, void *, f32, f32);
extern f32 get_fixed_character_motion_duration(Actor *);
extern f32 measure_maximum_context_planar_distance(Actor *);
extern s32 query_character_animation_mode_gate(Actor *, s32);
extern void record_character_animation_status_event(s32, Actor *);
extern void release_character_animation_rpc_state_if_active(Actor *);
extern void reset_character_animation_request_state(Actor *);
extern void reset_character_meta_control_state(Actor *);
extern void stop_character_timed_flag_state(Actor *);
extern s32 try_begin_character_motion_response(Actor *, s32, s32);

static inline void blend(f32 *output, const f32 *from, const f32 *to, f32 ratio)
{
    s32 bits;
    f32 value = ratio;

    asm volatile {
        lqc2 vf1, 0(from)
        lqc2 vf2, 0(to)
        mfc1 bits, value
        qmtc2.ni bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(output)
    }
}

static inline void subtract(f32 *output, const f32 *a, const f32 *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(output)
    }
}

static inline void set_state(Actor *actor, s32 state)
{
    actor->unknown_2004 = 1;
    actor->unknown_1FFB = 1;
    if (state != 15)
        actor->step = 0;
    actor->unknown_2006 = 0;
    D_0041FAD0[state](actor);
    record_character_animation_status_event(1, actor);
}

s32 process_character_motion_event_response(Actor *actor, Event *event, s32 point)
{
    RenderData *render = g_render_data_base;
    s32 is_forced = 0;
    s32 result;
    s32 state;
    s32 action;

    if (render->unknown_8AF9) {
        dispatch_character_action_callback(3, NULL);
        is_forced = 1;
        render->unknown_8AED = 0;
    }
    blend(actor->middle, actor->points[point], event->position, 0.5f);
    subtract(actor->direction, event->position, event->origin);
    if (!is_forced && !(event->flags & 0x20) && try_begin_character_motion_response(actor, 0, 0)) {
        if (actor->action > -1 ? func_001C3B10(actor)
                               : query_character_animation_mode_gate(actor, event->kind == 1 ? 1 : 2)) {
            apply_character_animation_distance_delta(get_fixed_character_motion_duration(actor), actor, 8);
            apply_character_animation_value_delta(100.0f, actor, 0);
            actor->animation = 0;
            set_state(actor, 39);
            return 1;
        }
    }
    result = event->callback(event->data, 0, 0);
    switch (result) {
    case 2:
        if (!actor->unknown_2004)
            break;
        reset_character_meta_control_state(NULL);
        state = func_001DB5A0(actor, event->strength, event->unknown_36, !is_forced);
        if (state == -1)
            break;
        reset_character_animation_request_state(actor);
        cancel_character_animation_transition(actor);
        stop_character_timed_flag_state(actor->partner);
        release_character_animation_rpc_state_if_active(actor);
        func_001D9C50(actor, 0);
        if (state == 20 && !(measure_maximum_context_planar_distance(NULL) <= 75.0f)) {
            actor->unknown_1822 = 0;
            actor->animation = 0;
            actor->unknown_1818 = 0.25500003f;
            state = 16;
            actor->unknown_1814 = 1.6f;
        }
        if (state != 1 && state != 26)
            apply_character_animation_mode_three_adjustment(actor);
        switch (state) {
        case 20:
            actor->unknown_182C = 40.0f;
            actor->unknown_1840 = 0;
            func_001C1430(actor, event->flags & 0x40 ? NULL : (void *)1);
            action = 102;
            break;
        case 1:
        case 26:
            set_state(actor, state);
            func_001DE180(actor, 0);
            action = 400;
            break;
        default:
            set_state(actor, state);
            action = 107;
            break;
        }
        if (is_forced)
            func_001EA470(1, 0x25, 0, NULL, 0.0f, 1.0f);
        dispatch_character_animation_action(actor, action);
        break;
    case 3:
        set_state(actor, 31);
        break;
    case 4:
        break;
    case 5:
        set_state(actor, 32);
        break;
    case 6:
        break;
    }
    if (result)
        event->flags |= 2;
    return 0;
}

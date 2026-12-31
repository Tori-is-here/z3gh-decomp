#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
    u8 unknown_1354[0xCA4];
    s8 state;
} Actor;

typedef struct Work {
    Actor *actor;
    s32 unknown_04;
    f32 time;
    f32 next_sound;
    f32 next_effect;
    f32 limit;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

typedef struct Slot {
    u8 unknown_00[0x24];
    Task *task;
    u8 unknown_28[0x458];
} Slot;

typedef struct Effects {
    u8 unknown_00[0x10];
    Slot slots[4];
} Effects;

extern Effects *D_00427A5C;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern s32 func_001B2D20(void);
extern void func_00217500(s16, s16, s16);
extern void func_00217410(s16, s16, s16);
extern void func_00248940(Actor *, s32, s32);
extern void retire_tcb_record(Task *);
extern void configure_character_animation_event(Actor *, s32, s32);

static inline s32 is_halted(u8 *render)
{
    s32 halted;
    if (render)
        halted = *(s32 *)(render + 0x892C);
    else
        halted = 0;
    return halted;
}

static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}

static inline s32 is_frozen(u8 *render)
{
    s32 frozen;
    if (render)
        frozen = is_timed(render);
    else
        frozen = 0;
    return frozen;
}

static inline s32 is_event(u8 *render)
{
    s32 event;
    if (render)
        event = *(s16 *)(render + 0x8984);
    else
        event = 0;
    return event;
}

static inline s32 is_locked(u8 *render)
{
    s32 locked;
    if (render)
        locked = *(s8 *)(render + 0x8AED);
    else
        locked = 0;
    return locked;
}

static inline s32 is_active(u8 *render)
{
    s32 frozen = is_frozen(render);
    s32 halted = is_halted(render);

    return !(halted | frozen);
}

static inline f32 frame_step(u8 *render)
{
    f32 step;
    if (render)
        step = *(f32 *)(render + 0x8930);
    else
        step = D_00428074 != 3 ? 1.0f : 1.2f;
    return step;
}

void func_00248A10(Task *task)
{
    Work *work = &task->work;
    s32 side = work->actor->side;
    u8 *render;
    Slot *slot = &D_00427A5C->slots[side];

    if (func_001B2D20() != 4)
        return;
    render = g_render_data_base;
    if (!is_active(render))
        return;
    if (is_event(render) != 0)
        return;
    if (is_locked(render) != 0)
        return;
    if (work->actor->state != 2)
        return;
    if (work->time < work->limit) {
        work->time += frame_step(render);
    } else {
        func_00217410(side, 0x800, 0xC6);
        retire_tcb_record(task);
        slot->task = 0;
        return;
    }
    if (work->time >= work->next_sound) {
        if (work->next_sound < 700.0f) {
            if (work->next_sound >= 400.0f && work->next_sound < 700.0f) {
                func_00217500(side, 0x800, 0xC3);
                work->next_sound = 700.0f;
                return;
            }
        } else {
            func_00217500(side, 0x800, 0xC2);
            work->next_sound = 800.0f;
            return;
        }
    }
    if (work->time >= work->next_effect) {
        if (work->next_effect >= 511.0f) {
            func_00248940(work->actor, 1, 6);
            work->next_effect = 800.0f;
            configure_character_animation_event(work->actor, side + 2, 0x33);
            return;
        }
        if (work->next_effect >= 400.0f) {
            func_00248940(work->actor, 0, 5);
            func_00248940(work->actor, 3, 5);
            func_00248940(work->actor, 6, 5);
            func_00248940(work->actor, 7, 5);
            work->next_effect = 511.0f;
            return;
        }
        if (work->next_effect >= 200.0f && work->next_effect < 400.0f) {
            func_00248940(work->actor, 0, 4);
            func_00248940(work->actor, 3, 4);
            func_00248940(work->actor, 6, 4);
            func_00248940(work->actor, 7, 4);
            work->next_effect = 400.0f;
            return;
        }
        if (work->next_effect >= 0.0f && work->next_effect < 200.0f) {
            func_00248940(work->actor, 0, 3);
            func_00248940(work->actor, 3, 3);
            func_00248940(work->actor, 6, 3);
            func_00248940(work->actor, 7, 3);
            work->next_effect = 200.0f;
            return;
        }
    }
}

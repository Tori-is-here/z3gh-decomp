#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0xC9C];
    f32 rate;
    u8 unknown_0CA0[0x1D];
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x692];
    s32 side;
    struct Actor *partner;
} Actor;

typedef struct Slot {
    u8 unknown_000[0x568];
    Actor *actor;
    u8 unknown_56C[0x8C];
    s64 unknown_5F8;
    f32 unknown_600;
    u8 unknown_604[0x48];
    f32 time;
    u8 unknown_650[0x1D];
    s8 unknown_66D;
} Slot;

typedef struct Work {
    Slot *slot;
    f32 time;
    s32 phase;
    s32 variant;
    s32 unknown_10;
    s32 saved;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

typedef struct Event {
    u8 unknown_00[0x20];
    s32 side;
    s32 kind;
    u8 unknown_28[0x18];
} Event;

typedef struct Fade {
    f32 alpha;
    s32 frames;
    s32 color;
    s32 other_color;
} Fade;

extern u8 *g_render_data_base;
extern void refresh_character_slot_resource_state(Actor *, s32);
extern void select_character_animation_variant_for_meta_index(Actor *, s32);
extern void update_character_animation_state_mask(Slot *, s32);
extern void func_002481B0(s32, Event *);
extern void retire_tcb_record(Task *);
extern void insert_character_state_record_by_unsigned_key(Actor *, Fade *);

static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}

static inline s32 frozen_side(u8 *render)
{
    return is_timed(render) ? *(s8 *)(render + 0x8AF3) : -1;
}

static inline s32 has_no_event(u8 *render)
{
    s32 event = *(s16 *)(render + 0x8984) != 0;
    return !event;
}

static inline s32 is_frozen(u8 *render, s32 side)
{
    return side == frozen_side(render) && has_no_event(render);
}

static inline f32 clamp(f32 value)
{
    return value > 1.0f ? 1.0f : value < 0.0f ? 0.0f : value;
}

void func_001E7220(Task *task)
{
    u8 *render = g_render_data_base;
    Work *work = &task->work;
    Slot *slot = work->slot;
    Actor *actor = slot->actor;
    f32 alpha = 0.0f;
    s32 color;
    s32 is_halted = *(s32 *)(render + 0x892C);

    if (is_halted == 0) {
        if (is_halted == 0 && !(actor->side == frozen_side(render) && *(s16 *)(render + 0x8984) == 0)) {
            if (slot->time > 0.0f)
                work->time += *(f32 *)(render + 0x8930) * actor->rate;
            else
                work->time += *(f32 *)(render + 0x8930);
        }
    }
    switch (work->phase) {
    case 0: {
        Event event;

        refresh_character_slot_resource_state(actor, work->variant);
        select_character_animation_variant_for_meta_index(actor, work->variant);
        slot->unknown_5F8 = 0x44;
        slot->unknown_600 = 1.0f;
        update_character_animation_state_mask(slot, 3);
        *(s32 *)(render + 0x8968) = 0xFFFFFF;
        *(f32 *)(render + 0x8970) = 1.0f;
        event.side = actor->side;
        event.kind = 3;
        func_002481B0(3, &event);
        event.side = actor->side;
        func_002481B0(5, &event);
        work->saved = actor->partner->unknown_0CBD;
        actor->partner->unknown_0CBD = 1;
        if (*(s16 *)(render + 0x8984) == 0)
            actor->rate = 0.0f;
        work->time = 0.0f;
        work->phase = 1;
        break;
    }
    case 1:
        if (work->time >= 4.0f) {
            slot->unknown_5F8 = 0x42;
            slot->unknown_600 = 0.0f;
            update_character_animation_state_mask(slot, -1);
            *(s32 *)(render + 0x8968) = 0;
            *(f32 *)(render + 0x8970) = 1.0f;
            slot->unknown_66D = 1;
            work->time = 0.0f;
            work->phase = 2;
        }
        break;
    case 2:
        if (work->time >= 2.0f) {
            Event event;

            if (*(s16 *)(render + 0x8984) == 0)
                actor->rate = 1.0f;
            actor->unknown_0CBD = 0;
            actor->partner->unknown_0CBD = work->saved;
            *(s32 *)(render + 0x8968) = 0x200800;
            event.side = actor->side;
            event.kind = 0;
            func_002481B0(3, &event);
            event.side = actor->side;
            event.kind = 1;
            func_002481B0(4, &event);
            work->time = 0.0f;
            work->phase = 3;
        }
        break;
    case 3:
        if (work->time >= 15.0f) {
            retire_tcb_record(task);
            return;
        }
        break;
    }
    switch (work->phase) {
    case 0:
        color = 0xFFFFFF;
        alpha = 1.0f;
        break;
    case 1:
        color = 0xFFFFFF;
        alpha = 1.0f;
        break;
    case 2:
        alpha = 0.0f;
        color = 0;
        break;
    case 3:
        color = 0xFFFFFF;
        alpha = (15.0f - work->time) / 15.0f;
        break;
    }
    {
        Fade fade;

        fade.alpha = clamp(alpha);
        fade.frames = 0x1000;
        fade.color = color;
        fade.other_color = color;
        insert_character_state_record_by_unsigned_key(actor, &fade);
    }
}

#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct Actor Actor;

typedef struct Item {
    s16 unknown_00;
    s16 flags;
    u8 unknown_04[0xA];
    s16 unknown_0E;
} Item;

typedef struct Slot {
    s32 unknown_00;
    Item *item;
    s32 unknown_08;
    s32 unknown_0C;
} Slot;

typedef struct Queue {
    u8 unknown_000[0x44];
    s16 target;
    s16 unknown_046;
    s32 presses[4];
    u8 unknown_058[0x190];
    Item *current;
    u8 unknown_1EC[0x14];
    Slot slots[31];
    u8 unknown_3F0[8];
    s32 index;
    s32 next;
} Queue;

typedef struct Action {
    u8 unknown_00[0x18];
    s16 landing;
    u8 unknown_1A[4];
    s16 flying;
} Action;

typedef struct Animation {
    u8 unknown_00[0x10];
    s32 flags;
} Animation;

struct Actor {
    u8 unknown_0000[0x40];
    Vector position;
    u8 unknown_0050[0x10];
    Vector center;
    u8 unknown_0070[0x60];
    Vector velocity;
    u8 unknown_00E0[0x10];
    Vector start;
    Vector goal;
    u8 unknown_0110[0x540];
    u8 motion[0x2D0];
    u8 callbacks[0x1C0];
    Animation *callback_animation;
    u8 unknown_0AE4[0x8C];
    s32 sequence;
    Animation *playing;
    u8 unknown_0B78[0x3C];
    Vector *ground;
    u8 unknown_0BB8[0xA0];
    f32 progress;
    u8 unknown_0C5C[8];
    s32 is_ready;
    u8 unknown_0C68[0x34];
    f32 rate;
    u8 unknown_0CA0[4];
    f32 speed;
    f32 time;
    u8 unknown_0CAC[8];
    s16 animation;
    s16 unknown_0CB6;
    f32 frames;
    u8 unknown_0CBC[0x698];
    Actor *opponent;
    u8 unknown_1358[8];
    Queue queue;
    u8 unknown_1760[0x40];
    Action *action;
    u8 unknown_17A4[8];
    s32 phase;
    u8 unknown_17B0[0x80];
    f32 total;
    u8 unknown_1834[0x14];
    f32 unknown_1848;
    f32 limit;
    f32 unknown_1850;
    u8 unknown_1854[0x14];
    s32 transform;
    u8 unknown_186C[0x78D];
    s8 is_flying;
    u8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC[6];
    s8 unknown_2002;
    s8 unknown_2003;
    s8 unknown_2004;
    u8 unknown_2005;
    s8 unknown_2006;
};

typedef struct RenderData {
    u8 unknown_0000[0x8930];
    f32 speed;
} RenderData;

extern RenderData *g_render_data_base;
extern void (*const D_0041FAD0[])(Actor *);
extern void scale_vector4(f32, Vector *, Vector *);
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern void set_character_animation_transform(Actor *);
extern s32 select_character_render_action_callback(Actor *);
extern s32 select_character_render_callback_from_animation_state(Actor *);
extern void dispatch_character_animation_callback_for_event_id(void *, Animation *, u32, f32);
extern void enqueue_character_animation_state_value(Actor *, s32);
extern void finalize_character_animation_request(Actor *);
extern void func_001AD910(Queue *);
extern void func_001C10A0(Actor *);
extern void func_001C4A40(Actor *);
extern s32 func_001E9B40(Actor *);
extern s32 func_001E9B80(Actor *);
extern void func_0024B6F0(Actor *, s32);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern void reset_character_animation_request_state(Actor *);
extern void select_character_animation_sequence(void *);
extern void record_character_animation_status_event(s32, Actor *);

static inline s32 is_landed(Actor *actor)
{
    return actor->position.y - actor->ground->w - actor->unknown_1848 <= 0.0f;
}

static inline s32 select_action(Actor *actor, Queue *queue)
{
    s32 action;

    if (queue->target > -1)
        action = select_character_render_action_callback(actor);
    else
        action = select_character_render_callback_from_animation_state(actor);
    return action;
}

static inline void start_action(Actor *actor, s32 action)
{
    actor->unknown_2004 = 1;
    actor->unknown_1FFB = 1;
    if (action != 15)
        actor->unknown_0CB6 = 0;
    actor->unknown_2006 = 0;
    D_0041FAD0[action](actor);
    record_character_animation_status_event(1, actor);
}

static inline void mix(void *out, void *first, void *second, f32 amount)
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

static inline f32 clamp_ratio(f32 ratio)
{
    if (ratio > 1.0f)
        return 1.0f;
    if (ratio < 0.0f)
        return 0.0f;
    return ratio;
}

static inline f32 maximum(f32 a, f32 b)
{
    return a > b ? a : b;
}

static inline f32 fade(f32 frames)
{
    f32 loss = 0.2f * frames;

    return 1.0f - loss;
}

static inline void move(RenderData *render, Actor *actor)
{
    f32 speed = render->speed * actor->rate;

    if (actor->animation == 0) {
        if (actor->action != 0)
            func_001C4A40(actor);
        else
            actor->animation = 1;
    }
    switch (actor->animation) {
    case 2: {
        Vector offset;

        scale_vector4(speed * maximum(0.0f, fade(actor->frames)), &offset, &actor->velocity);
        vu_add(&actor->position, &actor->position, &offset);
        break;
    }
    case 3:
        mix(&actor->position, &actor->start, &actor->goal, clamp_ratio(actor->frames / actor->total));
        break;
    }
}

static inline s32 is_request_met(RenderData *render, Queue *queue, Item *item, f32 limit)
{
    s32 is_met = 0;

    if (item->flags & 1) {
        if (!(queue->presses[0] * render->speed < limit))
            is_met = 1;
    }
    if (item->flags & 2) {
        if (!(queue->presses[1] * render->speed < limit))
            is_met = 1;
    }
    if (item->flags & 8) {
        if (!(queue->presses[3] * render->speed < limit))
            is_met = 1;
    }
    return is_met;
}

static inline s32 is_confirmed(Actor *actor, Queue *queue)
{
    s32 result = 0;

    if (queue->target > -1) {
        if (queue->presses[2] == 1)
            result = 1;
    } else if (func_001E9B40(actor)) {
        result = 1;
    }
    return result;
}

static inline void cancel(Actor *actor, Queue *queue)
{
    reset_character_animation_request_state(actor);
    actor->unknown_2002 = 1;
    actor->transform = 1;
    set_character_animation_transform(actor);
    start_action(actor, 0);
    actor->speed = 0.75f;
    actor->unknown_2002 = 0;
    actor->time = 0.03f;
    func_001AD910(queue);
    enqueue_character_animation_state_value(actor, -3);
}

static inline void change_sequence(Actor *actor, s32 sequence, s32 transform)
{
    actor->sequence = sequence;
    func_0024B6F0(actor, sequence);
    select_character_animation_sequence(actor->motion);
    actor->callback_animation = actor->playing;
    dispatch_character_animation_callback_for_event_id(actor->callbacks, actor->playing, 5, actor->progress);
    actor->transform = transform;
    set_character_animation_transform(actor);
    actor->speed = 0.4f;
    actor->time = 0.3f;
}

static inline f32 square(f32 value)
{
    return value * value;
}

/* Moves a character that rushes at its opponent and ends the rush in time. */
void func_001BC940(Actor *actor)
{
    RenderData *render = g_render_data_base;
    Queue *queue = &actor->queue;
    s32 index;
    s32 flags;
    s32 action;
    f32 remaining;
    Item *item;

    move(render, actor);
    index = queue->index;
    if (actor->limit >= 0.0f && (item = queue->slots[queue->next].item) != 0) {
        index = (queue->next + 1) & 0x1F;
        if (item->unknown_0E <= 0)
            index = (index + 1) & 0x1F;
        if (item == 0) {
            reset_character_animation_request_state(actor);
        } else if (queue->target > -1) {
            if (!is_request_met(render, queue, item, actor->limit))
                reset_character_animation_request_state(actor);
        } else {
            if (!func_001E9B80(actor))
                reset_character_animation_request_state(actor);
        }
    } else if (actor->limit >= 0.0f) {
        reset_character_animation_request_state(actor);
        actor->limit = -1.0f;
    }
    if (actor->limit >= 0.0f) {
        remaining = actor->frames - actor->limit;
        actor->unknown_2003 = 1;
        if (index != queue->index) {
            queue->index = index;
            queue->current = queue->slots[queue->next].item;
        }
        if (remaining >= 30.0f) {
            finalize_character_animation_request(actor);
        } else {
            if (is_confirmed(actor, queue))
                cancel(actor, queue);
            actor->unknown_1850 = 0.1f;
        }
    }
    advance_character_frame_state_with_unit_scale(actor, 1);
    if (actor->action != 0 && actor->action->flying != 0) {
        if (actor->is_flying) {
            if (!actor->opponent->is_flying && is_landed(actor)) {
                actor->is_flying = 0;
                change_sequence(actor, actor->action->landing, 8);
            }
        } else {
            if (actor->opponent->is_flying && !is_landed(actor->opponent) &&
                !is_phase_in_window_centered_at_180(actor->phase, 180.0f)) {
                Actor *opponent = actor->opponent;
                f32 x = square(actor->center.x - opponent->center.x);
                f32 y = square(actor->center.y - opponent->center.y);
                f32 z = square(actor->center.z - opponent->center.z);

                if (y > 4.0f) {
                    if ((x + z) / y < 5.0f) {
                        actor->is_flying = 1;
                        change_sequence(actor, actor->action->flying, 4);
                    }
                }
            }
        }
    }
    if (actor->is_ready != 0) {
        if (actor->unknown_0CB6 <= 0) {
            actor->transform = 1;
            if (actor->is_flying) {
                if (is_landed(actor)) {
                    actor->is_flying = 0;
                    actor->transform |= 8;
                    actor->speed = 0.0f;
                    actor->time = 0.1f;
                }
            }
            flags = actor->playing->flags;
            set_character_animation_transform(actor);
            if (flags & 1) {
                actor->animation = 0;
                action = 18;
            } else if (flags & 2) {
                actor->animation = 1;
                action = 18;
            } else {
                action = select_action(actor, queue);
                if (action == 0)
                    actor->animation = 1;
                else
                    actor->animation = 0;
            }
            start_action(actor, action);
            func_001AD910(queue);
            enqueue_character_animation_state_value(actor, -2);
        }
    } else {
        func_001C10A0(actor);
    }
}

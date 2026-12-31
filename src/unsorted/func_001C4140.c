#include "m2c_prelude.h"

typedef struct {
    s16 unknown00;
    s16 unknown02;
    s16 start;
    s16 end;
    s32 kind;
    u16 flags;
} Command;

typedef struct {
    s32 flags;
    s32 unknown04;
    s32 unknown08;
    Command *command;
} Entry;

typedef struct {
    u8 unknown000[0x1F8];
    Entry entries[32];
    s32 last;
    s32 current;
} Queue;
typedef struct Actor Actor;

struct Actor {
    u8 unknown0000[0xC58];
    f32 time;
    u8 unknown0C5C[0x48];
    f32 speed;
    f32 blend;
    u8 unknown0CAC[8];
    s16 animation;
    s16 step;
    u8 unknown0CB8[0x69C];
    Actor *partner;
    u8 unknown1358[8];
    Queue queue;
    u8 unknown1760[0x40];
    Command *command;
    u8 unknown17A4[0xC4];
    s32 is_transformed;
    u8 unknown186C[0x78F];
    s8 unknown1FFB;
    s8 unknown1FFC;
    s8 unknown1FFD;
    u8 unknown1FFE[6];
    s8 unknown2004;
    s8 unknown2005;
    s8 unknown2006;
    u8 unknown2007[8];
    s8 unknown200F;
    u8 unknown2010[3];
    s8 unknown2013;
};

typedef struct {
    u8 unknown0000[0x8938];
    s32 mode;
    u8 unknown893C[0x1AC];
    s32 flags;
} RenderData;

typedef void (*ActorCallback)(Actor *);
extern RenderData *g_render_data_base;
extern const ActorCallback D_0041FAD0[];
extern void update_character_animation_transition_status(Actor *);
extern void func_001AD910(Queue *);
extern void start_character_timed_flag_state(Actor *);
extern void record_character_animation_status_event(s32, Actor *);
extern void set_character_animation_transform(Actor *);
extern void dispatch_character_action_callback(s32, Actor **);

static inline s32 is_paused(void)
{
    RenderData *data = g_render_data_base;

    return data != 0 ? data->flags & 1 : 0;
}

static inline void set_state(Actor *actor, s32 state)
{
    actor->unknown2004 = 1;
    actor->unknown1FFB = 1;
    actor->step = 0;
    actor->unknown2006 = 0;
    D_0041FAD0[state](actor);
    record_character_animation_status_event(1, actor);
}

static inline void start_command(Actor *actor, s32 kind)
{
    if (kind & 4) {
        set_state(actor, 50);
    } else if (kind & 0x200) {
        set_state(actor, 46);
    } else {
        if (kind & 0x2000)
            start_character_timed_flag_state(actor->partner);
        actor->unknown2004 = 1;
        actor->unknown1FFB = 1;
        actor->unknown2006 = 0;
        D_0041FAD0[15](actor);
        record_character_animation_status_event(1, actor);
    }
}

static inline s32 has_command(Queue *queue, s32 index)
{
    return ((Queue *)((index << 4) + (u32)queue))->entries[0].command != 0 ? 1 : 0;
}

static inline s32 is_new(Queue *queue, s32 index)
{
    return (((Queue *)((index << 4) + (u32)queue))->entries[0].flags & 1) != 0 ? 1 : 0;
}

void func_001C4140(Actor *actor)
{
    Queue *queue = &actor->queue;
    s32 is_next;
    Command *command;
    Entry *entry;
    s32 next;
    s32 first;
    s32 start;
    s32 end;
    Actor *pair[2];

    update_character_animation_transition_status(actor);
    if (is_paused() || actor->unknown1FFD || actor->unknown2013 || actor->unknown200F)
        return;
    next = (queue->current + 1) & 0x1F;
    if (has_command(queue, queue->current) && is_new(queue, queue->current)) {
        is_next = 0;
        entry = &((Queue *)((queue->current << 4) + (u32)queue))->entries[0];
        command = entry->command;
        entry->flags &= ~1;
    } else {
        if (next == queue->last)
            return;
        is_next = 1;
        entry = &queue->entries[next];
        command = entry->command;
    }
    if (command == 0)
        return;
    if ((command->flags & 0x4000) && g_render_data_base->mode != 4) {
        func_001AD910(&actor->queue);
        return;
    }
    if (entry->flags & 2) {
        if (is_next) {
            actor->is_transformed = 1;
            set_character_animation_transform(actor);
            queue->current = next;
        }
        actor->command = command;
        actor->animation = 0;
        actor->step = 0;
        actor->speed = 0.01f;
        actor->blend = 0.1f;
        if (command->flags & 0x4000) {
            pair[0] = actor;
            pair[1] = actor->partner;
            dispatch_character_action_callback(2, pair);
            return;
        }
        start_command(actor, actor->command->kind);
    } else {
        start = command->start;
        first = start + 1;
        end = first < command->end ? command->end : first;
        if (!is_next || (actor->time > start && actor->time <= end)) {
            if (is_next) {
                actor->is_transformed = 1;
                set_character_animation_transform(actor);
                queue->current = next;
            }
            actor->command = command;
            actor->speed = 0.01f;
            actor->blend = 0.1f;
            if (command->kind & 0x200) {
                set_state(actor, 46);
            } else {
                if (command->kind & 0x2000)
                    start_character_timed_flag_state(actor->partner);
                actor->animation = 0;
                actor->step = 0;
                actor->unknown2004 = 1;
                actor->unknown1FFB = 1;
                actor->unknown2006 = 0;
                D_0041FAD0[15](actor);
                record_character_animation_status_event(1, actor);
            }
        }
    }
}

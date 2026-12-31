#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Attack {
    s32 type;
    u16 flags;
    u8 unknown_06[2];
    u8 radius;
} Attack;

typedef struct Event {
    u8 unknown_00[2];
    s8 kind;
    u8 unknown_03;
    Attack attack;
} Event;

typedef struct Node {
    f32 end[4];
    f32 start[4];
    Event *event;
    u8 unknown_24[8];
    struct Node *next;
} Node;

typedef struct Events {
    u8 unknown_000[0x1A0];
    Node *first;
    u8 *data;
    u8 unknown_1A8[2];
    s8 count;
} Events;

typedef struct Body {
    f32 scale;
    u8 unknown_04[0x14];
    f32 radii[22];
} Body;

typedef struct Message {
    void *position;
    u8 unknown_04[0x2C];
} Message;

typedef struct Response {
    u8 unknown_00[4];
} Response;

typedef struct Actor {
    u8 unknown_0000[0x130];
    f32 hit_position[4];
    s32 is_strong;
    u8 unknown_0144[0x50C];
    f32 joints[45][4];
    Events events;
    u8 unknown_0ACC[0xE8];
    Body *body;
    u8 unknown_0BB8[0x79C];
    struct Actor *partner;
    u8 unknown_1358[8];
    Response response;
    u8 unknown_1364[0x448];
    s32 angle;
    u8 unknown_17B0[0x44];
    struct Actor *attacker;
    u8 *attack;
    s16 is_hit;
    s16 unknown_17FE;
    u16 attack_flags;
    u8 unknown_1802[0x801];
    s8 unknown_2003;
    u8 unknown_2004[2];
    s8 unknown_2006, unknown_2007;
    u8 unknown_2008[8];
    s8 unknown_2010;
} Actor;

extern Node *find_character_animation_event_node_by_flags(Node *, s32);
extern void func_001AD8A0(Response *);
extern void func_001D9C50(Actor *, s32);
extern void func_001EA470(s32, s32, f32, u32, f32, void *);
extern void func_0021A570(s32, void *);
extern void record_character_animation_status_event(s32, Actor *);
extern void remove_character_animation_event_by_type(Events *, s32);
extern void scale_vector4(f32 *, f32 *, f32);
extern f32 squared_distance_between_xyz_points(f32 *, f32 *);

static inline void add(void *a, void *b, void *output)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(output)
    }
}

static inline void blend(void *output, void *to, void *from, f32 ratio)
{
    s32 bits;

    asm volatile {
        lqc2 vf1, 0(from)
        lqc2 vf2, 0(to)
        mfc1 bits, ratio
        nop
        qmtc2.ni bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(output)
    }
}

static inline s32 is_turned(Actor *actor)
{
    f32 angle = 360.0f * (actor->angle / 65536.0f);

    if (angle > 90.0f && angle < 270.0f)
        return 1;
    return 0;
}

s32 func_001DC810(Actor *actor)
{
    f32 point[4];
    f32 step[4];
    Message message;
    Events *events = &actor->events;
    Actor *partner = actor->partner;
    Events *partner_events;
    Node *node;
    Attack *attack;
    Node *shield;
    s32 is_back;
    s32 is_blocked;
    s32 i, j;
    f32 radius, reach;

    actor->is_hit = 0;
    shield = actor->events.first;
    partner_events = &partner->events;
    is_back = is_turned(partner);
    node = partner_events->first;
    while (node != NULL) {
        attack = &node->event->attack;

        if (!(attack->flags & 1)) {
            if (!(attack->flags & 4))
                actor->partner->unknown_2006 = 0;
            node = node->next;
            continue;
        }
        actor->partner->unknown_2003 = 1;
        actor->partner->unknown_2006 = 0;
        func_001AD8A0(&actor->response);
        if (is_back)
            return 0;
        if (attack->radius)
            radius = 0.1f * attack->radius;
        else
            radius = 2.0f;
        radius *= actor->partner->body->scale;
        vu_subtract(step, node->end, node->start);
        scale_vector4(step, step, 0.5f);
        add(node->start, step, point);
        for (i = 0; i < 2; i++) {
            is_blocked = 0;
            for (j = 0; j < 22; j++) {
                if (actor->body->radii[j] <= 0.0f)
                    continue;
                reach = squared_distance_between_xyz_points(actor->joints[j], point);
                if (!(reach <= (radius + actor->body->radii[j]) * (radius + actor->body->radii[j])))
                    continue;
                remove_character_animation_event_by_type(partner_events, node->event->kind);
                blend(actor->hit_position, point, actor->joints[j], 0.5f);
                if (!is_turned(actor) && !actor->partner->unknown_2010 && !(attack->flags & 0x20) &&
                    events->count > 0) {
                    shield = find_character_animation_event_node_by_flags(shield, 4);
                    remove_character_animation_event_by_type(events, shield->event->kind);
                    message.position = actor->hit_position;
                    func_0021A570(8, &message);
                    func_001D9C50(actor, 1);
                    func_001EA470(1, 0x23, 0.0f, 0, 1.0f, NULL);
                    is_blocked = 1;
                    actor->unknown_2007 = 1;
                    record_character_animation_status_event(4, actor);
                    shield = shield->next;
                    break;
                }
                actor->attack = *(u8 **)(actor->partner->events.data + 0x1C) + (attack->type << 7);
                actor->attack_flags = attack->flags;
                actor->is_strong = (attack->flags & 0x10) != 0;
                actor->attacker = actor->partner;
                actor->is_hit = 1;
                return 1;
            }
            add(point, step, point);
            if (is_blocked)
                break;
        }
        node = node->next;
    }
    return 0;
}

#include "m2c_prelude.h"
typedef struct Sequence { u8 unknown_00[0xD4]; struct { u8 unknown_00[9]; s8 level; u8 unknown_0A[10]; } steps[8]; } Sequence;
typedef struct Actor {
    u8 unknown_0000[0xBA4]; s32 step; u8 unknown_0BA8[0x7A8]; s32 player; struct Actor *opponent; struct Actor *partner; u8 unknown_135C[0x450];
    s32 yaw; u8 unknown_17B0[0x274]; s32 hits; s32 extra_hits; u8 unknown_1A2C[0x2CC]; Sequence *sequence; u8 unknown_1CFC[0x314];
    s8 unknown_2010; u8 unknown_2011[4]; s8 is_partner; u8 unknown_2016[3]; s8 unknown_2019; u8 unknown_201A[6]; s8 unknown_2020;
} Actor;
typedef struct Score { s16 base; s16 hits; s16 total; s16 best; u8 unknown_08[0x40]; } Score;
typedef struct Data { u8 unknown_0000[0x8984]; s16 is_over; u8 unknown_8986[0x38]; Score scores[2]; } Data;
typedef struct Event { s32 player; s32 hits; s32 unknown_08[2]; } Event;
extern Data *g_render_data_base;
extern void func_0022AA80(s32, Event *);
extern s32 apply_character_animation_distance_delta(Actor *, f32, s32);
static inline s32 get_player(Actor *actor)
{
    return actor->is_partner ? actor->partner->player : actor->player;
}
static inline void add_hit(Actor *actor)
{
    u8 *data = (u8 *)g_render_data_base;

    ((Data *)data)->scores[get_player(actor)].hits++;
}
static inline s32 get_hits(Actor *actor)
{
    u8 *data = (u8 *)g_render_data_base;

    return ((Data *)data)->scores[get_player(actor)].hits;
}
static inline s32 get_base(Actor *actor)
{
    u8 *data = (u8 *)g_render_data_base;

    return ((Data *)data)->scores[get_player(actor)].base;
}
static inline void set_total(Actor *actor, s16 total)
{
    u8 *data = (u8 *)g_render_data_base;

    ((Data *)data)->scores[get_player(actor)].total = total;
}
static inline s32 get_total(Actor *actor)
{
    u8 *data = (u8 *)g_render_data_base;

    return ((Data *)data)->scores[get_player(actor)].total;
}
static inline void raise_best(Actor *actor, s32 total)
{
    u8 *data = (u8 *)g_render_data_base;
    Score *score = &((Data *)data)->scores[get_player(actor)];

    if (score->best < total)
        score->best = total;
}
static inline s32 is_behind(Actor *actor)
{
    f32 angle = 360.0f * ((f32)actor->yaw / 65536.0f);

    if (angle > 90.0f && angle < 270.0f)
        return 1;
    return 0;
}
static inline void notify_hit(Actor *actor, Actor *opponent)
{
    Event event;

    event.player = opponent->player;
    event.hits = actor->hits + actor->extra_hits;
    func_0022AA80(6, &event);
}
void func_001DE540(Actor *actor)
{
    Actor *opponent = actor->opponent;
    s32 hits;
    s32 allowed;

    actor->hits++;
    add_hit(actor);
    set_total(actor, get_base(actor) + get_hits(actor));
    raise_best(actor, get_total(actor));
    notify_hit(actor, opponent);
    if (g_render_data_base->is_over != 0)
        return;
    hits = actor->hits < 5 ? actor->hits : 5;
    if (opponent->unknown_2019 != 0) {
        opponent->unknown_2019 = 0;
        apply_character_animation_distance_delta(actor, -500.0f, 4);
    } else {
    allowed = 1;
    if (opponent->unknown_2010 != 0)
        allowed = 0;
    if (opponent->unknown_2020 != 0) {
        opponent->unknown_2020 = 0;
        allowed = 0;
    }
    if (allowed) {
        f32 amount = 200.0f;

        amount += hits * (45 - opponent->sequence->steps[opponent->step].level * 5);

        if (is_behind(actor))
            amount *= 0.5f;
        apply_character_animation_distance_delta(opponent, -amount, 0);
    }
    }
}

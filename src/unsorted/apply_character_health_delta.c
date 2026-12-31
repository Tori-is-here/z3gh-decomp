#include "m2c_prelude.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Traits {
    u8 unknown_00[0x48];
    s16 power;
} Traits;

typedef struct Actor Actor;

struct Actor {
    u8 unknown_0000[0x1350];
    s32 index;
    Actor *opponent;
    Actor *substitute;
    u8 unknown_135C[0x48];
    s16 pad;
    u8 unknown_13A6[0x41A];
    f32 health;
    f32 health_limit;
    u8 unknown_17C8[8];
    f32 finish_limit;
    u8 unknown_17D4[0x238];
    s32 attack;
    s32 defence;
    u8 unknown_1A14[0x10];
    s32 hits;
    u8 unknown_1A28[4];
    s32 total_damage;
    u8 unknown_1A30[0x2C4];
    Traits *traits;
    u8 unknown_1CF8[4];
    s32 finish_state;
    u8 unknown_1D00[0x2DA];
    s8 finish_level;
    u8 unknown_1FDB[9];
    s8 is_finish_blocked;
    u8 unknown_1FE5[0x13];
    s8 effect;
    u8 unknown_1FF9[0x12];
    s8 is_protected;
    u8 unknown_200C[9];
    s8 is_replaced;
    u8 unknown_2016[6];
    s8 is_first_hit;
    s8 unknown_201D;
};

typedef struct Statistics {
    s16 damage;
    u8 unknown_02[4];
    s16 special_hits;
    u8 unknown_08[0x1C];
    s16 is_first;
    s16 streak;
    u8 unknown_28[0x20];
} Statistics;

typedef struct Render {
    u8 unknown_0000[0x8938];
    s32 mode;
    u8 unknown_893C[0x8A];
    Statistics statistics[4];
    u8 unknown_8AE6[0x15];
    s8 is_started;
} Render;

typedef struct Message {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Message;

typedef struct Operation {
    s32 mask;
    s32 unknown_04;
    s16 values[4];
} Operation;

extern Render *g_render_data_base;
extern void func_001D9890(Actor *, u8, u8, f32);
extern void func_001DE380(Actor *);
extern void func_001DE540(Actor *);
extern f32 func_001D7160(Actor *, f32);
extern void apply_character_animation_value_delta(Actor *, f32, u32);
extern void func_0022AA80(s32, Message *);
extern void dispatch_character_operation_callback(s32, Operation *);

static inline s32 get_index(Actor *actor)
{
    if (actor->is_replaced != 0)
        return actor->substitute->index;
    return actor->index;
}

static inline void add_special(Actor *actor)
{
    u8 *data = (u8 *)g_render_data_base;
    ((Render *)data)->statistics[get_index(actor)].special_hits++;
}

static inline void add_damage(Actor *actor, s16 damage)
{
    u8 *data = (u8 *)g_render_data_base;
    ((Render *)data)->statistics[get_index(actor)].damage += damage;
}

static inline void set_first(Actor *actor, s16 value)
{
    u8 *data = (u8 *)g_render_data_base;
    ((Render *)data)->statistics[get_index(actor)].is_first = value;
}

static inline void set_streak(Actor *actor, s16 value)
{
    u8 *data = (u8 *)g_render_data_base;
    ((Render *)data)->statistics[get_index(actor)].streak = value;
}

static inline void set_health(Actor *actor, f32 value)
{
    actor->health = value;
}

static inline void set_effect(Actor *actor, s32 value)
{
    Operation operation;
    operation.mask = 1 << actor->index;
    operation.values[actor->index] = value;
    dispatch_character_operation_callback(0, &operation);
}

static inline s32 can_finish(Actor *actor, s32 flags)
{
    if (actor->finish_state != 7)
        return 0;
    if (flags & 0x1804)
        return 0;
    if (actor->finish_level <= 0)
        return 0;
    if (actor->is_finish_blocked != 0)
        return 0;
    if (actor->health < 1000.0f && actor->health < actor->opponent->finish_limit)
        return 1;
    return 0;
}

static inline s32 get_combo_rate(Actor *actor, s32 flags)
{
    s32 hits = MAX(actor->hits - 1, 0);
    s32 rate = 100 - hits * 3;
    rate = MAX(rate, 1);
    if (flags & 0x40)
        rate = 100;
    return rate;
}

/* Adds an amount to the health of a character, as damage or as healing, and updates what depends on it. */
s32 apply_character_health_delta(Actor *actor, s32 damage, s32 flags)
{
    Render *render = g_render_data_base;
    Message message;
    s32 is_final;
    s32 is_plain;
    s32 is_light;
    s32 defence;
    s32 combo;
    s32 rate;
    s32 amount;
    f32 total;
    if ((flags & 0x20) && actor->pad > -1 && (render->mode == 4 || render->mode == 5)) {
        f32 strength = 0.1f * damage;
        u8 length;
        u8 fade;
        strength = MIN(strength, 30.0f);
        length = MIN(damage * 2 + 30, 255);
        fade = MIN(length, 32);
        if (damage == 0) {
            length = 0x80;
            strength = 15.0f;
        }
        if (flags & 1)
            strength *= 1.2f;
        func_001D9890(actor, length, fade, strength);
    }
    if (render->mode != 4)
        return 0;
    if (damage < 0) {
        actor->health -= damage;
        actor->health = MIN(actor->health, actor->health_limit);
        if (actor->effect == -1)
            set_effect(actor, 0);
        return damage;
    }
    if (flags & 8)
        func_001DE540(actor);
    else if (flags & 0x10)
        func_001DE380(actor);
    if ((flags & 0x80) || (!(flags & 0x400) && damage == 0))
        return 0;
    is_final = flags & 0x400;
    if (actor->effect == -1)
        return 0;
    if (flags & 0x8000) {
        s32 power = 100;
        if (flags & 0x800)
            power += actor->traits->power;
        else
            power += actor->opponent->traits->power;
        damage = damage * power / 100;
    }
    is_plain = flags & 0x800;
    defence = 100;
    if (!is_plain)
        defence += actor->opponent->attack - actor->defence;
    defence = MAX(defence, 0);
    combo = get_combo_rate(actor, flags);
    rate = 100;
    if (flags & 1) {
        rate += 25;
        add_special(actor->opponent);
        message.a = actor->opponent->index;
        func_0022AA80(0x10, &message);
    }
    if (flags & 2)
        rate += 25;
    is_light = flags & 0x1000;
    if (is_light)
        rate >>= 1;
    amount = damage * defence / 100;
    amount = amount * combo / 100;
    amount = amount * rate / 100;
    total = amount;
    if (!(flags & 0x200))
        amount = func_001D7160(actor, total);
    if (is_final) {
        if (amount < actor->health)
            amount = actor->health;
    }
    amount = MAX(amount, 1);
    if (!is_plain) {
        actor->total_damage += amount;
        add_damage(actor, amount);
        message.a = actor->opponent->index;
        message.b = actor->index;
        message.c = amount;
        func_0022AA80(9, &message);
        if (!is_light && render->is_started <= 0) {
            render->is_started = 0;
            actor->is_first_hit = 1;
            func_0022AA80(0x11, &message);
            set_first(actor->opponent, 1);
        }
    }
    if (is_light)
        flags &= ~0x4000;
    if (flags & 0x6000)
        apply_character_animation_value_delta(actor, 0.1f * amount, flags & 0x4000 ? 1 : 0);
    actor->unknown_201D = 0;
    actor->health -= amount;
    set_streak(actor, 0);
    if (actor->health <= 0.0f || (flags & 0x400)) {
        total += actor->health;
        set_health(actor, (flags & 4) || actor->is_protected != 0 ? 0.1f : 0.0f);
    }
    if (actor->health <= 0.0f)
        set_effect(actor, -1);
    else if (can_finish(actor, flags))
        actor->effect = -1;
    return total;
}

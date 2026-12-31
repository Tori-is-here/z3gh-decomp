#include "m2c_prelude.h"

typedef struct Effect {
    u8 unknown_00[0x38];
    s32 state;
} Effect;

typedef struct Scene {
    u8 unknown_000[0x1A0];
    void *shadow;
    u8 unknown_1A4[4];
    Effect *extra;
    u8 unknown_1AC[8];
    Effect *aura;
    u8 unknown_1B8[4];
    Effect *effect;
    u32 flags;
} Scene;

typedef struct Player {
    u8 unknown_000[0x24];
    f32 power;
    f32 energy;
    u32 flags;
    u8 unknown_030[4];
    s16 is_busy;
    s16 state;
    u8 unknown_038;
    s8 side;
    u8 unknown_03A[0xC6];
    s16 mode;
} Player;

typedef struct Fighter {
    u8 unknown_0000[0x11E7];
    s8 level;
} Fighter;

typedef struct Task {
    u8 unknown_000[0xB4];
    Fighter *fighter;
    s32 kind;
    u8 unknown_0BC[0x1C];
    s32 step;
    u8 unknown_0DC[0xC4];
    u8 shadow[1];
} Task;

extern Player *D_00427A54;
extern Scene *D_00427D24;

typedef struct Clock {
    f32 step;
    u8 unknown_04[0xC];
} Clock;

extern Clock D_004D3468;
extern void func_002C60F0(s32);
extern void func_00247620(s32);
extern void func_00244FC0(s32, s32);
extern void func_002C5D90(Task *);
extern void func_0020B650(Effect *);
extern void func_0020BA90(Effect *);
extern void func_0020B530(u32, s32);

static inline void update_meters(Task *task, Player *player)
{
    f32 level = task->fighter->level / 99.0f;

    if (player->flags & 2) {
        player->power += 0.01f * D_004D3468.step;
        player->energy += 0.01f * D_004D3468.step;
        if (player->power > 1.0f)
            player->power = 1.0f;
        if (player->energy > 1.0f)
            player->energy = 1.0f;
    } else {
        player->power = level;
        if (player->power > 1.0f)
            player->power = 1.0f;
        if (player->is_busy || player->state == 40 || player->state >= 64)
            func_00247620(0);
        else
            player->energy = 0.0f;
    }
}

static inline void update_effect(Effect *effect)
{
    if (effect)
        func_0020B650(effect);
}

static inline void stop_effect(Effect *effect)
{
    if (effect)
        func_0020BA90(effect);
}

static inline void update_effects(Task *task)
{
    Player *player = D_00427A54;

    update_effect(D_00427D24->aura);
    update_effect(D_00427D24->effect);
    if (task->step != 5 && (player->flags & 0x20)) {
        stop_effect(D_00427D24->aura);
        stop_effect(D_00427D24->effect);
        player->flags &= ~0x20;
    }
}

static inline void update_extra(Task *task)
{
    func_0020B530(0x400010, 1);
    if (D_00427D24->extra) {
        Effect **extra;

        func_0020B650(D_00427D24->extra);
        extra = &D_00427D24->extra;
        if ((*extra)->state < 0)
            *extra = 0;
        D_00427D24->shadow = task->shadow;
    }
}

void func_002C7920(Task *task)
{
    Player *player = D_00427A54;

    if (player->mode != 1)
        return;
    if (D_00427D24->flags & 1)
        return;
    func_002C60F0(task->kind);
    update_meters(task, player);
    func_00244FC0(0, player->side);
    if (player->state == 14)
        func_002C5D90(task);
    update_effects(task);
    update_extra(task);
}

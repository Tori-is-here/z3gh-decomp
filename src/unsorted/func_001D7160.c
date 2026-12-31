#include "m2c_prelude.h"

typedef struct Items {
    u8 unknown_00[0x34];
    s16 count;
    s16 items[1];
} Items;

typedef struct Actor {
    u8 unknown_0000[0x1CF4];
    Items *items;
    u8 unknown_1CF8[0x2C0];
    f32 bonus;
} Actor;

typedef struct Action {
    u8 unknown_00[0x15];
    u8 kind;
    s16 rate;
    s16 cost;
    u8 unknown_1A[0xE];
} Action;

extern Action g_character_action_metadata_records[];
extern s32 apply_character_animation_distance_delta(Actor *, s32, f32);

static inline f32 clamp(f32 value)
{
    return value <= 1.0f ? (value < 0.0f ? 0.0f : value) : 1.0f;
}

f32 func_001D7160(Actor *actor, f32 damage)
{
    s32 i;

    for (i = 0; i < actor->items->count; i++) {
        s16 item = actor->items->items[i];

        if (item > 0) {
            Action *action = &g_character_action_metadata_records[item];

            switch (action->kind) {
            case 0x12:
                damage *= clamp(0.01f * (100.0f - action->rate * (100.0f + actor->bonus) / 100.0f));
                break;
            case 0x13: {
                f32 absorbed = damage * (0.01f * (action->rate * (100.0f + actor->bonus) / 100.0f));
                s32 cost = (s32)(0.01f * (absorbed * action->cost)) * 10;

                if (cost > 0) {
                    s32 paid = apply_character_animation_distance_delta(actor, 4, cost);

                    apply_character_animation_distance_delta(actor, 4, -paid);
                    apply_character_animation_distance_delta(actor, 0, cost);
                    absorbed *= (f32)paid / (f32)cost;
                    damage -= absorbed;
                }
                break;
            }
            }
        }
    }
    return damage;
}

#include "m2c_prelude.h"

typedef struct Setup {
    u8 unknown_000[0x11A];
    u16 low_health_rate;
    u16 far_rate;
} Setup;

typedef struct Range {
    s16 minimum;
    s16 maximum;
} Range;

typedef struct Bank {
    s32 unknown_00[2];
    Setup *setup;
    Range *range;
    u8 unknown_10[0xB0];
} Bank;

typedef struct Character {
    u8 unknown_0000[0x1350];
    s32 bank;
    u8 unknown_1354[0x46C];
    f32 health;
    f32 health_limit;
} Character;

extern s16 D_00427A40;
extern s16 D_00427A42;
extern s16 D_00427A44;
extern Bank D_00541920[];
extern u32 advance_pseudorandom_state(s32);
extern f32 measure_maximum_context_planar_distance(s32);

/* Chooses one of three distances by chance, with weights that depend on health and distance. */
s32 func_002396C0(Character *character)
{
    Bank *bank = &D_00541920[character->bank];
    Setup *setup = bank->setup;
    Range *range = bank->range;
    u16 weights[3];
    f32 distance;
    s32 total;
    s32 index;
    s32 value;
    s32 i;
    ((s16 *)weights)[0] = D_00427A40;
    ((s16 *)weights)[1] = D_00427A42;
    ((s16 *)weights)[2] = D_00427A44;
    distance = measure_maximum_context_planar_distance(0);
    if (character->health < 0.2f * character->health_limit)
        weights[0] = weights[0] * setup->low_health_rate >> 8;
    if (!(distance < range->maximum))
        weights[2] = weights[2] * setup->far_rate >> 8;
    total = 0;
    for (i = 0; i < 3; i++)
        total += weights[i];
    index = -1;
    value = advance_pseudorandom_state(0x20) / 10 % total;
    while ((value -= weights[++index]) >= 0)
        ;
    return index;
}

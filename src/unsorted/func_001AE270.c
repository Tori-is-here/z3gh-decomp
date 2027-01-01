#include "m2c_prelude.h"

typedef struct Record {
    s16 unknown_00;
    s16 unknown_02;
    s16 unknown_04;
    s16 unknown_06;
    s16 unknown_08;
    s16 unknown_0A;
    s16 unknown_0C;
    s16 unknown_0E;
    s16 unknown_10;
    s16 unknown_12;
    s16 unknown_14;
    s16 unknown_16;
    s16 unknown_18;
    s16 unknown_1A;
    s16 unknown_1C;
    s16 unknown_1E;
    s16 unknown_20;
    s16 unknown_22;
    s16 unknown_24;
    s16 unknown_26;
    s16 unknown_28;
    s16 unknown_2A;
    s16 unknown_2C;
    s16 unknown_2E;
    s16 unknown_30;
    s16 unknown_32;
    s16 unknown_34;
    s16 unknown_36;
    s16 unknown_38;
    s16 unknown_3A;
    s16 unknown_3C;
    s16 unknown_3E;
    s16 unknown_40;
    s16 unknown_42;
    s16 unknown_44;
    s16 unknown_46;
} Record;

typedef struct Fighter {
    u8 unknown_0000[0x17C0];
    f32 unknown_17C0;
    u8 unknown_17C4[0x10];
    f32 unknown_17D4;
    u8 unknown_17D8[0x858];
} Fighter;

typedef struct Battle {
    u8 unknown_0000[0x830];
    Fighter fighters[2];
    u8 unknown_4890[0x40B8];
    f32 frames;
    u8 unknown_894C[0x72];
    Record records[2];
} Battle;

typedef struct Result {
    u8 unknown_00[0x14];
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
    s32 unknown_38;
    s32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
    s32 unknown_48;
    s32 unknown_4C;
    s32 unknown_50;
    s32 unknown_54;
    s32 unknown_58;
    s32 unknown_5C;
    s32 unknown_60;
    s32 unknown_64;
    s32 unknown_68;
    s32 unknown_6C;
    s32 bonus;
    s32 unknown_74;
    s32 unknown_78;
    s32 unknown_7C;
    s32 unknown_80;
    s32 unknown_84;
    s32 unknown_88;
    s32 unknown_8C;
} Result;

extern Battle *D_00428160;
extern s8 D_0046A5CD[];

static inline s32 limit_s16(s16 value)
{
    return value < 9999 ? value : 9999;
}

static inline s32 limit_u16(u16 value)
{
    return value < 9999 ? value : 9999;
}

/* Copies the figures of the player's side, and a few of the opponent's, from the battle to its result.
 * Three of them stop at 9999. */
void func_001AE270(Result *result)
{
    Fighter *fighter;
    Battle *battle;
    Record *record;
    Record *other;
    s32 side;

    side = D_0046A5CD[0];
    battle = D_00428160;
    fighter = &battle->fighters[side];
    record = &battle->records[side];
    other = &battle->records[1 - side];

    result->unknown_14 = limit_u16(other->unknown_08);
    result->unknown_18 = limit_s16(other->unknown_06);
    result->unknown_1C = limit_u16(other->unknown_0A);
    result->unknown_20 = (s32)fighter->unknown_17C0;
    result->unknown_24 = (s32)fighter->unknown_17D4;
    result->unknown_28 = record->unknown_0C;
    result->unknown_2C = record->unknown_0E;
    result->unknown_30 = record->unknown_10;
    result->unknown_34 = record->unknown_12;
    result->unknown_38 = record->unknown_14;
    result->unknown_3C = record->unknown_16;
    result->unknown_40 = record->unknown_18;
    result->unknown_44 = (s32)battle->frames / 60;
    result->unknown_48 = record->unknown_1A;
    result->unknown_4C = record->unknown_1E;
    result->unknown_50 = record->unknown_20;
    result->unknown_54 = record->unknown_22;
    result->unknown_58 = record->unknown_24;
    result->unknown_5C = other->unknown_26;
    result->unknown_60 = record->unknown_28;
    result->unknown_64 = record->unknown_2A;
    result->unknown_68 = record->unknown_2C;
    result->unknown_6C = record->unknown_2E;

    result->bonus = 0;
    if (record->unknown_32)
        result->bonus = 1;
    if (record->unknown_36)
        result->bonus = 2;
    if (record->unknown_34)
        result->bonus = 3;

    result->unknown_74 = record->unknown_3A;
    result->unknown_78 = record->unknown_3E;
    result->unknown_7C = record->unknown_3C;
    result->unknown_80 = record->unknown_38;
    result->unknown_84 = record->unknown_40;
    result->unknown_88 = record->unknown_42;
    result->unknown_8C = record->unknown_44;
}

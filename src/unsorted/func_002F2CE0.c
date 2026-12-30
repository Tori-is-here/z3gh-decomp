#include "m2c_prelude.h"

typedef struct Slot {
    f32 position[4];
    s16 character, costume, unknown_14, unknown_16, unknown_18, unknown_1A, unknown_1C, unknown_1E, unknown_20;
    s32 unknown_24, unknown_28, unknown_2C, unknown_30;
    s16 capsules[8];
    s16 unknown_44, unknown_46, unknown_48, unknown_4A, unknown_4C;
} Slot;
extern u8 D_00578830[];
extern s16 D_00422B30[];
extern u16 D_00410340[], D_00410220[], D_00410280[], D_004102B0[], D_004102E0[], D_00410250[], D_00410310[];
void func_002F2CE0(s8 *profile, s32 side, s32 level)
{
    Slot *slot = (Slot *)(D_00578830 + (side & 0xFF) * 0x50 + 0x5E50);

    slot->position[0] = side ? 15.0f : -15.0f;
    slot->position[1] = 0.0f;
    slot->position[2] = 0.0f;
    slot->position[3] = 1.0f;
    slot->character = D_00422B30[profile[0xBA0]];
    slot->costume = profile[0xBA1];
    slot->unknown_14 = 0;
    slot->unknown_16 = 0;
    slot->unknown_18 = 8;
    slot->unknown_1A = level;
    slot->unknown_1C = D_00410340[profile[0xBAB]];
    slot->unknown_1E = 1;
    slot->unknown_20 = 0;
    slot->unknown_24 = D_00410220[profile[0xBA5]] + 3000;
    slot->unknown_28 = D_00410220[profile[0xBA5]] + 3000;
    slot->unknown_2C = -1;
    slot->unknown_30 = 7000;
    slot->capsules[0] = *(s16 *)(profile + 0xBB0);
    slot->capsules[1] = *(s16 *)(profile + 0xBB2);
    slot->capsules[2] = *(s16 *)(profile + 0xBB4);
    slot->capsules[3] = *(s16 *)(profile + 0xBB6);
    slot->capsules[4] = *(s16 *)(profile + 0xBB8);
    slot->capsules[5] = *(s16 *)(profile + 0xBBA);
    slot->capsules[6] = *(s16 *)(profile + 0xBBC);
    slot->capsules[7] = *(s16 *)(profile + 0xBBE);
    slot->unknown_44 = D_00410280[profile[0xBA7]];
    slot->unknown_46 = D_004102B0[profile[0xBA8]];
    slot->unknown_48 = D_004102E0[profile[0xBA9]];
    slot->unknown_4A = D_00410250[profile[0xBA6]];
    slot->unknown_4C = D_00410310[profile[0xBAA]];
}

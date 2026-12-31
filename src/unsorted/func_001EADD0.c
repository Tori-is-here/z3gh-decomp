#include "m2c_prelude.h"
typedef struct Battle {
    u8 unknown_00;
    s8 unknown_01;
    u8 unknown_02[6];
    s64 characters;
    s32 stages;
    u8 unknown_14[0xA];
    s8 stage;
    s8 picks[2];
} Battle;
typedef struct Stage { s16 number; s16 unknown_02; } Stage;
extern Battle D_0046A5B0;
extern const s16 D_00422B30[];
extern const Stage D_0040C390[];
extern s8 *D_00403070[];
extern u32 advance_pseudorandom_state(s32);
extern void func_001B33D0(s32);
extern void *memset(void *, s32, u32);
void func_001EADD0(void)
{
    s32 available[38];
    s64 characters;
    s32 stages;
    s32 count;
    s32 side;
    s32 number;
    s32 remaining;
    s32 stage;
    s32 left;
    s32 i;
    s32 j;
    s32 found;
    s32 k;
    s8 *group;

    memset(available, 0, sizeof(available));
    characters = D_0046A5B0.characters;
    count = 0;
    for (i = 0; i < 38; i++) {
        if (characters & ((s64)1 << D_00422B30[i])) {
            available[i] = 1;
            count++;
        }
    }
    for (side = 0; side < 2; side++) {
        if (count > 0) {
            left = advance_pseudorandom_state(0x20) % count;
            number = -1;
            do {
                if (available[++number] != 0)
                    left--;
            } while (left >= 0);
            D_0046A5B0.picks[side] = D_00422B30[number];
            available[number] = 0;
            count--;
            for (j = 0; D_00403070[j] != 0; j++) {
                group = D_00403070[j];
                found = 0;
                for (k = 0; group[k] >= 0; k++) {
                    if (number == group[k]) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    for (k = 0; group[k] >= 0; k++) {
                        available[group[k]] = 0;
                        count--;
                    }
                    break;
                }
            }
        } else {
            D_0046A5B0.picks[side] = 0;
        }
    }
    memset(available, 0, sizeof(available));
    stages = D_0046A5B0.stages;
    count = 0;
    for (i = 0; i < 12; i++) {
        if (stages & (1 << i)) {
            available[i] = 1;
            count++;
        }
    }
    if (count > 0) {
        remaining = advance_pseudorandom_state(0x20) % count;
        stage = -1;
        do {
            if (available[++stage] != 0)
                remaining--;
        } while (remaining >= 0);
    } else {
        stage = 0;
    }
    D_0046A5B0.stage = D_0040C390[stage].number;
    D_0046A5B0.unknown_01 = 0;
    func_001B33D0(0);
}

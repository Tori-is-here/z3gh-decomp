#include "m2c_prelude.h"

typedef struct Save {
    u8 unknown_0000[0x90];
    u64 characters;
    u8 unknown_0098[0xC];
    u16 stages;
    s8 flags[3];
    u8 unknown_00A9[0xD617];
} Save;
extern Save D_00543C90[2];
extern s32 D_004283D8[2];
extern u64 D_0046A5B8[];
extern s32 D_0046A5C0[];
extern s8 D_0046A5C4[];
extern s8 D_0046A5C5[];
extern s8 D_0046A5C6[];
extern void func_00282270(void *, s64);
void func_003158A0(void **work)
{
    s32 j;
    s32 i;
    for (i = 0; i < 2; i++) {
        if ((D_004283D8[i] & 0x7FFF) == 4) {
            Save *save = &D_00543C90[i];
            *D_0046A5B8 |= save->characters;
            *D_0046A5C0 |= save->stages;
            *D_0046A5C4 |= save->flags[0];
            *D_0046A5C5 |= save->flags[1];
            *D_0046A5C6 |= save->flags[2];
        }
    }

    for (j = 0; j < 2; j++)
        func_00282270(work[j + 2], *D_0046A5B8);
}

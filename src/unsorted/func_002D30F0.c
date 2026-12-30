#include "m2c_prelude.h"

s32 func_002D2B50(u8 *a, s16 *b);
extern s16 D_00427D48[4];
extern u8 **D_004284E8;

typedef struct { s16 v[4]; } S16x4;
s32 func_002D30F0(void)
{
    s16 key[4];
    s32 *temp_s0;
    u8 *temp_v1;
    u8 *a0;
    *((S16x4 *)key) = *((S16x4 *)D_00427D48);
    temp_s0 = (s32 *)(((u8 *)D_004284E8) + 0x20);
    temp_v1 = *D_004284E8;
    a0 = temp_v1 + 0x1360;
    if (temp_v1[0xCB2] == 1 && func_002D2B50(a0, key) != 0) {
        *temp_s0 += 1;
    }
    return *temp_s0 >= 1;
}

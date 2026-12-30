#include "m2c_prelude.h"

s32 func_002D2B50();
extern s16 D_00427D40[4];
extern u8 *D_004284E8;

typedef struct { s16 v[4]; } S16x4;
s32 func_002D31E0(void)
{
    S16x4 sp28;
    s32 *s0;
    u8 *v1;
    u8 *a0;
    s32 v0;
    sp28 = *((S16x4 *)D_00427D40);
    s0 = D_004284E8 + 0x20;
    v1 = *((u8 **)D_004284E8);
    a0 = v1 + 0x1360;
    if (v1[0xCB2] == 1) {
        v0 = func_002D2B50(a0, &sp28);
        if (s0[0] < v0) {
            s0[0] = v0;
            s0[1] = s0[1] + 1;
        }
    }
    return s0[1] >= 3;
}

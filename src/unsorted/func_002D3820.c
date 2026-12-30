#include "m2c_prelude.h"

extern void (*const D_0040F6E0[])();
extern u8 *D_00428160;
extern u8 *D_004284E8;

void func_002D3820(void)
{
    u8 *p;
    if (!(*((f32 *)(D_004284E8 + 0x18)) < 180.0f)) {
        p = D_004284E8;
        if (p != 0) {
            *((s32 *)(p + 8)) = 3;
            *((f32 *)(p + 0x1C)) = -(*((f32 *)(D_00428160 + 0x8930)));
            *((f32 *)(p + 0x18)) = 0.0f;
            D_0040F6E0[*((s32 *)(p + 8))]();
        }
    }
}

#include "common.h"

void func_0019E8D0(s32);

extern s32 D_003DEA90;

void func_0019E868(void)
{
    s32 i;
    s32 temp_v0;
    D_003DEA90 += 1;
    for (i = 0; i < 8; i++) {
        temp_v0 = *(s32 *)((u8 *)((u8 *)&D_003DEA90 + 0x54) + i * 4);
        if (temp_v0 != 0) {
            func_0019E8D0(temp_v0);
        }
    }
}

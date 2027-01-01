#include "common.h"

void *memcpy(void *, const void *, u32);

void func_001784A8(void *arg0, void *arg1, s32 arg2)
{
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_v0;
    void *temp_a3;

    temp_a3 = arg0 + 0x148;
    temp_v0 = (*(s32 *)((u8 *)temp_a3 + 8));
    temp_a2 = (*(s32 *)((u8 *)temp_a3 + 4)) - temp_v0;
    temp_a2_2 = (arg2 < temp_a2) ? arg2 : temp_a2;
    (*(s32 *)((u8 *)temp_a3 + 8)) = (s32)(temp_v0 + temp_a2_2);
    memcpy((*(s32 *)((u8 *)arg0 + 0x148)) + temp_v0, arg1, (u32)temp_a2_2);
}

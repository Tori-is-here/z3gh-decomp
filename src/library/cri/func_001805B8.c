#include "common.h"

void func_001805B8(void *arg0, s32 arg1, s32 arg2)
{
    void *temp_a0;

    temp_a0 = arg0 + 0x3E8;
    (*(s32 *)((u8 *)arg0 + 0x3E8)) = arg1;
    (*(s32 *)((u8 *)temp_a0 + 4)) = arg2;
    (*(s32 *)((u8 *)temp_a0 + 8)) = 0;
}

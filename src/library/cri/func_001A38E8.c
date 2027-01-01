#include "common.h"

void func_001A38E8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3)
{
    void *temp_a0;

    temp_a0 = arg0 + 8;
    *arg3 = (*(s32 *)((u8 *)arg0 + 8));
    *arg1 = (*(s32 *)((u8 *)temp_a0 + 4));
    *arg2 = (*(s32 *)((u8 *)temp_a0 + 8));
}

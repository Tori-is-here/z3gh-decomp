#include "common.h"

void func_0017CD68(void *arg0, s32 arg1, u32 arg2)
{
    s32 *target = (s32 *)arg0 + arg2;
    u32 i;

    i = arg2 & 15;
    while (i != 0) {
        *--target = arg1;
        i--;
    }
    arg2 >>= 4;
    while (arg2 != 0) {
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        *--target = arg1;
        arg2--;
    }
}

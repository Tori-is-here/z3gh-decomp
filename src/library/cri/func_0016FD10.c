#include "common.h"

extern s32 D_003D8198;
extern s32 D_003D81A0[];

void *memset(void *, s32, u32);

void func_0016FD10(void)
{
    if (D_003D8198 == 0)
        memset(D_003D81A0, 0, 0xC00);
    D_003D8198++;
}

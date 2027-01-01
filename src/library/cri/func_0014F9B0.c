#include "common.h"

extern s32 D_003B7358;
extern s32 D_003B7360[];

void *memset(void *, s32, u32);

void func_0014F9B0(void)
{
    if (D_003B7358 == 0)
        memset(D_003B7360, 0, 0x300);
    D_003B7358++;
}

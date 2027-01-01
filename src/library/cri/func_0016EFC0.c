#include "common.h"

extern s32 D_003D3C78;
extern s32 D_003D3C80[];

void *memset(void *, s32, u32);

void func_0016EFC0(void)
{
    if (D_003D3C78 == 0)
        memset(D_003D3C80, 0, 0x480);
    D_003D3C78++;
}

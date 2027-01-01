#include "common.h"

extern void *volatile D_003C7DD0;
extern s32 D_003C7D98[];

void *memset(void *, s32, u32);

void func_001652B0(void)
{
    D_003C7DD0;

    memset(D_003C7D98, 0, 0x38);
}

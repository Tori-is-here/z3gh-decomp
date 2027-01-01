#include "common.h"

s32 disable_interrupts(void);
void enable_interrupts(void);

void func_001097D0(s32 arg0)
{
    s32 enabled = disable_interrupts();

    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = arg0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    if (enabled)
        enable_interrupts();
}

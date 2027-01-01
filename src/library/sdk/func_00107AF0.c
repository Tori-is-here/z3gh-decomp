#include "common.h"

s32 disable_interrupts(void);
s32 enable_interrupts(void);
void func_00109BD8(void);

s32 func_00107AF0(void)
{
    s32 enabled = disable_interrupts();

    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 &= ~0x100;
    *(volatile u32 *)0x1000B400 &= ~0x100;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    if (enabled)
        enable_interrupts();
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    func_00109BD8();
    return 1;
}

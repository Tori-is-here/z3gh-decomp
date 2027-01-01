#include "common.h"

#define INTC_STAT (*(volatile u32 *)0x1000F000)

s32 disable_interrupts(void);
s32 enable_interrupts(void);
void func_0010A5D0(volatile s32 *, s64 *);

void func_0010A6F0(void)
{
    {
        s32 enabled = disable_interrupts();
        INTC_STAT = 4;
        __asm__ volatile("sync");
        if (enabled)
            enable_interrupts();
    }
    while ((INTC_STAT & 4) == 0)
        ;
    {
        s32 enabled = disable_interrupts();
        INTC_STAT = 4;
        __asm__ volatile("sync");
        if (enabled)
            enable_interrupts();
    }
}

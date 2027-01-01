/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_001095D0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _sceMpegStopIpuDma: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039a8e8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
void func_001095D0(void)
{
    int oldstat;
    oldstat = disable_interrupts();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B000 = 0;
    *(volatile unsigned int *)0x1000B400 = 0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFFU;
    if (oldstat != 0)
        enable_interrupts();
    *(volatile unsigned int *)0x1000B020 = 0;
    *(volatile unsigned int *)0x1000B420 = 0;
    *(volatile unsigned int *)0x10002010 = 0x40000000;
}

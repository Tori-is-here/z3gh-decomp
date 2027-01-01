/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd/kfiv_bit.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/bit.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

void setD3_CHCR(int chcr)
{
    disable_interrupts();
    *((volatile int *)0x1000F590) = *((volatile int *)0x1000F520) | 0x10000;
    *((volatile int *)0x1000B000) = chcr;
    *((volatile int *)0x1000F590) = *((volatile int *)0x1000F520) & 0xFFFEFFFF;
    enable_interrupts();
}

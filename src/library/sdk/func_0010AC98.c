/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_cache.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/cache.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
void _sceIDC(u32, u32);
void func_0010AC98(u32 start, u32 end)
{
    u32 s;

    __asm__ volatile("mfc0 %0, $12" : "=r"(s));
    s &= 0x10000;
    if (s) {
        disable_interrupts();
    }
    _sceIDC(start & 0xFFFFFFC0, end & 0xFFFFFFC0);
    if (s) {
        enable_interrupts();
    }
}

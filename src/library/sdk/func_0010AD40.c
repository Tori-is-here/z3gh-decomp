/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010AD30.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
int _DisableIntc(int);
int func_0010AD40(int ch)
{
    int eie, ret;
    __asm__ volatile("mfc0 %0, $12" : "=r"(eie));
    eie &= 0x10000;
    if (eie) {
        disable_interrupts();
    }
    ret = _DisableIntc(ch);
    __asm__ volatile("sync");
    if (eie) {
        enable_interrupts();
    }
    return ret;
}

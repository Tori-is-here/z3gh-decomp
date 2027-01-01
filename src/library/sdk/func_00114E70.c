/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003B6B90: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b2cd0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
extern void func_00114C10(int mode);
extern unsigned long func_00115478(void);
extern void func_00114F80(unsigned long t);
int func_00114E70(void)
{
    int state;
    int mode;

    state = disable_interrupts();
    mode = *(volatile int *)0x10001010;
    if (mode & 0x80) {
        if (state != 0) {
            enable_interrupts();
        }
        return 1;
    }
    func_00114C10((mode & 0xFFFFF3FF) | 0x80);
    func_00114F80(func_00115478());
    if (state != 0) {
        enable_interrupts();
    }
    return 0;
}

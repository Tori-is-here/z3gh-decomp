/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003B1F28: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b1f28.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
extern int func_0010CDB8();
extern void func_0010C048();
void format_deci2_debug_output(char *fmt, ...)
{
    int ctx;
    int intr;
    ctx = 0;
    intr = disable_interrupts();
    func_0010C048(func_0010CDB8, &ctx, 0xFFFFFFFFU, fmt, (char *)__builtin_next_arg(fmt) - 0x38);
    if (intr) {
        enable_interrupts();
    }
}

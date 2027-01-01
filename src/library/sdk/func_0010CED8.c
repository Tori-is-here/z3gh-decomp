/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
void func_0010CDB8(void);
int func_0010C048(void *, int *, unsigned int, int, int);
void func_0010CED8(int a, int b)
{
    int x;
    int intr;

    x = 0;
    intr = disable_interrupts();
    func_0010C048(func_0010CDB8, &x, -1, a, b);
    if (intr) {
        enable_interrupts();
    }
}

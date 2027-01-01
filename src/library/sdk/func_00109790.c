/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_001095D0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0039C3E8: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0031edd0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void func_0010CE90(void *buf, int size, int a, int b);
extern void func_00109738(int a0, void *buf);
void func_00109790(int a0, int a1, int a2)
{
    char buf[0x100];
    func_0010CE90(buf, 0x100, a1, a2);
    func_00109738(a0, buf);
}

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0035FD98: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0033d2d0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern void func_001A4808(int a0, int a1, int a2);
void func_001A4780(int a0, int a1, int a2)
{
    int u = (a2 / 2) * 2;
    int v = (a1 / 2) * 2;
    func_001A4808(a0 + 0x4, u, v);
    func_001A4808(a0 + 0x14, u >> 1, v >> 1);
    func_001A4808(a0 + 0x24, u >> 1, v >> 1);
}

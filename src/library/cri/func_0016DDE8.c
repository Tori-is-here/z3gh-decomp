/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00337D20: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00331ce0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_003D08D8;
extern int D_003D08D0;
extern int D_003D090C;
extern int D_003D08EC;
extern int D_003D3360;
extern int D_003D0914;
extern void func_00112700(int a0);
extern void func_001670E8(int a0);
extern void func_0016D418(void);
extern void func_0016DC68(void);
extern void func_001673C0(void);
extern void func_00171108(void);
extern void func_00170BC8(void);
void func_0016DDE8(void)
{
    int n;
    if (D_003D08D8 == 1) {
        if (D_003D08D0 <= 0) {
            return;
        }
    }
    n = D_003D090C - 1;
    D_003D090C = n;
    if (n == 0) {
        func_00112700(D_003D08EC);
        D_003D08EC = 0;
        func_001670E8(D_003D3360);
        D_003D3360 = 0;
        func_00112700(D_003D0914);
        D_003D0914 = 0;
        func_0016D418();
        func_0016DC68();
        func_001673C0();
        func_00171108();
        func_00170BC8();
    }
}

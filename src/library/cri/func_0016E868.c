/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00338638: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003272c0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern void func_0016EF18(void);
extern void func_0016E6A8(char *p);
extern void func_0016EF30(void);
extern void func_00166978(void);
extern void func_00170F58(void);
extern int D_003D08D8;
extern int D_003D08D0;
extern char D_003D2D20[];
void func_0016E868(void)
{
    int s1;
    char *s0;
    int s2;
    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        return;
    }
    s2 = 1;
    func_0016EF18();
    s0 = D_003D2D20;
    s1 = 15;
    do {
        if (*s0 == s2) {
            func_0016E6A8(s0);
        }
        s1--;
        s0 += 0x64;
    } while (s1 >= 0);
    func_0016EF30();
    func_00166978();
    func_00170F58();
}

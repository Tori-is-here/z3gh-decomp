/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0039D5B8: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039d5b8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern char D_00414498[];
extern void func_00104938(void *s);
extern void func_00107E58(int h);
extern void func_001095D0(void);
extern void func_00109670(void *s);
extern void func_00103018(void *s, int f);
extern void func_00109738(void *s, char *msg);
int func_00103478();
int func_00103238(char *s)
{
    long long top;
    unsigned int bp;
    unsigned int k;
    int n;
    int r;
    int ok;
    int res;
    unsigned int v;

    *(int *)(s + 0x820) = 0;
    *(int *)(s + 0x824) = 0;
    n = *(int *)(s + 0x13C) * *(int *)(s + 0x140);
    if (*(int *)(s + 0x184) != 3)
        n = n >> 1;
    do {
        r = func_00103478(s, n);
    } while (r == 1 || r == 3);
    ok = 1;
    func_00104938(s);
    func_00104938(s);
    if ((*(volatile unsigned int *)0x1000B020) != 0 &&
        ((*(volatile unsigned int *)0x10002010) & 0x4000) == 0) {
        do {
            if ((*(volatile unsigned int *)0x1000B420) == 0 &&
                ((*(volatile unsigned int *)0x1000B400) & 0x100) == 0)
                func_00107E58(*(int *)(s + 0x868));
            if (*(int *)(s + 0x878) != 0) {
                func_001095D0();
                res = 0;
                goto skip;
            }
        } while ((*(volatile unsigned int *)0x1000B020) != 0 &&
                 ((*(volatile unsigned int *)0x10002010) & 0x4000) == 0);
    }
    bp = (*(volatile unsigned int *)0x10002020);
    top = (*(volatile long long *)0x10002030);
    *(int *)(s + 0x848) = (int)top;
    if (top < 0) {
        k = bp & 0x1F;
        if (k != 0)
            v = 0x20 - k;
        else
            v = 0;
    } else {
        v = 0x20;
    }
    *(int *)(s + 0x84C) = v;
    if (((*(volatile unsigned int *)0x10002010) & 0x4000) != 0) {
        func_00109670(s);
        ok = 0;
    }
    res = ok;
skip:
    if (res == 0) {
        if (*(int *)(s + 0x878) != 0)
            return 4;
        r = 2;
    }
    while ((((*(volatile unsigned int *)0x1000D400) >> 8) & 1) != 0)
        ;
    if (r == 0)
        func_00103018(s, *(int *)(s + 0x820) == 0);
    if ((unsigned int)(r - 1) < 2)
        func_00109738(s, D_00414498);
    return (unsigned int)r < 1;
}

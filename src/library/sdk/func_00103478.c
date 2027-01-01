/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _slice0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039d7f8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct Blk {
    int f00, f04, f08, f0C, f10, f14, f18, f1C;
} Blk;
extern char D_004144B8[];
extern void func_00104938(void *s);
extern void func_00107E58(int h);
extern void func_001095D0(void);
extern void func_00109670(void *s);
extern void func_00103018(void *s, int f);
extern void func_00109738(void *s, char *msg);
int func_00103D70();
int func_00102940();
int func_001042C8();
int func_00104810();
int func_00104978();
int func_00105AF8();
int func_00103478(char *s, int nmb)
{
    Blk b;
    int p1[4];
    int p2[4];
    int mba;
    int ninc;
    int v48;
    int v4C;
    int v50;
    long long top;
    unsigned int bp;
    unsigned int k;
    unsigned int v;
    int r;
    int ok;
    int res;
    int rc;

    mba = 0;
    ninc = 0;
    r = func_00105AF8(s, nmb, &mba, &ninc, &b);
    if (r != 0)
        return r;
    *(int *)(s + 0x12C) = 0;
    for (;;) {
        if (mba >= nmb)
            return 0;
        ok = 1;
        *(int *)(s + *(int *)(s + 0x820) * 0x140 + 0x6DC) = 0;
        func_00104938(s);
        while ((*(volatile unsigned int *)0x1000B020) != 0 &&
               ((*(volatile unsigned int *)0x10002010) & 0x4000) == 0) {

            if ((*(volatile unsigned int *)0x1000B420) == 0 &&
                ((*(volatile unsigned int *)0x1000B400) & 0x100) == 0)
                func_00107E58(*(int *)(s + 0x868));
            if (*(int *)(s + 0x878) != 0) {
                func_001095D0();
                res = 0;
                goto skip;
            }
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
            if (*(int *)(s + 0x878) == 0)
                rc = 2;
            else
                rc = 4;
            return rc;
        }
        if (ninc == 0) {
            if (func_00104810(s, 0x17) == 0 || *(int *)(s + 0x12C) != 0) {
                *(int *)(s + 0x12C) = 0;
                return 3;
            }
            ninc = func_001042C8(s);
            if (*(int *)(s + 0x12C) != 0) {
                *(int *)(s + 0x12C) = 0;
                return 1;
            }
        }
        if (mba >= nmb) {
            func_00109738(s, D_004144B8);
            return 2;
        }
        if (ninc == 1) {
            if (func_00103D70(s, &v48, &v4C, &v50, &b, p1, p2) == 0) {
                *(int *)(s + 0x12C) = 0;
                return 1;
            }
        } else {
            if (func_00104978(s, &b, &v4C, p1, &v48) == 0) {
                *(int *)(s + 0x12C) = 0;
                return 2;
            }
        }
        if (func_00102940(s, mba, ninc, v48, v4C, &b, p1, p2) == 0) {
            *(int *)(s + 0x12C) = 0;
            return 2;
        }
        if (mba != 0)
            func_00103018(s, *(int *)(s + 0x820) ^ 1);
        mba = mba + 1;
        *(int *)(s + 0x820) = *(int *)(s + 0x820) ^ 1;
        ninc = ninc - 1;
    }
}

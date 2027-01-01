/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0039ECF8: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039e648.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern char D_004144D8[];
extern void func_00109738(void *s, char *msg);
int func_00104978(void *s, int *b, int *p2, int *p3, int *p4)
{
    int ret;
    int flag;

    ret = 1;
    *(int *)((char *)s + *(int *)((char *)s + 0x820) * 0x140 + 0x6DC) = 1;
    *(int *)((char *)s + 0x1C0) = 1;
    if (*(int *)((char *)s + 0x160) == 2) {
        b[5] = 0;
        b[4] = 0;
        b[1] = 0;
        b[0] = 0;
    }
    if (*(int *)((char *)s + 0x184) == 3) {
        *p2 = 2;
    } else {
        *p2 = 1;
        flag = (*(int *)((char *)s + 0x184) == 2);
        p3[1] = flag;
        p3[0] = flag;
    }
    if (*(int *)((char *)s + 0x160) == 1) {
        func_00109738(s, D_004144D8);
        ret = 0;
    }
    *p4 = *p4 & -2;
    return ret;
}

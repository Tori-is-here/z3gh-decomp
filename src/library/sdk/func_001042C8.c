/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0039E648: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039e648.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern char D_00414528[];
extern void func_00104938(void *s);
extern long long func_001045A8(void *s);
extern unsigned int func_00104810(void *s, int n);
extern void func_00104970(void *s, int n);
extern void func_00109790(void *s, char *msg, int a);
int func_001042C8(void *s)
{
    long long v;
    long long top;
    unsigned int bp;
    unsigned int r;
    int code;
    int total;
    int again;
    unsigned int cmd;

    total = 0;
    do {
        func_00104938(s);
        cmd = 0x30000000;
        *(volatile unsigned int *)0x10002000 = cmd;
        *(int *)((char *)s + 0x82C) = cmd;
        *(int *)((char *)s + 0x828) = 0;
        v = func_001045A8(s);
        bp = *(volatile unsigned int *)0x10002020;
        top = *(volatile long long *)0x10002030;
        *(int *)((char *)s + 0x848) = (int)top;
        if (top < 0) {
            *(int *)((char *)s + 0x84C) = (0x20 - (bp & 0x1F)) & 0x1F;
        } else {
            *(int *)((char *)s + 0x84C) = 0x20;
        }
        *(int *)((char *)s + 0x12C) = ((int)v == 0);
        code = (short)v;
        switch ((unsigned int)code) {
        case 0x22:
            again = 1;
            break;
        case 0x23:
            again = 1;
            total += 0x21;
            break;
        case 0:
            r = func_00104810(s, 0xB);
            if (*(int *)((char *)s + 0x858) != 0 && r == 0xF) {
                func_00104970(s, 0xB);
                again = 1;
                break;
            }
            func_00109790(s, D_00414528, code);
            *(int *)((char *)s + 0x12C) = 1;
            return 1;
        default:
            total += code;
            again = 0;
            break;
        }
    } while (again);
    return total;
}

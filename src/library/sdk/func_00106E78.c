/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _clearOnce: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00399d70.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern unsigned char D_00414750[];
extern void func_00109738(void *, void *);
void func_00106E78(void *m)
{
    int mode;
    *(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & 0xFF7FFFFFU) | 0x800000;
    mode = *(int *)((char *)m + 0x87C);
    if (mode == 0) {
        int spr = 0x70000000;
        *(int *)((char *)m + 0x830) = 0x70003600;
        *(int *)((char *)m + 0x5A0) = spr;
        *(int *)((char *)m + 0x5A4) = 0x70001800;
        *(int *)((char *)m + 0x6E0) = 0x70001B00;
        *(int *)((char *)m + 0x6E4) = 0x70003300;
        *(int *)((char *)m + 0x820) = 0;
        return;
    }
    if (mode == 1) {
        *(int *)((char *)m + 0x830) = (int)((char *)m + 0xE80);
        *(int *)((char *)m + 0x5A4) =
            (int)((((unsigned int)((char *)m + 0x880)) & 0x0FFFFFFFU) | 0x30000000U);
        *(int *)((char *)m + 0x6E4) =
            (int)((((unsigned int)((char *)m + 0xB80)) & 0x0FFFFFFFU) | 0x30000000U);
        *(int *)((char *)m + 0x5A0) = 0;
        *(int *)((char *)m + 0x6E0) = 0;
        *(int *)((char *)m + 0x820) = 0;
        return;
    }
    func_00109738(m, D_00414750);
}

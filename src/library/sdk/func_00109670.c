/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_001095D0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _sceMpegErrorBdec: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039c2c8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int disable_interrupts(void);
int enable_interrupts(void);
typedef unsigned int u_int;
extern char D_00414960[];
extern void func_00109738(void *m, const char *msg);
struct cbp {
    int reason;
    int pad[7];
};
extern int func_00107DE0(void *p, struct cbp *q);
void func_00109670(void *m)
{
    struct cbp cb;
    int oldstat;

    func_00109738(m, D_00414960);
    cb.reason = 2;
    func_00107DE0(*(void **)((char *)m + 0x868), &cb);
    *(volatile u_int *)0x10002010 = 0x40000000;
    cb.reason = 3;
    func_00107DE0(*(void **)((char *)m + 0x868), &cb);
    oldstat = disable_interrupts();
    *(volatile u_int *)0x1000F590 = *(volatile u_int *)0x1000F520 | 0x10000;
    *(volatile u_int *)0x1000B000 = 0;
    *(volatile u_int *)0x1000F590 = *(volatile u_int *)0x1000F520 & 0xFFFEFFFF;
    if (oldstat)
        enable_interrupts();
    *(volatile u_int *)0x1000B020 = 0;
}

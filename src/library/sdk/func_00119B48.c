/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00399CB0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00399cb0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
typedef unsigned int u_int;
typedef struct {
    char b[8];
} T8;
extern char D_003A6300;
extern int D_003A5980[];
extern int D_003A47AC;
extern int func_00118C70(int cmd);
extern int sceSifCallRpc(void *cd, int rno, int mode, void *sbuf, int ssize, void *rbuf, int rsize,
                         void *efunc, void *epara);
extern int SignalSema(int sema);
int func_00119B48(void *rtc)
{
    int r;

    if (!func_00118C70(15))
        return 0;
    if (sceSifCallRpc(&D_003A6300, 1, 0, 0, 0, D_003A5980, 16, 0, 0) < 0) {
        SignalSema(D_003A47AC);
        return 0;
    }
    *(T8 *)rtc = *(T8 *)((u_int)&D_003A5980[1] | 0x20000000);
    r = *(int *)((u_int)D_003A5980 | 0x20000000);
    SignalSema(D_003A47AC);
    return r;
}

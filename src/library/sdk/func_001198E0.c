/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00399A68: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00399a68.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
typedef unsigned int u_int;
extern char D_003A6300;
extern int D_003A5980[];
extern int D_003A47AC;
extern int D_003A4780[];
extern char D_004153D0[];
extern int func_00118C70(int cmd);
extern int sceSifCallRpc(void *cd, int rno, int mode, void *sbuf, int ssize, void *rbuf, int rsize,
                         void *efunc, void *epara);
extern int SignalSema(int sema);
extern void format_deci2_debug_output(const char *fmt);
int func_001198E0(void)
{
    int *rd;
    int r;

    if (!func_00118C70(2))
        return -1;
    rd = D_003A5980;
    if (sceSifCallRpc(&D_003A6300, 12, 0, 0, 0, rd, 4, 0, 0) < 0) {
        SignalSema(D_003A47AC);
        return -1;
    }
    r = *(int *)((u_int)rd | 0x20000000);
    SignalSema(D_003A47AC);
    if (D_003A4780[4] >= 2)
        format_deci2_debug_output(D_004153D0);
    return r;
}

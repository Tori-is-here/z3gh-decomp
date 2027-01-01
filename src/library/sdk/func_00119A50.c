/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00399BD8: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00399bd8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
typedef unsigned int u_int;
extern char D_003A6300;
extern int D_003A5980[];
extern int D_003A5DC0[];
extern int D_003A47AC;
extern int D_003A6328;
extern int D_003A632C;
extern int D_003A6330;
extern int func_00118C70(int cmd);
extern void sceSifWriteBackDCache(void *p, int size);
extern int sceSifCallRpc(void *cd, int rno, int mode, void *sbuf, int ssize, void *rbuf, int rsize,
                         void *efunc, void *epara);
extern int SignalSema(int sema);
int func_00119A50(int media)
{
    int *sd = D_003A5DC0;

    int r;

    if (!func_00118C70(0x22))
        return 0;
    D_003A5DC0[0] = media;
    sceSifWriteBackDCache(sd, 4);

    if (sceSifCallRpc(&D_003A6300, D_003A6328, 0, sd, D_003A632C, D_003A5980, D_003A6330, 0, 0) < 0) {
        SignalSema(D_003A47AC);
        return 0;
    }
    r = *(int *)((u_int)D_003A5980 | 0x20000000);
    SignalSema(D_003A47AC);
    return r;
}

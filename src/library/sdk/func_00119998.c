/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceCdBreak: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libcdvd/libcdvd_22f538.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
int SignalSema(int sema);
typedef void (*sceSifEndFunc)(void *param);
typedef struct sceSifRpcClientData {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    sceSifEndFunc endFunc;
    void *endParam;
    unsigned int serve;
} sceSifRpcClientData;
extern int D_003A47AC;
extern volatile int D_003A47E0;
extern int D_003A5980[];
extern sceSifRpcClientData D_003A6300;
int func_00118C70(int cmd);
int func_00119998(void)
{
    int *p;
    int v;
    if (func_00118C70(0x1E) == 0) {
        return 0;
    }
    p = D_003A5980;
    D_003A47E0 = 8;
    if (sceSifCallRpc(&D_003A6300, 0x16, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&D_003A47AC);
        D_003A47E0 = 0;
        return 0;
    }
    D_003A47E0 = 0;
    v = *(int *)((int)p | 0x20000000);
    SignalSema(*(volatile int *)&D_003A47AC);
    return v;
}

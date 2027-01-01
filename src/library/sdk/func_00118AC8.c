/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceCdNcmdDiskReady: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libcdvd/cdvd000.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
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
extern int D_003A47A8;
extern int D_003A4800[];
extern sceSifRpcClientData D_003A5950;
int func_00118970(int cmd);
extern int D_003A4800[32];
int func_00118AC8(void)
{
    int *p;
    int v;
    if (func_00118970(2) == 0) {
        return 0;
    }
    p = D_003A4800;
    if (sceSifCallRpc(&D_003A5950, 0xE, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(D_003A47A8);
        return 0;
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(D_003A47A8);
    return v;
}

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libpad/kfiv_libpad.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libpad/libpad.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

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
int sceSifCallRpc(struct sceSifRpcClientData *cd, unsigned int rpc_number, unsigned int mode, void *sendbuf,
                  int ssize, void *recvbuf, int rsize, void (*end_func)(void *), void *end_param);
typedef struct {
    void *dmaArea;
    int *cmdBuf;
    int *iopBuf;
    int dmaId;
    int opened;
    int pad14;
    int pad18;
} PadSlot;
extern sceSifRpcClientData D_004305C0[2];
extern PadSlot D_00430610[2][4];
extern int D_00430800[32];
int scePadPortClose(int port, int slot)
{
    int ret;

    if (D_00430610[port][slot].opened == 0) {
        return 0;
    }
    D_00430800[0] = 0xE;
    D_00430800[1] = port;
    D_00430800[2] = slot;
    D_00430800[4] = 1;
    ret = sceSifCallRpc(&D_004305C0[0], 1, 0, D_00430800, 0x80, D_00430800, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    D_00430610[port][slot].opened = 0;
    return D_00430800[3];
}

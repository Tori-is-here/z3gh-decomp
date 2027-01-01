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
extern sceSifRpcClientData D_004305C0[2];
extern int D_00430800[32];
int scePadSetReqState(int port, int slot, int state);
int scePadSetMainMode(int port, int slot, int mode, int option)
{
    int *s0 = D_00430800;
    void *local = 0;
    int ret;
    int s;
    D_00430800[0] = 6;
    s0[1] = port;
    s0[2] = slot;
    s0[3] = mode;
    s0[4] = option;
    ret = sceSifCallRpc(&D_004305C0[0], 1, 0, s0, 0x80, s0, 0x80, 0, local);
    if (ret < 0) {
        return 0;
    }
    s = s0[5];
    if (s == 1) {
        scePadSetReqState(port, slot, 2);
        s = s0[5];
    }
    return s;
}

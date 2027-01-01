/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libpad/kfiv_libpad.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libpad/libpad.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* scePadSetVrefParam: from https://github.com/new-coke/rez-decomp (src/sce/libpad.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct PadRpcBuf {
    int cmd;
    int port;
    int slot;
    int data;
    int param;
    int result;
    char pad_18[4];
    int vref_result;
    char pad_20[96];
} PadRpcBuf;
typedef struct RpcPkt {
    void *cur_pkt;
    int cur_pkt_id;
    int sema;
    char pad_0c[4];
    unsigned int rid;
    void *pkt_addr;
    int pkt_id;
    struct RpcPkt *client;
    void *cmd;
    void *server;
    void *buff;
    void *cbuff;
    void *rmode;
    char pad_34[12];
} RpcPkt;
int func_00116E60(int port, int slot, int state);
struct RpcPkt;
extern int sceSifCallRpc(struct RpcPkt *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                         void *receive, int rsize, void (*end_func)(void *), void *end_param);
typedef struct SifClient40_a {
    char pad_00[36];
    void *server;
} SifClient40_a;
typedef struct {
    unsigned char b[12];
} PadVrefParam;
extern SifClient40_a D_004305C0[2];
extern PadRpcBuf D_00430800;
int func_001177D0(int port, int slot, PadVrefParam *data)
{
    PadRpcBuf *rpc;

    rpc = &D_00430800;
    rpc->cmd = 11;
    rpc->port = port;
    rpc->slot = slot;
    *(PadVrefParam *)&rpc->data = *data;
    if (sceSifCallRpc(D_004305C0, 1, 0, rpc, 128, rpc, 128, 0, 0) < 0)
        return 0;
    if (rpc->vref_result == 1) {
        func_00116E60(port, slot, 2);
    }
    return rpc->vref_result;
}

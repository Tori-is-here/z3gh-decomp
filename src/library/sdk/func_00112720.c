/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceSifLoadIopHeap: from https://github.com/new-coke/rez-decomp (src/sce/libkernl_iopheap.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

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
struct RpcPkt;
extern int sceSifCallRpc(struct RpcPkt *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                         void *receive, int rsize, void (*end_func)(void *), void *end_param);
typedef struct HeapPathArg {
    int addr;
    char name[252];
} HeapPathArg;
extern int D_003A30D8;
extern RpcPkt D_0042C8C0;
extern int D_0042C900[];
extern HeapPathArg D_0042C980;
int func_00112720(const char *name, int addr)
{
    int i;

    if (D_003A30D8 < 0)
        return 0;
    for (i = 0; i < 252; i++) {
        if (!(D_0042C980.name[i] = name[i]))
            break;
    }
    if (i == 252) {
        i = 251;
        D_0042C980.name[251] = 0;
    }
    D_0042C980.addr = addr;
    D_0042C980.name[251] = 0;
    if (sceSifCallRpc(&D_0042C8C0, 3, 0, &D_0042C980, i + 5, D_0042C900, 4, 0, 0) < 0)
        return -1;
    return D_0042C900[0];
}

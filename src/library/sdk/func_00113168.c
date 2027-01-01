/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceSifSearchModuleByAddress: from https://github.com/new-coke/rez-decomp (src/sce/libkernl_loadfile.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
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
typedef struct LoadArg {
    int id;
    int len;
    char path[252];
    char args[252];
} LoadArg;
struct RpcPkt;
extern int sceSifCallRpc(struct RpcPkt *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                         void *receive, int rsize, void (*end_func)(void *), void *end_param);
extern RpcPkt D_0042CC80;
extern LoadArg D_0042CA80;
int func_00112A60(void);
int func_00112B60(void);
int func_00113168(int id)
{
    if (func_00112A60() < 0)
        return 0xffff0000;
    if (func_00112B60())
        return 0xfffefffc;
    D_0042CA80.id = id;
    if (sceSifCallRpc(&D_0042CC80, 10, 0, &D_0042CA80, 4, &D_0042CA80, 4, 0, 0) < 0)
        return 0xfffeffff;
    return D_0042CA80.id;
}

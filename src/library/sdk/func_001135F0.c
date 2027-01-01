/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sif_loadfile_peek: from https://github.com/new-coke/rez-decomp (src/sce/libkernl_loadfile.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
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
typedef struct IopMemArg {
    int addr;
    unsigned int width;
    int value;
} IopMemArg;
struct RpcPkt;
extern int sceSifCallRpc(struct RpcPkt *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                         void *receive, int rsize, void (*end_func)(void *), void *end_param);
extern RpcPkt D_0042CC80;
extern LoadArg D_0042CA80;
int func_00112A60(void);
int func_001135F0(int addr, void *dst, unsigned int width)
{
    if (func_00112A60() < 0)
        return 0xffff0000;
    if (width >= 3)
        return 0xfffefffe;
    (*(IopMemArg *)&D_0042CA80).addr = addr;
    (*(IopMemArg *)&D_0042CA80).width = width;
    if (sceSifCallRpc(&D_0042CC80, 3, 0, &(*(IopMemArg *)&D_0042CA80), 32, &(*(IopMemArg *)&D_0042CA80), 32,
                      0, 0) < 0)
        return 0xfffeffff;
    if (width == 0)
        *(unsigned char *)dst = *(unsigned char *)&(*(IopMemArg *)&D_0042CA80).addr;
    else if (width == 1)
        *(unsigned short *)dst = *(unsigned short *)&(*(IopMemArg *)&D_0042CA80).addr;
    else if (width == 2)
        *(int *)dst = (*(IopMemArg *)&D_0042CA80).addr;
    else
        return 0xfffefffe;
    return 0;
}

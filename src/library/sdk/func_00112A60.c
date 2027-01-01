/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sif_loadfile_init: from https://github.com/new-coke/rez-decomp (src/sce/libkernl_loadfile.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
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
typedef struct Bytes4 {
    char b[4];
} Bytes4;
typedef struct LoadArg {
    int id;
    int len;
    char path[252];
    char args[252];
} LoadArg;
struct RpcPkt;
int sceSifBindRpc(struct RpcPkt *cd, unsigned int rpc_number, unsigned int mode);
extern int sceSifCallRpc(struct RpcPkt *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                         void *receive, int rsize, void (*end_func)(void *), void *end_param);
extern int D_003A30E0;
extern RpcPkt D_0042CC80;
extern char D_0042CCA8[];
extern LoadArg D_0042CA80;
int func_00112A60(void)
{
    int i;

    if (D_003A30E0 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_0042CC80, 0x80000006, 0) < 0)
                return -1;
            if (D_0042CC80.server) {
                D_003A30E0 = 0;
                if (sceSifCallRpc(&D_0042CC80, 255, 0, 0, 0, ((char *)&D_0042CA80), 4, 0, 0) < 0)
                    return 0xfffeffff;
                *(Bytes4 *)D_0042CCA8 = *(Bytes4 *)((char *)&D_0042CA80);
                return 0;
            }
            i = 0x100000;
            while (i--)
                ;
        }
    }
    return 0;
}

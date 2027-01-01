/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifrpc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifrpc.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* func_003B2D10: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b2d10.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct sceSifRpcState {
    int pid;
    void *pktTable;
    int pktTableLen;
    int unk0C;
    int unk10;
    void *rdataTable;
    int rdataTableLen;
    void *clientTable;
    int clientTableLen;
    int rdataTableIdx;
    void *activeQueue;
} sceSifRpcState;
void *func_0010DAB0(sceSifRpcState *s);
typedef struct _sif_rpc_pkt {
    unsigned char pad00[0x10];
    unsigned int mode;
    void *rbuff;
    unsigned char pad18[0x4];
    void *client;
    void *paddr;
    void *receive;
    void *rsize;
    void *w2c;
} sceSifRpcPkt;
extern void *func_0010DAE0(void *q, int i);
extern int isceSifSendCmd(unsigned int fno, void *pkt, int pktsize, void *src, void *dst, void *size);
extern void func_001160E0(int usec, void *handler, void *arg);
extern unsigned int func_0010DBF0(int id, int t, int c, void *rd);
void func_0010DC30(void *packet, void *q)
{
    sceSifRpcPkt *rq = packet;
    sceSifRpcPkt *p;
    unsigned int mode;
    void *rbuff;
    void *client;

    mode = rq->mode;
    if (mode & 4) {
        p = func_0010DAE0(q, mode >> 16);
    } else {
        p = func_0010DAB0(q);
    }
    rbuff = rq->rbuff;
    client = rq->client;
    p->rbuff = rbuff;
    p->client = client;
    p->paddr = (void *)0x8000000C;
    p->receive = rq->paddr;
    p->rsize = rq->receive;
    p->w2c = rq->rsize;
    if (isceSifSendCmd(0x80000008, p, 64, rq->paddr, rq->receive, rq->rsize) == 0) {
        func_001160E0(0x800, (void *)func_0010DBF0, p);
    }
}

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifrpc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifrpc.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* func_003B3128: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b3128.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern __inline__ void *GetGp(void);
static __inline__ void *GetGp(void)
{
    void *gp;
    __asm__ volatile("move           %0, $28\n" : "=r"(gp) : : "memory");
    return (gp);
}
typedef unsigned int u_int;
typedef struct _sif_rpc_pkt {
    unsigned char pad00[0x14];
    u_int self;
    u_int pid;
    u_int client;
    u_int fno;
    int ssize;
    u_int recv;
    int rsize;
    int rmode;
    int server;
    unsigned char pad38[0x8];
} sceSifRpcPkt;
typedef struct _sif_client_data {
    sceSifRpcPkt *paddr;
    u_int pid;
    int sema;
    int pad0C;
    u_int command;
    u_int buff;
    u_int gp;
    void (*efunc)(void *);
    void *epara;
    int server;
} sceSifClientData;
struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u_int attr;
    u_int option;
};
extern unsigned char D_0042B040;
extern unsigned char D_00414C48;
extern sceSifRpcPkt *_sceRpcGetPacket(void *rd);
extern void _sceRpcFreePacket(sceSifRpcPkt *p);
extern void sceSifWriteBackDCache(void *p, int size);
extern int sceSifSendCmd(u_int fno, void *pkt, int pktsize, void *src, void *dst, int size);
extern int CreateSema(struct SemaParam *sp);
extern int DeleteSema(int id);
extern int WaitSema(int id);
int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *recv, int rsize,
                  void (*efunc)(void *), void *epara)
{
    sceSifRpcPkt *p;
    struct SemaParam sp;
    int srv;

    p = _sceRpcGetPacket(&D_0042B040);
    if (p == 0)
        return -1;
    cd->epara = epara;
    cd->pid = p->pid;
    cd->paddr = p;
    cd->efunc = efunc;
    cd->gp = (u_int)GetGp();
    p->fno = fno;
    p->ssize = ssize;
    p->recv = (u_int)recv;
    p->rsize = rsize;
    p->self = (u_int)p;
    srv = cd->server;
    p->client = (u_int)cd;
    p->server = srv;
    if ((mode & 2) == 0) {
        if (send == recv) {
            sceSifWriteBackDCache(send, (ssize < rsize) ? rsize : ssize);
        } else {
            if (ssize > 0)
                sceSifWriteBackDCache(send, ssize);
            if (rsize > 0)
                sceSifWriteBackDCache(recv, rsize);
        }
    }
    if (mode & 1) {
        if (efunc == 0) {
            p->rmode = 0;
        } else {
            p->rmode = 1;
        }
        cd->sema = -1;
        if (sceSifSendCmd(0x8000000A, p, 64, send, (void *)cd->buff, ssize) != 0)
            return 0;
        _sceRpcFreePacket(p);
        return -2;
    } else {
        sp.init_count = 0;
        sp.option = (u_int)&D_00414C48;
        sp.max_count = 1;
        cd->sema = CreateSema(&sp);
        if (cd->sema < 0) {
            _sceRpcFreePacket(p);
            return -3;
        }
        p->rmode = 1;
        if (sceSifSendCmd(0x8000000A, p, 64, send, (void *)cd->buff, ssize) == 0) {
            DeleteSema(cd->sema);
            _sceRpcFreePacket(p);
            return -2;
        }
        WaitSema(cd->sema);
        DeleteSema(cd->sema);
        return 0;
    }
}

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifrpc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifrpc.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* _request_bind: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b2e78.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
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
void *func_0010DE68(int key, char *a1);
extern void func_0010DEB8(void *p);
extern void func_001160E0(int a, void (*f)(void *), void *p);
typedef struct {
    int pad00[2];
    int f08;
} sceSifServeHdr;
typedef struct {
    int pad00[5];
    int f14;
    int pad18;
    int f1C;
    int f20;
    int f24;
    int f28;
} sceSifRpcPkt;
extern int isceSifSendCmd(unsigned int fid, void *pkt, int size, void *src, void *dest, int len);
void func_0010DEF8(void *packet, void *q)
{
    sceSifRpcPkt *cd = packet;
    sceSifRpcPkt *p;
    sceSifServeHdr *sd;

    p = func_0010DAB0(q);
    {
        int t1 = cd->f14;
        int t2 = cd->f1C;
        p->f14 = t1;
        p->f1C = t2;
    }
    p->f20 = 0x80000009;
    sd = func_0010DE68(cd->f20, q);
    if (sd == 0) {
        p->f24 = 0;
        p->f28 = 0;
    } else {
        p->f24 = (int)sd;
        p->f28 = sd->f08;
    }
    if (isceSifSendCmd(0x80000008, p, 0x40, 0, 0, 0) == 0) {
        func_001160E0(0x800, func_0010DEB8, p);
    }
}

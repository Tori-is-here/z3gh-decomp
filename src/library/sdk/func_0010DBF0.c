/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifrpc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifrpc.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* func_003B2CD0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b2cd0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct _sif_rpc_rpkt {
    unsigned char pad00[0x24];
    void *src;
    void *dst;
    int size;
} sceSifRpcRpkt;
extern int isceSifSendCmd(unsigned int fno, void *pkt, int pktsize, void *src, void *dst, int size);
unsigned int func_0010DBF0(int id, int t, int c, sceSifRpcRpkt *p)
{
    return isceSifSendCmd(0x80000008, p, 64, p->src, p->dst, p->size) ? 0 : 0x800;
}

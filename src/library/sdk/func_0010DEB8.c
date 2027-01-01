/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifrpc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifrpc.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* func_003B2E38: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b2cd0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern int isceSifSendCmd(unsigned int fno, void *pkt, int pktsize, void *src, void *dst, int size);
unsigned int func_0010DEB8(int id, int t, int c, void *rd)
{
    return isceSifSendCmd(0x80000008, rd, 64, 0, 0, 0) ? 0 : 0x800;
}

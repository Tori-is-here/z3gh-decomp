/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph_00100CF8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceGsSwapDBuffDc: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libgraph/graph024.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

void func_00100880(void *disp);
int sceGsPutDrawEnv(void *pkt);
int sceGsSwapDBuffDc_00101808(void *db, int id)
{
    int s0 = id & 1;
    int ret;
    func_00100880((char *)db + s0 * 0x28);
    if (s0)
        ret = sceGsPutDrawEnv((char *)db + 0x1C0);
    else
        ret = sceGsPutDrawEnv((char *)db + 0x50);
    return ret;
}

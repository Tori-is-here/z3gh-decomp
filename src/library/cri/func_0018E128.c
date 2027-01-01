/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfadxt_WtPause: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00349d38.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern void ADXT_Pause(void *hn, int sw);
extern void func_001A0A48(int a0, int sw);
void func_0018E128(void *hn, int a1, int sw)
{
    ADXT_Pause(hn, sw);
    func_001A0A48(a1, sw);
}

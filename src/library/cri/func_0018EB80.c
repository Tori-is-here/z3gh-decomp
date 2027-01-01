/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* SFBUF_DestroySj: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00201a50.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern void func_0018EBC0(void *sj, int kind);
void func_0018EB80(void *sj)
{
    func_0018EBC0(sj, 0);
    func_0018EBC0(sj, 1);
    func_0018EBC0(sj, 2);
}

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfmpv_Concat: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00351888.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef struct SfMpv SfMpv;
extern int func_00195650(SfMpv *p, int n);
extern void func_00195828(SfMpv *p, int n);
int func_00195600(SfMpv *p, int n)
{
    if (func_00195650(p, n) == -1)
        return -1;
    func_00195828(p, n);
    return 0;
}

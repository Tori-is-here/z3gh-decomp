/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00324040: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00324040.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_00417FD8;
extern int D_00418000;
int func_001559C8(int, int, void *, int, int);
int ADXERR_CallErrFunc1(void *);
int func_0015E250(int);
int ADXF_StopNw(int *a0)
{
    func_001559C8(7, 0, a0, -1, -1);
    if (a0 == 0) {
        ADXERR_CallErrFunc1(&D_00417FD8);
        return -3;
    }
    {
        signed char v1 = *((signed char *)a0 + 1);
        if (v1 == 1) {
            return a0[5];
        }
        if (v1 == 3) {
            *((char *)a0 + 1) = 1;
            return a0[5];
        }
        if (a0[1] == 0) {
            ADXERR_CallErrFunc1(&D_00418000);
            return -1;
        }
        func_0015E250(a0[1]);
        *((char *)a0 + 3) = 1;
        func_001559C8(7, 1, a0, -1, -1);
        return a0[5];
    }
}

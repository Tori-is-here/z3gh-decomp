/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00325100: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00324eb0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern volatile long D_003BC598;
extern volatile long D_003BC5A0;
extern volatile long D_003BC520;
extern volatile int D_003BC4E4;
extern volatile int D_003BC4F4;
extern volatile int D_003BC550;
extern volatile int D_003BC5C8;
extern void func_001585D8(void);
extern void ExitDeleteThread(void);
extern void func_00158588(int thid);
extern void func_00159AB0(void);
extern int func_00158A90(void);
extern int func_00171D10(void);
extern int func_001585F0(int tid);
void func_00158328(void)
{
    int busy;
    while (D_003BC598 == 0) {
        D_003BC520++;
        D_003BC4F4 = 1;
        busy = func_00171D10();
        D_003BC4F4 = 0;
        if (D_003BC4E4 == 1) {
            D_003BC4E4 = 0;
            func_001585D8();
        }
        if (busy == 0) {
            if (func_00158A90() == 1) {
                if (func_001585F0(D_003BC550) == D_003BC550) {
                    func_00158588(D_003BC550);
                }
            }
            if (D_003BC4E4 != 1) {
                func_00159AB0();
                D_003BC5C8 = 1;
            }
            func_001585D8();
        }
    }
    D_003BC5A0 = 1;
    ExitDeleteThread();
}

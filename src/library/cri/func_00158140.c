/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00324F08: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00324eb0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern volatile long D_003BC578;
extern volatile long D_003BC580;
extern volatile long D_003BC510;
extern volatile int D_003BC4E8;
extern volatile int D_003BC54C;
extern volatile int D_003BC550;
extern volatile int D_003BC5C8;
extern void func_001585D8(void);
extern void ExitDeleteThread(void);
extern int func_00158658(int thid);
extern void func_00159510(void);
extern void func_00159AB0(void);
extern int func_00158A90(void);
extern void func_00171CB0(void);
void func_00159510(void);
void func_00158140(void)
{
    while (D_003BC578 == 0) {
        D_003BC510++;
        func_00158658(D_003BC54C);
        if (D_003BC5C8 == 0) {
            func_00159AB0();
        }
        D_003BC5C8 = 0;
        if (func_00158A90() == 1) {
            func_00158658(D_003BC550);
        }
        func_00159510();
        D_003BC4E8 = 1;
        func_00171CB0();
        D_003BC4E8 = 0;
        func_001585D8();
    }
    D_003BC580 = 1;
    ExitDeleteThread();
}

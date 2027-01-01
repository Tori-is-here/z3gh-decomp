/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* cmd_sem_init: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003984d8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
extern char D_004151B8[];
extern char D_004151C8[];
extern char D_004151D8[];
extern char D_004151E8[];
extern int D_003A47B4;
extern int D_003A47A0;
extern int D_003A47A8;
extern int D_003A47AC;
extern int D_003A47B0;
extern volatile int D_003A47B4;
extern volatile int D_003A47A8;
extern volatile int D_003A47A0;
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
extern int CreateSema(struct SemaParam *p);
extern volatile int D_003A47AC;
extern volatile int D_003A47B0;
void func_00118378(void)
{
    struct SemaParam sp;

    if (D_003A47A8 == -1 || D_003A47AC == -1 || D_003A47B0 == -1) {
        sp.option = (unsigned int)D_004151B8;
        sp.initCount = 1;
        sp.maxCount = 1;
        D_003A47A8 = CreateSema(&sp);
        sp.option = (unsigned int)D_004151C8;
        D_003A47AC = CreateSema(&sp);
        sp.option = (unsigned int)D_004151D8;
        D_003A47B0 = CreateSema(&sp);
        sp.option = (unsigned int)D_004151E8;
        sp.initCount = 0;
        D_003A47A0 = CreateSema(&sp);
        D_003A47B4 = 0;
    }
}

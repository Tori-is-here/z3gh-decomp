/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010E8D8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003B3858: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b3858.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct _ee_sema {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
} sceFsSemaParam;
extern int D_003A30C8;
extern int D_003A30CC;
extern unsigned char D_00414C60;
extern unsigned char D_00414C70;
extern int CreateSema(sceFsSemaParam *sp);
void _sceFsIobSemaMK(void)
{
    sceFsSemaParam sp;

    if (D_003A30C8 == -1) {
        sp.option = (unsigned int)&D_00414C60;
        sp.init_count = 1;
        sp.max_count = 1;
        D_003A30C8 = CreateSema(&sp);
        sp.option = (unsigned int)&D_00414C70;
        D_003A30CC = CreateSema(&sp);
    }
}

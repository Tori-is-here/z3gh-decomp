/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_kprintf.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/kprintf.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* derived name */
#include "common.h"

/* deci2Putchar's line buffer and its fill count; kputs sends a full line. */
#define deci2_count D_003A3020
#define deci2_line D_004294C0
extern int deci2_count;
/* derived name */
extern char deci2_line[128];
void deci2Putchar(int c)
{
    int n;

    if (deci2_count >= 0x7E) {
        deci2_count = 0;
        deci2_line[0x7F] = 0;
        kputs(deci2_line);
    }
    n = deci2_count;
    if (c == 0xA) {
        deci2_count = 0;
        deci2_line[n] = c;
        deci2_line[n + 1] = 0;
        kputs(deci2_line);
    } else {
        deci2_count = n + 1;
        deci2_line[n] = c;
    }
}

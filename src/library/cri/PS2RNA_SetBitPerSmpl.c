/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* PS2RNA_SetBitPerSmpl: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00338848.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_003D08D0;
extern int D_003D08D8;
extern void format_deci2_debug_output(const char *fmt, ...);
extern char D_0041C200[];
int PS2RNA_SetBitPerSmpl(long handle, long bitsPerSample)
{
    if ((D_003D08D8 != 1 || D_003D08D0 > 0) && bitsPerSample != 16) {
        format_deci2_debug_output(D_0041C200, bitsPerSample);
    }
}

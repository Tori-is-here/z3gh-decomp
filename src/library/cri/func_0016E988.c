/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char pad[0x34];
    int rate;
} Rna_D508;
extern int D_003D08D8;
extern int D_003D08D0;
extern char D_0041C1E0[];
int format_deci2_debug_output(const char *, ...);
void func_0016E988(Rna_D508 *r, int rate)
{
    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        return;
    }
    if (48000 % rate != 0) {
        format_deci2_debug_output(D_0041C1E0, rate);
        while (1)
            ;
    }
    if (rate != 48000) {
        if ((48000 / rate) & 1) {
            format_deci2_debug_output(D_0041C1E0, rate);
            while (1)
                ;
        }
    }
    r->rate = rate;
}

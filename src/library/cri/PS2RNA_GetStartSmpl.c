/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 format_deci2_debug_output();
extern s32 D_003D08D0;
extern s32 D_003D08D8;
extern s32 D_0041C230;
s32 PS2RNA_GetStartSmpl(void)
{
    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        return 0;
    }
    format_deci2_debug_output(&D_0041C230);
    return 0;
}

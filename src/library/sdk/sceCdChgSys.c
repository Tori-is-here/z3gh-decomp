/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 format_deci2_debug_output(s32 *);
extern s32 D_004153E0;
extern void (*D_00478D00[])(D_00478D00);
s32 sceCdChgSys(void)
{
    format_deci2_debug_output(&D_004153E0);
    return 2;
}

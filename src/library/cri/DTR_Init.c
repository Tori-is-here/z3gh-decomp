/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memset();
s32 format_deci2_debug_output();
extern s32 D_003C7E14;
extern s32 D_003C7E18;
extern s32 D_0041A900;
extern s32 D_0041A918;
void DTR_Init(void)
{
    format_deci2_debug_output(&D_0041A900, D_003C7E14);
    if (D_003C7E14 == 0) {
        memset(&D_003C7E18, 0, 0x800);
    }
    D_003C7E14 = D_003C7E14 + 1;
    format_deci2_debug_output(&D_0041A918);
}
extern void (*dtx_urpc_fn[64])(int object, int *data, unsigned int D_00412850);

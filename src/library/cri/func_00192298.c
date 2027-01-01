/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00192308(void *);
s32 func_001931B0();
s32 func_00193438(void *);
s32 func_00192298(u8 *arg0)
{
    s32 temp_s1;

    if (func_001931B0() == 1) {
        return 0;
    }
    temp_s1 = func_00192308(arg0);
    if (*(s32 *)((u8 *)arg0 + 0x48) == 2) {
        func_00193438(arg0);
    }
    return temp_s1;
}

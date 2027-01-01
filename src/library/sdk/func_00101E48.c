/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libdma_00101CD8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00101868();
void func_00101E48(u8 *arg0)
{
    func_00101868();
    *((s32 *)(((u8 *)arg0) + 0x20)) = 0;
    arg0++;
    arg0--;
    *((s32 *)(((u8 *)arg0) + 0)) = (s32)(((((*((s32 *)(((u8 *)arg0) + 0))) & (~0xC)) | 4) & (~1)) | 0x100);
}

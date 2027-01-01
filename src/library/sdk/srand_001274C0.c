/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_00126B70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern void *D_003A6648;
void srand_001274C0(s64 arg0) { *(u64 *)((u8 *)D_003A6648 + 0xA8) = (u64)((u64)(arg0 << 0x20) >> 0x20); }

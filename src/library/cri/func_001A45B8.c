/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 SFXZ_SetZclip(s32);
void func_001A45B8(u8 *arg0) { SFXZ_SetZclip(*(s32 *)((u8 *)arg0 + 0x24)); }

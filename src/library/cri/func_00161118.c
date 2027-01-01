/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* ADXT_IsEndcode: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0032b7.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef unsigned short Uint16;
typedef signed char Sint8;
typedef signed int Sint32;
Sint32 func_00161118(Sint8 *adr, Sint32 siz, Sint32 *endsiz)
{
    if (siz <= 1) {
        return 0;
    }
    if ((Uint16)((*(Uint16 *)adr >> 8) | (*(Uint16 *)adr << 8)) != 0x8001) {
        return 0;
    }
    *endsiz = siz;
    return 1;
}

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfadxt_AdjDiscard: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003358e8.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef signed char Sint8;
typedef signed int Sint32;
Sint32 func_00161118(Sint8 *adr, Sint32 siz, Sint32 *endsiz);
Sint32 func_0018D0C8(Sint8 *buf, Sint32 size, Sint32 *pFound)
{
    Sint32 endsiz;
    Sint32 i;
    *pFound = 0;
    for (i = 0; i < size; i += 18) {
        if (!func_00161118(buf, 18, &endsiz)) {
            buf += 18;
            continue;
        }
        *pFound = 1;
        break;
    }
    return i;
}

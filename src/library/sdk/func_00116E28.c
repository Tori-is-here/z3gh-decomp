/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libpad/kfiv_libpad.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libpad/libpad.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* scePadStateIntToStr: from https://github.com/new-coke/rez-decomp (src/sce/libpad.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

char *strcpy_001283D8(char *dst, const char *src);
extern char *D_003A4708[];
extern const char D_00415118[];
void func_00116E28(unsigned int state, char *str)
{
    if (state < 8)
        strcpy_001283D8(str, D_003A4708[state]);
    else
        str[0] = D_00415118[0];
}

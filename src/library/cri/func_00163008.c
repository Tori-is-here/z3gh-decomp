#include "common.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx/fz_fn_8000EB04.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/karamzov123/fzero-gx-decomp (src/dol/fn_8000EB04.c, CC0-1.0); compiled with ee-gcc 2.96 -O2 -G0. */

extern u32 D_003C79C0;
typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    s32 unknown_28;
    s32 unknown_2C;
    s16 unknown_30;
    s16 unknown_32;
    s16 unknown_34;
    s16 unknown_36;
    s16 unknown_38;
} Object;
s32 func_00154BA8(s32, s32, s32, s32 *, s16, s16, s16 *, s16, s16);
s32 func_00155498(s32, s32, s32, s32 *, s32, s32 *, s16, s16, s16 *, s16, s16);

void func_00163008(void) { D_003C79C0 = 1; }
void func_00163018(Object *arg0)
{
    if (arg0->unknown_0C == 1)
        arg0->unknown_0C = 2;
    if (arg0->unknown_0C == 2) {
        if (arg0->unknown_14 == 1) {
            arg0->unknown_10 = func_00154BA8(arg0->unknown_18, arg0->unknown_1C, arg0->unknown_20,
                                             &arg0->unknown_28, arg0->unknown_30, arg0->unknown_32,
                                             &arg0->unknown_34, arg0->unknown_36, arg0->unknown_38);
        } else {
            arg0->unknown_10 =
                func_00155498(arg0->unknown_18, arg0->unknown_1C, arg0->unknown_20, &arg0->unknown_28,
                              arg0->unknown_24, &arg0->unknown_2C, arg0->unknown_30, arg0->unknown_32,
                              &arg0->unknown_34, arg0->unknown_36, arg0->unknown_38);
            {
                if (arg0->unknown_10 % 2 == 1)
                    func_00163008();
            }
        }
        arg0->unknown_0C = 3;
    }
}

#include "m2c_prelude.h"

typedef s16 Block16;
s32 func_00230260(s32);
void func_002952A0(void *, void *, void *, void *, Block16 *, s32, s32, s32);

extern u8 *g_mode_reset_word_004284DC;
extern void func_002C3B10();

void func_002C3E50(u8 *arg0)
{
    s16 sp20[8] = {29, 23, 94, -1, 255, 0, 0, 0};
    u8 *var_v1;
    if (func_00230260(*((s32 *)(g_mode_reset_word_004284DC + 0x1C0))) == 0xFF) {
        func_002952A0(g_mode_reset_word_004284DC + 0x38, g_mode_reset_word_004284DC + 0x14C, g_mode_reset_word_004284DC + 0x158, g_mode_reset_word_004284DC + 0x168, sp20,
                     *((s32 *)(g_mode_reset_word_004284DC + 0x274)), *((s32 *)(g_mode_reset_word_004284DC + 0x278)), 0x600000);
        *((s32 *)(g_mode_reset_word_004284DC + 0x40C)) = 0;
        if (((u8 *)func_002C3B10) == 0) {
            var_v1 = 0;
        } else {
            var_v1 = (u8 *)func_002C3B10;
        }
        *((u8 **)(arg0 + 0x1C)) = var_v1;
    }
}

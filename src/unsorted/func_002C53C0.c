#include "m2c_prelude.h"

M2C_UNK func_00294F40();
M2C_UNK func_002C5160();
extern void *g_mode_reset_word_004284DC;

void func_002C53C0(s32 arg0)
{
    if (M2C_FIELD(M2C_FIELD(g_mode_reset_word_004284DC, void **, 4), s16 *, 4) != 3) {
        return;
    }
    if (M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0x284) != 0) {
        func_00294F40(arg0, 0xA, func_002C5160, 0);
    } else {
        func_002C5160(arg0, M2C_FIELD(M2C_FIELD(g_mode_reset_word_004284DC, void **, 4), s16 *, 4), g_mode_reset_word_004284DC);
    }
}

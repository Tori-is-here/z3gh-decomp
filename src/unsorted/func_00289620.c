#include "m2c_prelude.h"

extern void *g_mode_reset_word_004283C4;

void func_00289620(s32 arg0) {
    M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0xA8) = arg0;
    M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 4) = 6;
}

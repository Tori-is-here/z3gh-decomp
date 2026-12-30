#include "m2c_prelude.h"

extern void *g_mode_reset_word_004283C4;

void func_002895F0(s32 arg0, s32 arg1) {
    M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0x14) = arg0;
    M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0xC) = arg0;
    M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0x10) = arg1;
}

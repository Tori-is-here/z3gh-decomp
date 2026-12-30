#include "m2c_prelude.h"

extern void *g_mode_reset_word_004283C0;

void func_00289150(s32 arg0) {
    M2C_FIELD(g_mode_reset_word_004283C0, s32 *, 0x48) = 2;
    M2C_FIELD(g_mode_reset_word_004283C0, s16 *, 0x60) = (s16)arg0;
}

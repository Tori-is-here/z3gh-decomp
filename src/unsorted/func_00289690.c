#include "m2c_prelude.h"

extern void *g_mode_reset_word_004283C4;

s32 func_00289690(void) {
    return M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0xC) - M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0x14);
}

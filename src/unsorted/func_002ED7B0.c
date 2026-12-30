#include "m2c_prelude.h"

extern void *g_mode_reset_word_00428524;

s32 func_002ED7B0(void) {
    return M2C_FIELD(g_mode_reset_word_00428524, s32 *, 0x48);
}

#include "m2c_prelude.h"

extern u8 *g_mode_reset_word_004283C4;

s32 func_00289660(void) {
    s32 temp_a0;
    s32 var_v0;

    temp_a0 = M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0xC);
    var_v0 = 1;
    if ((temp_a0 != 0) && (temp_a0 != 0xF1B30)) {
        var_v0 = 0;
    }
    return var_v0;
}

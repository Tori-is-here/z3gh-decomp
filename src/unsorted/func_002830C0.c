#include "m2c_prelude.h"

extern u8 *g_mode_reset_word_004283B0;

s32 func_002830C0(void) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(M2C_FIELD(g_mode_reset_word_004283B0, u8 **, 0), s16 *, 4) == 3) && (M2C_FIELD(M2C_FIELD(g_mode_reset_word_004283B0, u8 **, 4), s16 *, 4) == 3)) {
        var_v0 = 1;
    }
    return var_v0;
}

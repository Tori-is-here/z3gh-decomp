#include "m2c_prelude.h"

extern void *g_mode_reset_word_004283C0;

s32 func_00289170(void) {
    if (g_mode_reset_word_004283C0 != NULL) {
        return M2C_FIELD(g_mode_reset_word_004283C0, s32 *, 0x48);
    }
    return 8;
}

#include "m2c_prelude.h"

M2C_UNK func_00295D50();
extern void *g_mode_reset_word_00428454;

s32 func_00296FF0(void) {
    if (M2C_FIELD(g_mode_reset_word_00428454, s32 *, 0x1AB0) == 0) {
        if (M2C_FIELD(*(void **)((s8 *)g_mode_reset_word_00428454 + (M2C_FIELD(g_mode_reset_word_00428454, s8 *, 0x1AB5) * 4)), s16 *, 4) != 3) {
            return 1;
        }
        func_00295D50(g_mode_reset_word_00428454);
        M2C_FIELD(g_mode_reset_word_00428454, s32 *, 0x1AB0) = 2;
        goto block_4;
    }
block_4:
    return 0;
}

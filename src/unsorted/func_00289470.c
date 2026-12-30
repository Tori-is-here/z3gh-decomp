#include "m2c_prelude.h"

M2C_UNK func_002896C0();
M2C_UNK func_002898F0();
extern void *g_mode_reset_word_004283C4;

void func_00289470(void) {
    if (M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0x44) & 1) {
        func_002898F0();
    }
    if (M2C_FIELD(g_mode_reset_word_004283C4, s32 *, 0x44) & 2) {
        func_002896C0();
    }
}

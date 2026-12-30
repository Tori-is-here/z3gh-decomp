#include "m2c_prelude.h"

extern s32 g_mode_runtime_reset_word_004281F0;
extern s32 D_004281F4;
extern s32 D_004281F8;

void func_001F3620(s32 arg0, s32 arg1) {
    if (g_mode_runtime_reset_word_004281F0 == -1) {
        g_mode_runtime_reset_word_004281F0 = arg0;
    } else {
        D_004281F4 = arg0;
    }
    D_004281F8 = arg1;
}

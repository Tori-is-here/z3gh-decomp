#include "m2c_prelude.h"

void func_00294FF0(s32, s32, s32);
void func_00295080(void *, void *, void *, void *, void *, s32, s32, s32);
typedef struct { u64 lo; u64 hi; } s128_t;
extern s128_t D_old_00453EA0;
extern u8 *g_mode_reset_word_00428464;

void func_002A0DF0(void)
{
    s16 sp30[8] = {260, 1, 2, -1, 255, 0, 0, 0};
    s32 temp_a0;
    s32 var_s1;
    s32 var_s0;
    if (*((s8 *)(g_mode_reset_word_00428464 + 0x1BD)) != 0) {
        func_00295080(g_mode_reset_word_00428464 + 0x20, g_mode_reset_word_00428464 + 0x58, g_mode_reset_word_00428464 + 0x60, g_mode_reset_word_00428464 + 0x68, sp30,
                     *((s32 *)(g_mode_reset_word_00428464 + 0x1C0)), *((s32 *)(g_mode_reset_word_00428464 + 0x1C4)), 0x500000);
        var_s1 = 0;
        var_s0 = 0;
        do {
            temp_a0 = *((s32 *)(g_mode_reset_word_00428464 + var_s0 + 0x38));
            if (((void *)temp_a0) != 0) {
                func_00294FF0(temp_a0, 1, *((s32 *)(*((u8 **)(g_mode_reset_word_00428464 + 0x6C)) + 0x30)) + 0x20);
            }
            var_s1 += 1;
            var_s0 += 4;
        } while (var_s1 < 7);
        *(g_mode_reset_word_00428464 + 0x1BD) = 2;
    } else {
        *(g_mode_reset_word_00428464 + 0x1BD) = 3;
    }
    *(g_mode_reset_word_00428464 + 0x1BE) = 1;
}

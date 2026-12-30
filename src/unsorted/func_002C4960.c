#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_00230260(s32);
void func_00294F90(s32, float, float);
typedef s16 Q;
void func_002952A0(void *, void *, void *, void *, Q *, s32, s32, s32);

extern u8 *g_mode_reset_word_004284DC;
extern void func_002C4820();

void func_002C4960(u8 *arg0)
{
    s16 sp20[8] = {33, 26, -32744, -1, 255, 0, 0, 0};
    if (func_00230260(*((s32 *)(g_mode_reset_word_004284DC + 0x1CC))) != 0xFF) {
        return;
    }
    func_002952A0(g_mode_reset_word_004284DC + 0x38, g_mode_reset_word_004284DC + 0x14C, g_mode_reset_word_004284DC + 0x158, g_mode_reset_word_004284DC + 0x168, sp20,
                 *((s32 *)(g_mode_reset_word_004284DC + 0x274)), *((s32 *)(g_mode_reset_word_004284DC + 0x278)), 0x600000);
    func_00294F90(*((s32 *)(g_mode_reset_word_004284DC + 0xBC)), *((s32 *)(g_mode_reset_word_004284DC + 0x404)), 0.0f);
    *((TaskCallback *)(arg0 + 0x1C)) = checked_callback(func_002C4820);
}

#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    u64 words[2];
} Block16_;

s32 func_00230260(s32);
void func_002BD7D0(u64, u8);
void func_002952A0(void *, void *, void *, void *, s16 *, s32, s32, s32);

extern u8 *g_mode_reset_word_004284DC;
extern u8 D_0058664E[];
extern s8 D_0046A5D6[];
extern void func_002C4A20();

void func_002C4B40(u8 *arg0)
{
    s16 sp20[8] = {34, 27, 83, -1, 255, 0, 0, 0};
    u16 temp_a0;
    if (func_00230260(*((s32 *)(g_mode_reset_word_004284DC + 0x1D4))) != 0xFF) {
        return;
    }
    temp_a0 = *((u16 *)(D_0058664E + *D_0046A5D6 * 0xB8));
    if (temp_a0 & 1) {
        func_002BD7D0(0x0020000000000000ULL, 1 << *D_0046A5D6 & 0xFF);
        return;
    }
    if (!(temp_a0 & 0x5000)) {
        return;
    }
    func_002952A0(g_mode_reset_word_004284DC + 0x38, g_mode_reset_word_004284DC + 0x14C, g_mode_reset_word_004284DC + 0x158, g_mode_reset_word_004284DC + 0x168, sp20,
                 *((s32 *)(g_mode_reset_word_004284DC + 0x274)), *((s32 *)(g_mode_reset_word_004284DC + 0x278)), 0x600000);
    *((TaskCallback *)(arg0 + 0x1C)) = checked_callback(func_002C4A20);
}

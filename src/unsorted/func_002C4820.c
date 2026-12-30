#include "m2c_prelude.h"

typedef struct { u128 data; } Block16;
extern Block16 D_old_00455DD0;
extern u8 *g_mode_reset_word_004284DC;
extern u8 D_0058664E[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
void func_00145200(s32, s32, f32);
void func_00145040(s32, s32, s32, s32);
void func_002BD7D0(u64, s32);
void func_002952A0(void *, void *, void *, void *, void *, s32, s32, s32);
extern void func_002C46C0();

void func_002C4820(u8 *arg0)
{
    s16 sp20[8] = {28, 22, -32747, -1, 255, 0, 0, 0};
    void *var_v1;
    u16 temp_a0;
    temp_a0 = *((u16 *)(D_0058664E + *D_0046A5D6 * 0xB8));
    if (temp_a0 & 1) {
        func_002BD7D0(0x0020000000000000ULL, 1 << *D_0046A5D6 & 0xFF);
        return;
    }
    if (!(temp_a0 & 0x5000)) {
        return;
    }
    func_00145200(0, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f)) {
        func_00145040(0, 0, 3, 0);
    }
    func_002952A0(g_mode_reset_word_004284DC + 0x38, g_mode_reset_word_004284DC + 0x14C, g_mode_reset_word_004284DC + 0x158, g_mode_reset_word_004284DC + 0x168, sp20,
                 *((s32 *)(g_mode_reset_word_004284DC + 0x274)), *((s32 *)(g_mode_reset_word_004284DC + 0x278)), 0x600000);
    var_v1 = func_002C46C0;
    if (var_v1 == 0) {
        var_v1 = 0;
    } else {
        var_v1 = func_002C46C0;
    }
    *((void **)(arg0 + 0x1C)) = var_v1;
}

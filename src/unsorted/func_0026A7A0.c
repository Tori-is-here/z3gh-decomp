#include "m2c_prelude.h"

M2C_UNK initialize_mode_render_state();
s32 initialize_resource_descriptor();
M2C_UNK set_render_runtime_word_00231E00();
M2C_UNK set_resource_translation_context();
extern M2C_UNK func_001A6DD0[];
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern M2C_UNK *D_00434720[];
extern s32 D_0044AAB8[];
extern s32 D_0044AAF8[];
extern s16 D_004960B4[];

void func_0026A7A0(u8 *arg0)
{
    s32 temp_a0;
    s32 var_a0;
    u8 *var_v1;
    if (*D_004960B4 != 0) {
        set_render_runtime_word_00231E00(1);
    } else {
        set_render_runtime_word_00231E00(0);
    }
    temp_a0 = *((s32 *)(arg0 + 4));
    D_004282F8 = temp_a0;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    var_a0 = 0;
    *((s32 *)(arg0 + 0x10)) = 0;
    var_v1 = arg0;
    do {
        *((s32 *)(var_v1 + 0x14)) = 0;
        *((s32 *)(var_v1 + 0x18)) = 0;
        var_a0 += 6;
        *((s32 *)(var_v1 + 0x1C)) = 0;
        *((s32 *)(var_v1 + 0x20)) = 0;
        *((s32 *)(var_v1 + 0x24)) = 0;
        *((s32 *)(var_v1 + 0x28)) = 0;
        var_v1 += 0x18;
    } while (var_a0 < 0xC);
    *((s32 *)(arg0 + 0x44)) = 0;
    *((s32 *)(arg0 + 0x48)) = 0;
    *((s32 *)(arg0 + 0x4C)) = 0;
    *((s32 *)(arg0 + 0x50)) = 0;
    *((s32 *)(arg0 + 0x54)) = 0;
    *((s32 *)(arg0 + 0x58)) = 0;
    *((s32 *)(arg0 + 0x5C)) = 0;
    *((s32 *)(arg0 + 0x60)) = 0;
    *((s32 *)(arg0 + 0x64)) = 0;
    *((s32 *)(arg0 + 0x68)) = 0;
    *((s32 *)(arg0 + 0x6C)) = 0;
    *((s32 *)(arg0 + 0x70)) = 0;
    *((s32 *)(arg0 + 0x74)) = 0;
    *((s32 *)(arg0 + 0x78)) = 0;
    *((s32 *)(arg0 + 0x7C)) = 0;
    *((s32 *)(arg0 + 0x80)) = 0;
    *((s32 *)(arg0 + 0x84)) = 0;
    *((s32 *)(arg0 + 0x88)) = 0;
    *((s32 *)(arg0 + 0x8C)) = initialize_resource_descriptor(*((s32 *)(arg0 + 8)), 0);
    *D_0044AAB8 = 0;
    *D_0044AAF8 = 0;
    D_00434720[0] = func_001A6DD0;
    initialize_mode_render_state();
}

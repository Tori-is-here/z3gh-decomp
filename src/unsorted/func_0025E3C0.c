#include "m2c_prelude.h"

s32 func_0021E7B0();
M2C_UNK func_00230800();
M2C_UNK set_resource_translation_context();
extern void *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *g_render_data_base;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_0025E3C0(void *arg0)
{
    s32 temp_a0;
    void *temp_s0;
    void *temp_s1;
    s8 *new_var2;
    temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
    temp_s1 = D_00427A04;
    new_var2 = (s8 *)temp_s0;
    ;
    if (func_0021E7B0(0x80000000) == 0 || func_0021E7B0(1) == 0 ||
        *((s16 *)(((s8 *)g_render_data_base) + 0x8984)) != 0) {
        return;
    }
    temp_a0 = *((s32 *)(((s8 *)temp_s1) + 0x1110));
    D_004282F8 = temp_a0;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x04010000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    g_mode_render_context_reset_word_00427EB8 = g_mode_render_context_reset_word_00427EB8;
    g_mode_render_context_reset_word_00427EB8 = 0;
    func_00230800(*((s32 *)((s8 *)(new_var2 + 0x18))));
}

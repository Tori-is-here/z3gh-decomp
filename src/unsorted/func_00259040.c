#include "m2c_prelude.h"

s32 func_0021E7B0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK set_resource_translation_context();
extern void *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_00259040(s32 arg0)
{
    void *temp_s1;
    s32 temp_a0;
    s8 *new_var;
    temp_s1 = D_00427A04;
    new_var = (s8 *)(arg0 + 0x30);
    if (func_0021E7B0(0x80000000) == 0) {
        return;
    }
    temp_a0 = *((s32 *)(((s8 *)temp_s1) + 0x10EC));
    D_004282F8 = temp_a0;
    D_00428300 = 0x04000000;
    D_004282FC = (D_004282FC = 0);
    set_resource_translation_context(temp_a0, 0x04000000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    collect_and_render_records_for_node(*((s32 *)(new_var + 4)));
}

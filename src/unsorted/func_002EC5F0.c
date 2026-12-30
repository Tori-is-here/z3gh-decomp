#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002EBAA0();
s32 build_render_node_from_source(s32, f32);
M2C_UNK set_resource_translation_context();
extern s16 D_00427DCC[2];
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_00428520;
extern void func_002EC050();

void func_002EC5F0(u8 *arg0)
{
    s16 tmp[2];
    f32 temp_f1;
    s32 temp_a0;
    u8 *temp_s0;
    u8 *temp_s2;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    func_002EBAA0(temp_s0);
    temp_f1 = *((f32 *)(temp_s0 + 8)) - D_0042803C;
    *((f32 *)(temp_s0 + 8)) = temp_f1;
    if (temp_f1 <= 0.0f) {
        *(temp_s0 + 4) = 2;
        temp_s2 = g_mode_reset_word_00428520;
        temp_a0 = *((s32 *)(temp_s2 + 0xC));
        D_004282F8 = temp_a0;
        D_00428300 = 0x6000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0, 0x6000);
        D_00427EB8 = 0;
        tmp[0] = D_00427DCC[0];
        tmp[1] = D_00427DCC[1];
        *((s32 *)(temp_s0 + 0x1C)) = build_render_node_from_source(
            *((s32 *)(*((s32 *)(*((u8 **)(temp_s2 + 8)) + 0x14)) + tmp[*((s8 *)(temp_s0 + 2))] * 4)), 0.0f);
        set_task_callback(arg0, func_002EC050);
    }
}

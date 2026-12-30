#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context(s32, s32);
extern s16 D_00427DD0[2];
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_00428520;
extern void func_002EBE50();

extern void func_002BC090();
void func_002EC8D0(u8 *arg0)
{
    s16 tmp[2];
    s32 temp_a0;
    s32 state;
    s8 index;
    u8 *temp_s0;
    u8 *temp_s2;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    state = *((s8 *)(temp_s0 + 4));
    switch (state) {
    default:
        return;

    case 1:

    case 2:
        temp_s2 = g_mode_reset_word_00428520;
        temp_a0 = *((s32 *)(temp_s2 + 0xC));
        D_004282F8 = temp_a0;
        D_00428300 = 0x6000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0, 0x6000);
        D_00427EB8 = 0;
        tmp[0] = D_00427DD0[0];
        tmp[1] = D_00427DD0[1];
        temp_a0 = *((s32 *)(temp_s0 + 0x10));
        index = *(temp_s0 + 2);
        if (temp_a0) {
            collect_render_node_graph(temp_a0, 1);
        }
        *((s32 *)(temp_s0 + 0x10)) = acquire_render_record_node(
            *((s32 *)(*((s32 *)(*((u8 **)(temp_s2 + 8)) + 0x1C)) + tmp[index] * 4)), 0.0f);
        temp_a0 = *((s32 *)(temp_s0 + 0x1C));
        if (temp_a0 != 0) {
            collect_render_node_graph(temp_a0, 1);
            *((s32 *)(temp_s0 + 0x1C)) = 0;
        }
        func_002BC090(1);
        *((f32 *)(temp_s0 + 8)) = 30.0f;
        *(temp_s0 + 4) = 4;
        {
            void *f;
            f = (&func_002EBE50 == 0) ? (0) : (&func_002EBE50);
            *((void **)(arg0 + 0x1C)) = f;
        }
    }
}

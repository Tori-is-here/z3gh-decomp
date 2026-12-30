#include "m2c_prelude.h"
M2C_UNK collect_render_node_graph();
s32 register_tcb();
M2C_UNK retire_tcb_record();
extern u8 *g_mode_reset_word_00428464;
extern void func_00294E80();
extern void func_002A05B0();
extern u8 D_00423180[];
extern u8 D_00423190[];
extern u8 D_004231A0[];
void func_002A0EF0(s32 arg0, s32 arg1, s8 arg2)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 i;
    s32 offset;
    i = 3;
    offset = 12;
    *(g_mode_reset_word_00428464 + 0x1BC) = arg2;
    *((s32 *)(g_mode_reset_word_00428464 + 0x1C0)) = arg0;
    *((s32 *)(g_mode_reset_word_00428464 + 0x1C4)) = arg1;
    *(g_mode_reset_word_00428464 + 0x1BE) = 0;
    *(g_mode_reset_word_00428464 + 0x1BD) = 0;
    do {
        temp_a0 = *((s32 *)(g_mode_reset_word_00428464 + offset + 0x20));
        if (((void *)temp_a0) != 0) {
            retire_tcb_record(temp_a0);
            *((s32 *)(g_mode_reset_word_00428464 + offset + 0x20)) = 0;
        }
        i++;
        offset += 4;
    } while (i <= 13);
    offset = 1;
    i = 4;
    do {
        temp_a0_2 = *((s32 *)(g_mode_reset_word_00428464 + i + 0x68));
        if (((void *)temp_a0_2) != 0) {
            collect_render_node_graph(temp_a0_2, 1);
            *((s32 *)(g_mode_reset_word_00428464 + i + 0x68)) = 0;
        }
        offset++;
        i += 4;
    } while (offset <= 8);
    *((s32 *)(g_mode_reset_word_00428464 + 0x2C)) = register_tcb(&func_002A05B0, 0, arg0, 2, arg1, D_00423180);
    *((s32 *)(g_mode_reset_word_00428464 + 0x34)) = register_tcb(&func_00294E80, 0, arg0 + 5, 2, arg1, D_00423190);
    *((s32 *)(g_mode_reset_word_00428464 + 0x54)) = register_tcb(&func_00294E80, 0, arg0 + 13, 2, arg1, D_004231A0);
}

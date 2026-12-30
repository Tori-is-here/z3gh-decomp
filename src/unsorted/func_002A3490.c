#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK destroy_sofdec_playback_slot();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern u8 *g_mode_reset_word_0042846C;

void func_002A3490(void)
{
    long temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    retire_tcb_records_by_masks(2, 0x10000, 0);
    var_s1 = (var_s0 = 0);
    do {
        if (((void *)(*((s32 *)(g_mode_reset_word_0042846C + var_s1)))) != 0) {
            release_file_request(*((s32 *)(g_mode_reset_word_0042846C + var_s1)), 0);
        }
        temp_a0_2 = *((s32 *)(g_mode_reset_word_0042846C + var_s1 + 8));
        if (((void *)temp_a0_2) != 0) {
            release_file_work_reference(temp_a0_2);
        }
        var_s0 += 1;
        var_s1 += 4;
    } while (var_s0 < 2);
    temp_a0_4 = (var_s0_2 = 0);
    do {
        temp_a0_3 = *((s32 *)(g_mode_reset_word_0042846C + temp_a0_4 + 0x6C));
        if (((void *)temp_a0_3) != 0) {
            collect_render_node_graph(temp_a0_3, 1);
        }
        var_s0_2 += 1;
        temp_a0_4 += 4;
    } while (var_s0_2 < 0x10);
    temp_a0_4 = *((s32 *)(g_mode_reset_word_0042846C + 0xD0));
    if (temp_a0_4 >= 0) {
        destroy_sofdec_playback_slot(temp_a0_4);
    }
    release_pool_block(g_mode_reset_word_0042846C);
    g_mode_reset_word_0042846C = 0;
}

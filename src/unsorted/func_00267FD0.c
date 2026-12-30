#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *g_mode_reset_word_0042837C;

void func_00267FD0(void)
{
    u8 *temp_a0_3;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;
    temp_s0 = g_mode_reset_word_0042837C;
    temp_v0 = M2C_FIELD(temp_s0, u8 **, 0xC);
    if (temp_v0 != NULL) {
        temp_a0 = M2C_FIELD(temp_v0, u8 **, 0x30);
        temp_s1 = temp_v0 + 0x30;
        if (temp_a0 != NULL) {
            release_pool_block(temp_a0);
        }
        temp_a0_2 = M2C_FIELD(temp_s1, u8 **, 4);
        if (temp_a0_2 != NULL) {
            release_pool_block(temp_a0_2);
        }
        temp_a0_2 = M2C_FIELD(temp_s1, u8 **, 0x18);
        if (temp_a0_2 != NULL) {
            release_pool_block(temp_a0_2);
        }
        temp_a0_3 = M2C_FIELD(temp_s1, u8 **, 8);
        if (temp_a0_3 != 0) {
            collect_render_node_graph(temp_a0_3, 1);
        }
        temp_a0_3 = M2C_FIELD(temp_s1, u8 **, 0xC);
        if (temp_a0_3 != 0) {
            collect_render_node_graph(temp_a0_3, 1);
        }
        retire_tcb_record(M2C_FIELD(temp_s0, s32 *, 0xC));
    }
    release_pool_block(temp_s0);
    g_mode_reset_word_0042837C = NULL;
}

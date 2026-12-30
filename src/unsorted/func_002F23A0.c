#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern s32 *g_mode_reset_word_0042852C;

void func_002F23A0(void) {
    s32 *temp_s0;
    s32 temp_a0;
    u8 *temp_s1;

    temp_s0 = g_mode_reset_word_0042852C;
    temp_s1 = M2C_FIELD(temp_s0, u8 **, 4);
    if (temp_s1 != NULL) {
        release_pool_block(M2C_FIELD(temp_s1, s32 **, 0x30));
        retire_tcb_record(temp_s1);
    }
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0 != 0) {
        release_file_request(temp_a0, 0);
    }
    release_pool_block(temp_s0);
    g_mode_reset_word_0042852C = NULL;
}

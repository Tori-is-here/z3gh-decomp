#include "m2c_prelude.h"

M2C_UNK func_002F47F0();
M2C_UNK collect_and_render_records_for_node();
s32 update_render_state_token_pair();
extern void *D_00428538;

void func_002F5540(void) {
    s32 temp_a0;
    s32 temp_s0;

    if (D_00428538 != NULL) {
        temp_s0 = update_render_state_token_pair(0, 0x30002);
        temp_a0 = M2C_FIELD(D_00428538, s32 *, 4);
        if (temp_a0 != 0) {
            collect_and_render_records_for_node(temp_a0);
        }
        func_002F47F0();
        update_render_state_token_pair(0, temp_s0);
    }
}

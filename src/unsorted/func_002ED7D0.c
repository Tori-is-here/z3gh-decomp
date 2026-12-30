#include "m2c_prelude.h"

M2C_UNK func_00294360();
M2C_UNK release_file_request();
M2C_UNK retire_tcb_record();
extern s32 g_mode_reset_word_00428524;

void func_002ED7D0(void)
{
    u8 *temp_a0;
    s32 var_s0;
    int *part;
    part = (int *)(g_mode_reset_word_00428524 + 0x30);
    for (var_s0 = 0; var_s0 < 3; var_s0 += 1) {
        temp_a0 = (u8 *)(*(part + var_s0));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
    }

    retire_tcb_record(g_mode_reset_word_00428524);
    g_mode_reset_word_00428524 = 0;
    func_00294360();
}

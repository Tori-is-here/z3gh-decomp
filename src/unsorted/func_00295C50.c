#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern s32 g_mode_reset_word_00428454;

void func_00295C50(void)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 new_var[2];
    s32 var_s1;
    var_s1 = 0;
    new_var[1] = 0;
    do {
        temp_a0 = *((s32 *)(g_mode_reset_word_00428454 + new_var[1]));
        if (((void *)temp_a0) != 0) {
            release_file_request(temp_a0, 0);
        }
        temp_a0_2 = *((s32 *)(g_mode_reset_word_00428454 + new_var[1] + 0xF0));
        if (((void *)temp_a0_2) != 0) {
            release_file_work_reference(temp_a0_2);
        }
        var_s1 += 1;
        new_var[1] += 4;
    } while (var_s1 < 0x3C);
    {
        s32 off;
        s32 i;
        i = 0;
        off = 0;
        do {
            new_var[0] = *((s32 *)(g_mode_reset_word_00428454 + off + 0x230));
            if (((void *)new_var[0]) != 0) {
                release_pool_block(new_var[0]);
            }
            i++;
            off += 4;
        } while (i < 0x11);
    }
    {
        s32 off;
        s32 i;
        i = 0;
        off = 0;
        do {
            new_var[0] = *((s32 *)(g_mode_reset_word_00428454 + off + 0x320));
            if (((void *)new_var[0]) != 0) {
                release_pool_block(new_var[0]);
            }
            i++;
            off += 4;
        } while (i < 0xD);
    }
    release_pool_block(g_mode_reset_word_00428454);
    g_mode_reset_word_00428454 = 0;
}

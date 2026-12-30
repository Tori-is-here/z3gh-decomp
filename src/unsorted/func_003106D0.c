#include "m2c_prelude.h"

M2C_UNK func_00289E40();
M2C_UNK func_002A4B30();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK set_record_word_0x38_to_minus_one();
#include "dbzb3_bracket_scene.h"

void func_003106D0(void)
{
    s32 temp_a0;
    s32 new_var[2];
    s32 temp_a0_3;
    s32 new_var2[2];
    s32 var_s1_2;
    func_00289E40();
    temp_a0 = *((s32 *)(((s8 *)(*((void **)(((s8 *)D_00428554) + 0x40)))) + 0x38));
    if (((void *)temp_a0) != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
    }
    new_var2[0] = 0;
    new_var[0] = 0;
    do {
        new_var[1] = *((s32 *)(((u8 *)D_00428554) + new_var[0]));
        if (((void *)new_var[1]) != 0) {
            release_file_request(new_var[1], 0);
        }
        new_var[0] += 4;
        new_var2[0] += 1;
    } while (new_var2[0] < 9);
    retire_tcb_records_by_masks(0x200, 0x2000, 0);
    var_s1_2 = 0;
    new_var2[1] = 0;
    do {
        temp_a0_3 = *((s32 *)(((u8 *)D_00428554) + new_var2[1] + 0x74));
        if (((void *)temp_a0_3) != 0) {
            func_002A4B30(temp_a0_3);
            *((s32 *)(((u8 *)D_00428554) + new_var2[1] + 0x74)) = 0;
        }
        var_s1_2 += 1;
        new_var2[1] += 4;
    } while (var_s1_2 < 2);
    release_pool_block(D_00428554);
    D_00428554 = 0;
}

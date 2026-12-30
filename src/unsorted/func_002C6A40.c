#include "m2c_prelude.h"

M2C_UNK func_0020BB50();
M2C_UNK memset_00125858();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern u8 *D_00427D24;
extern M2C_UNK D_00571670[];

void func_002C6A40(void)
{
    s32 temp_a0;
    u8 *temp_a0_2;
    s32 var_s1;
    s32 var_s0;
    if (*((s32 *)(D_00427D24 + 0x2DC)) != 0) {
        release_file_work_reference(*((s32 *)(D_00427D24 + 0x2D8)));
        *((s32 *)(D_00427D24 + 0x2D8)) = 0;
        *((s32 *)(D_00427D24 + 0x2DC)) = 0;
    } else {
        temp_a0 = *((s32 *)(D_00427D24 + 0x2D8));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
            *((s32 *)(D_00427D24 + 0x2D8)) = 0;
        }
    }
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0_2 = (u8 *)(*((s32 *)(D_00427D24 + var_s0 + 0x258)));
        if (temp_a0_2 != 0) {
            release_pool_block(temp_a0_2);
        }
        var_s1 += 1;
        *((s32 *)(D_00427D24 + var_s0 + 0x258)) = 0;
        var_s0 += 4;
    } while (var_s1 < 0x20);
    func_0020BB50(0x400008, 1);
    func_0020BB50(0x400010, 1);
    func_0020BB50(0x400020, 1);
    func_0020BB50(0x400040, 1);
    func_0020BB50(0x400080, 1);
    memset_00125858(D_00571670, 0, 0x2E0);
}

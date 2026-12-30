#include "m2c_prelude.h"

M2C_UNK memset_00125858();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern u8 *D_004279D4;
extern M2C_UNK D_005401F0[];

void func_0021A630(void)
{
    s32 temp_a0;
    s32 var_s1;
    u8 *temp_a0_2;
    s32 var_s0;
    if (*((s32 *)(D_004279D4 + 0x184)) != 0) {
        release_file_work_reference(*((s32 *)(D_004279D4 + 0x180)));
        *((s32 *)(D_004279D4 + 0x180)) = (var_s1 = 0);
        *((s32 *)(D_004279D4 + 0x184)) = var_s1;
    } else {
        temp_a0 = *((s32 *)(D_004279D4 + 0x180));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
            *((s32 *)(D_004279D4 + 0x180)) = 0;
        }
    }
    var_s0 = (var_s1 = 0);
    do {
        temp_a0_2 = (u8 *)(*((s32 *)(D_004279D4 + var_s0 + 0xC0)));
        if (temp_a0_2 != 0) {
            release_pool_block(temp_a0_2);
        }
        var_s1 += 1;
        *((s32 *)(D_004279D4 + var_s0 + 0xC0)) = 0;
        var_s0 += 4;
    } while (var_s1 < 0x30);
    memset_00125858(D_005401F0, 0, 0x1B0);
}

#include "m2c_prelude.h"

M2C_UNK func_002467E0();
M2C_UNK clear_async_read_runtime_config();
M2C_UNK memset_00125858();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern u8 *D_00427A54;
extern u8 *D_00427A58;
extern M2C_UNK D_00542320[];
extern M2C_UNK D_00542430[];

void func_002482E0(void)
{
    s32 temp_a0;
    u8 *temp_a0_2;
    s32 var_s0_2;
    s32 var_s1;
    if (*((s32 *)(D_00427A58 + 0x3CC)) != 0) {
        release_file_work_reference(*((s32 *)(D_00427A58 + 0x3C8)));
        *((s32 *)(D_00427A58 + 0x3C8)) = 0;
        *((s32 *)(D_00427A58 + 0x3CC)) = 0;
    } else {
        temp_a0 = *((s32 *)(D_00427A58 + 0x3C8));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
            *((s32 *)(D_00427A58 + 0x3C8)) = 0;
        }
    }
    for (var_s1 = 0; var_s1 < 0x10; var_s1 += 1) {
        temp_a0 = var_s1 * 4;
        temp_a0_2 = (u8 *)(*((s32 *)(D_00427A58 + temp_a0 + 0x388)));
        if (temp_a0_2 != 0) {
            release_pool_block(temp_a0_2);
        }
        *((s32 *)(D_00427A58 + temp_a0 + 0x388)) = 0;
    }

    for (var_s0_2 = 0; var_s0_2 < *((s16 *)(D_00427A54 + 0x102)); var_s0_2 += 1) {
        func_002467E0(var_s0_2);
    }

    clear_async_read_runtime_config();
    memset_00125858(D_00542430, 0, 0x3D4);
    memset_00125858(D_00542320, 0, 0x110);
}

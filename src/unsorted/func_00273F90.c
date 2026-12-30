#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern u8 *D_00428398;

void func_00273F90(void)
{
    u8 *temp_a0;
    u8 *temp_a0_2;
    s32 new_var[2];
    retire_tcb_records_by_masks(0x200, 0x20, 0);
    new_var[0] = 0;
    new_var[1] = 0;
    do {
        temp_a0 = (u8 *)(*((s32 *)(D_00428398 + new_var[1])));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        temp_a0_2 = (u8 *)(*((s32 *)(((s8 *)(D_00428398 + new_var[1])) + 8)));
        if (temp_a0_2 != 0) {
            release_file_work_reference(temp_a0_2);
        }
        new_var[1] += 4;
        new_var[0] += 1;
    } while (new_var[0] < 2);
    release_pool_block(D_00428398);
    D_00428398 = 0;
    new_var[1] = 0;
    D_00428398 = 0;
}

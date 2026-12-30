#include "m2c_prelude.h"

M2C_UNK func_00289E40();
M2C_UNK func_002C84C0();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_004283A8;

void func_0027B700(void)
{
    u8 *temp_a0;
    s32 new_var[2];
    *((s32 *)(((s8 *)(*((void **)(((s8 *)D_004283A8) + 0x24)))) + 0x34)) = 0;
    func_002C84C0(*((void **)(((s8 *)D_004283A8) + 0x24)));
    retire_tcb_records_by_masks(0x200, 4, 0);
    new_var[0] = 0;
    new_var[1] = 0;
    do {
        temp_a0 = (u8 *)(*((s32 *)(((u8 *)D_004283A8) + new_var[1])));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        new_var[1] += 4;
        new_var[0] += 1;
    } while (new_var[0] < 4);
    release_pool_block(D_004283A8);
    D_004283A8 = (void *)0;
    D_004283A8 = (void *)0;
    func_00289E40();
}

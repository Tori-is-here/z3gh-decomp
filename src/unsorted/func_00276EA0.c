#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern s32 D_0042839C;
extern s32 D_004283A0;

void func_00276EA0(void)
{
    s32 var_s3;
    s32 var_s2;
    s32 *var_s1;
    u8 *temp_a0;
    s32 var_s0;
    retire_tcb_records_by_masks(0x200, 8, 0);
    for (var_s3 = 0; var_s3 < 2; var_s3 += 1) {
        var_s1 = &D_004283A0 + var_s3;
        D_0042839C = *var_s1;
        if (D_0042839C != 0) {
            for (var_s2 = 0; var_s2 < 3; var_s2 += 1) {
                var_s0 = var_s2 * 4;
                temp_a0 = (u8 *)(*((s32 *)(D_0042839C + var_s0)));
                if (temp_a0 != 0) {
                    release_file_request(temp_a0, 0);
                }
            }

            release_pool_block(D_0042839C);
            *var_s1 = 0;
        }
    }
}

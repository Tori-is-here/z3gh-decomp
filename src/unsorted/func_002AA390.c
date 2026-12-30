#include "m2c_prelude.h"

M2C_UNK memset_00125858();
M2C_UNK release_file_work_reference();
extern M2C_UNK D_0055FA90[];

s32 func_002AA390(s32 **arg0, u8 *arg1)
{
    s32 temp_a1;
    s32 var_s0;
    s32 var_s1;
    u8 *temp_s0;
    u8 *temp_s3;
    temp_a1 = *(*((s32 **)(arg1 + 0x2C)));
    if (temp_a1 != -1) {
        var_s0 = *(*arg0);
        temp_s0 = temp_a1 * 0x34 + (temp_s3 = (temp_s3 = D_0055FA90) + var_s0 * 0x68);
        if (*((s32 *)(temp_s0 + 4)) != 0) {
            release_file_work_reference(*((s32 *)temp_s0), var_s0);
            *((s32 *)temp_s0) = 0;
        }
        memset_00125858(temp_s0, 0, 0x34);
    } else {
        var_s1 = 0;
        var_s0 = 0;
        do {
            temp_s3 = ((u8 *)D_0055FA90) + *(*arg0) * 0x68 + var_s0;
            if (((void *)(*((s32 *)(temp_s3 + 4)))) != 0) {
                release_file_work_reference(*((s32 *)temp_s3));
                *((s32 *)temp_s3) = 0;
            }
            memset_00125858(temp_s3, 0, 0x34);
            var_s1 += 1;
            var_s0 += 0x34;
        } while (var_s1 < 2);
    }
    return 1;
}

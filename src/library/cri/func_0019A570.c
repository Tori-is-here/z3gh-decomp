#include "common.h"

void *memcpy(void *, const void *, u32);

s32 func_0019A570(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    s32 temp_fp;
    s32 temp_s3;
    s32 var_v0;

    var_v0 = 0;
    temp_fp = arg5 + arg7;
    if ((arg1 + arg3) < temp_fp) {
        return var_v0;
    }
    if (arg5 >= arg1) {
        memcpy((void *)arg0, (void *)arg4, (u32)arg1);
        memcpy((void *)arg2, arg4 + arg1, arg5 - arg1);
        memcpy((arg2 + arg5) - arg1, (void *)arg6, (u32)arg7);
        goto block_8;
    } else {
        temp_s3 = arg1 - arg5;
    }
    if (arg7 >= temp_s3) {
        memcpy((void *)arg0, (void *)arg4, (u32)arg5);
        memcpy(arg0 + arg5, (void *)arg6, (u32)temp_s3);
        memcpy((void *)arg2, (arg6 + arg1) - arg5, arg7 - temp_s3);
    } else {
        memcpy((void *)arg0, (void *)arg4, (u32)arg5);
        memcpy(arg0 + arg5, (void *)arg6, (u32)arg7);
    }
block_8:
    var_v0 = temp_fp;
    return var_v0;
}

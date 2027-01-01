#include "common.h"

s32 func_0018B410(void);

s32 func_0018AE40(s32 arg0, s32 arg1)
{
    s32 (*temp_v0_2)(s32, s32);
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = func_0018B410();
    var_v1 = 0;
    if (temp_v0 != 0) {
        temp_v0_2 = (*(s32(**)(s32, s32))(temp_v0 + 0xC));
        if (temp_v0_2 != 0) {
            var_v1 = temp_v0_2(arg0, arg1);
        }
    }
    return var_v1;
}

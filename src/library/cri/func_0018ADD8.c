#include "common.h"

s32 func_0018B410(void);

s32 func_0018ADD8(s32 arg0, s32 arg1, s32 arg2)
{
    s32 (*temp_v0_2)(s32, s32, s32);
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = func_0018B410();
    var_v1 = 0;
    if (temp_v0 != 0) {
        temp_v0_2 = (*(s32(**)(s32, s32, s32))(temp_v0 + 8));
        if (temp_v0_2 != 0) {
            var_v1 = temp_v0_2(arg0, arg1, arg2);
        }
    }
    return var_v1;
}

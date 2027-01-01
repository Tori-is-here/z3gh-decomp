#include "common.h"

s32 ReferThreadStatus();
s32 SuspendThread(s32);

s32 func_00158658(s32 arg0)
{
    s32 stack[12];
    s32 var_s1;

    var_s1 = 0;
    if (arg0 != 0) {
        ReferThreadStatus(arg0, stack);
        if ((stack[0] != 8) && (stack[0] != 0xC)) {
            var_s1 = SuspendThread(arg0);
        }
    }
    return var_s1;
}

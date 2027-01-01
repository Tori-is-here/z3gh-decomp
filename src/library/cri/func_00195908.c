#include "common.h"

s32 func_00195950(u8 *);

s32 func_00195908(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 var_v0;

    var_v0 = 1;
    if (arg2 == 0x80) {
        return var_v0;
    }
    if (arg1 < 5) {
        var_v0 = func_00195950(arg0);
        if (var_v0 == 1) {
            return var_v0;
        }
    }
    var_v0 = 0;
    return var_v0;
}

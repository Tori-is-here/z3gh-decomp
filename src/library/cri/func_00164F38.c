#include "common.h"

s32 func_00163500(s8 *);

s32 func_00164F38(s8 *arg0)
{
    s32 (*temp_v0)(s32, s32, s32, s32);
    s32 var_v0;

    var_v0 = func_00163500(arg0);
    if (var_v0 == 0) {
        return var_v0;
    }
    temp_v0 = (*(s32(**)(s32, s32, s32, s32))(var_v0 + 0x60));
    if (temp_v0 != 0) {
        var_v0 = temp_v0(0, 0x64, 0, 0);
        return var_v0;
    }
    var_v0 = 0;
    return var_v0;
}

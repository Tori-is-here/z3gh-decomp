#include "m2c_prelude.h"

extern f32 D_00428434;
extern s32 D_00428444;

void func_002941C0(void *arg0)
{
    s32 var_v1;
    if (D_00428434 != 0.0f) {
        return;
    }
    var_v1 = D_00428444;
    if (var_v1 == 0) {
        var_v1 = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_v1;
}

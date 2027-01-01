#include "common.h"

void func_001713C0();
void func_001713D8();
extern s32 (*D_00439478)();

s32 func_00171E80(s32 *arg0)
{
    s32 temp_v0;
    s32 var_s0;

    if (D_00439478 != NULL) {
        var_s0 = D_00439478();
    } else {
        func_001713C0();
        temp_v0 = *arg0;
        *arg0 = 1;
        var_s0 = temp_v0 != 1;
        func_001713D8();
    }
    return var_s0;
}

#include "common.h"

s32 func_00163818();
s32 func_00164F38(s32);
void sprintf_00127DD8(s32, s32 *, s32, s32 *);
void strcpy_001283D8(s32 *, s32);
extern s32 D_0041A3F8;
extern s32 D_00436CE0;

void func_00164F88(s32 arg0, s32 arg1)
{
    s32 var_s0;

    var_s0 = arg0;
    if (var_s0 == 0) {
        var_s0 = func_00163818();
    }
    if (func_00164F38(var_s0) == 1) {
        strcpy_001283D8(&D_00436CE0, arg1);
        sprintf_00127DD8(arg1, &D_0041A3F8, var_s0, &D_00436CE0);
    }
}

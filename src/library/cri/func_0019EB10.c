#include "common.h"

s32 func_0019E0E8(s32, s32);
void func_0019EA38(s32, void *, s32 *, s32 *);

s32 func_0019EB10(s32 arg0)
{
    s32 stack[4];
    s32 var_v0;

    var_v0 = func_0019E0E8(arg0, 6);
    if (var_v0 == 0) {
        return var_v0;
    }
    var_v0 = func_0019E0E8(arg0, 0x33);
    if (var_v0 == 0) {
        return var_v0;
    }
    func_0019EA38(arg0, arg0 + 0xCC0, stack, &stack[1]);
    var_v0 = var_v0 < (stack[0] / stack[1]);
    return var_v0;
}

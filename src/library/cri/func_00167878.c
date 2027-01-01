#include "common.h"

s32 func_00168B08(s32, void *);
void func_00168220(s8 *, s32);
void func_001661B8(s32);
s32 func_00118B60(s32);
s32 func_00167600(void *, s8 *);

extern s8 D_003C9E10;

s32 func_00167878(s32 arg0)
{
    s32 stack[12];
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != 0) {
        func_00168B08(arg0, stack);
        if ((stack[1] != 0) ||
            (func_00168220((s8 *)arg0, (s32)&D_003C9E10), func_001661B8(0x8100), func_00118B60(0),
             func_001661B8(0x8101), var_v0 = func_00167600(stack, &D_003C9E10), (var_v0 != 0))) {
            var_v0 = 1;
        }
    }
    return var_v0;
}

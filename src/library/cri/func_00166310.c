#include "common.h"

s32 func_00119778(s32);
s32 func_00119848();
void func_001661B8(s32);
s32 func_00171E80(s32 *);
extern s32 D_003C7DD4;

s32 func_00166310(s32 arg0)
{
    s32 temp_s0;
    s32 var_s1;
    s32 var_v0;

    var_v0 = func_00171E80(&D_003C7DD4);
    var_s1 = 0;
    if (var_v0 != 0) {
        func_001661B8(0x9600);
        temp_s0 = func_00119778(arg0);
        func_001661B8(0x9601);
        if (temp_s0 == 0) {
            var_s1 = func_00119848();
        }
        D_003C7DD4 = 0;
        var_v0 = var_s1;
    }
    return var_v0;
}

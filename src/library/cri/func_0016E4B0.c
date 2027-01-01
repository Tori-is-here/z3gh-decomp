#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
extern s32 D_003D0904;

s32 func_0016E4B0(void)
{
    s32 var_v0;

    if (D_003D08D8 == 1) {
        var_v0 = 0;
        if (D_003D08D0 <= 0) {
            return var_v0;
        }
    }
    var_v0 = D_003D0904;
    return var_v0;
}

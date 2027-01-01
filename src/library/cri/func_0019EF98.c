#include "common.h"

s32 func_0019F110(void *, s32 *, s32 *);

extern s32 D_003DEA98;

s32 func_0019EF98(void *arg0, s32 *arg1, s32 *arg2)
{
    s32 var_v0;
    void *var_s0;

    var_s0 = arg0;
    var_v0 = func_0019F110(arg0, arg1, arg2);
    var_s0 += 0xCC0;
    if (var_v0 == 0) {
        return var_v0;
    }
    var_v0 = 0;
    *arg1 = (*(s32 *)((u8 *)var_s0 + 0x29C));
    *arg2 = D_003DEA98;
    return var_v0;
}

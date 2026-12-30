#include "m2c_prelude.h"

extern s32 D_00427A04;

s32 func_0021EC40(u32 arg0)
{
    s32 new_var;
    new_var = D_00427A04;
    if (arg0 == -1) {
        return 0;
    }
    return new_var + arg0 * 0x1e0 + 0x110;
}

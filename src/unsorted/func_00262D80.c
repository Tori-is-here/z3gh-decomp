#include "m2c_prelude.h"

s32 func_0024A2D0();
extern s32 D_00428160;
extern void func_00262D20();

s32 func_00262D80(u8 *arg0, u8 *arg1)
{
    s8 *new_var;
    int new_var2;
    s32 result;
    *(((s8 *)arg0) + 0x28) = *(*((s32 **)(arg1 + 0x2C)));
    *((M2C_UNK **)(arg0 + 0x10)) = &func_00262D20;
    new_var = arg0;
    new_var2 = *(((s8 *)arg0) + 0x28) * 4;
    if (func_0024A2D0(*((s32 *)(((s8 *)(new_var2 + D_00428160)) + 0x8974))) != 0) {
        *((M2C_UNK **)(new_var + 0x10)) = 0;
        result = 1;
    } else {
        result = 3;
    }
    return result;
}

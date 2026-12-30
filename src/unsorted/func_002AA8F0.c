#include "m2c_prelude.h"

s32 func_002A7A50();
extern void func_002AA8A0();

s32 func_002AA8F0(u8 *arg0, u8 *arg1)
{
    s8 *new_var;
    s32 result;
    new_var = arg0;
    *((M2C_UNK **)(new_var + 0x10)) = &func_002AA8A0;
    if (func_002A7A50(*(*((s32 **)(arg1 + 0x2C)))) == 0) {
        *((M2C_UNK **)(new_var + 0x10)) = 0;
        result = 1;
    } else {
        result = 3;
    }
    return result;
}

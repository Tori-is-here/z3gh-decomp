#include "m2c_prelude.h"

M2C_UNK func_00131DF0();
f32 func_002B7BA0();
extern s32 D_0042849C;
extern f32 D_00428498;
extern void func_002AC5C0();

s32 func_002AC630(void *arg0)
{
    f32 temp_f0;
    s8 *new_var;
    s32 result;
    D_00428498 = 1.0f;
    D_0042849C = 0;
    new_var = arg0;
    *((M2C_UNK **)(new_var + 0x10)) = (M2C_UNK *)func_002AC5C0;
    func_00131DF0();
    temp_f0 = D_00428498 + D_0042849C * func_002B7BA0();
    D_00428498 = temp_f0;
    if (temp_f0 >= 0.0f) {
        if (new_var) {
            result = 3;
        } else {
            result = 3;
        }
    } else {
        D_00428498 = 0.0f;
        D_00428498 = 0.0f;
        *((M2C_UNK **)(new_var + 0x10)) = 0;
        result = 1;
    }
    return result;
}

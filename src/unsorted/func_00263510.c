#include "m2c_prelude.h"

M2C_UNK func_0020CB50();
s32 func_0020CC50();
void * func_0020CD50();
extern void func_002634B0();

s32 func_00263510(void *arg0, void *arg1)
{
    s32 temp_s1;
    s32 temp_s2;
    void *temp_v0;
    s8 *new_var;
    void *temp_v0_2;
    s32 result;
    temp_v0 = *((void **)(((s8 *)arg1) + 0x2C));
    temp_s2 = *((s32 *)(((s8 *)temp_v0) + 4));
    temp_s1 = *((s32 *)temp_v0);
    temp_v0_2 = func_0020CD50(temp_s2);
    *(((s8 *)arg0) + 0x28) = temp_s2;
    *((f32 *)(((s8 *)temp_v0_2) + 0xE0)) = temp_s1;
    new_var = arg0;
    *((f32 *)(((s8 *)temp_v0_2) + 0xE4)) = temp_s1;
    *((M2C_UNK **)(new_var + 0x10)) = (M2C_UNK *)(&func_002634B0);
    if (*((s32 *)(((s8 *)(*((void **)new_var))) + 0xC)) != 3 && func_0020CC50(*(new_var + 0x28)) != 0) {
        *((M2C_UNK **)(new_var + 0x10)) = 0;
        result = 1;
    } else {
        func_0020CB50(*(new_var + 0x28));
        result = 3;
    }
    return result;
}

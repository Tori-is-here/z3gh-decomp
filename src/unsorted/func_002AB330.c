#include "m2c_prelude.h"

s32 func_002A7470();
extern void func_002AB2F0();

extern void func_002A78C0();
u32 func_002AB330(void *arg0)
{
    s8 *new_var;
    u32 result;
    func_002A78C0();
    new_var = arg0;
    func_002A7470();
    *((void **)(new_var + 0x10)) = &func_002AB2F0;
    if (func_002A7470() == 0) {
        *((void **)(new_var + 0x10)) = 0;
        result = 1;
    } else {
        if (new_var != 0) {
            result = 3;
        } else {
            result = 3;
        }
    }
    return result;
}

#include "common.h"

s32 func_001559C8(s32, s32, s32, s32, s32);
void *func_00156450(void);
s32 func_00156638(void *, s32, s32);
void func_00156820(void *);

void *func_00156710(s32 arg0, s32 arg1)
{
    void *temp_a0;
    void *var_s0;

    func_001559C8(2, 0, arg0, arg1, -1);
    var_s0 = func_00156450();
    if (var_s0 != NULL) {
        if (func_00156638(var_s0, arg0, arg1) < 0) {
            temp_a0 = var_s0;
            var_s0 = NULL;
            func_00156820(temp_a0);
        }
    }
    func_001559C8(2, 1, arg0, arg1, -1);
    return var_s0;
}

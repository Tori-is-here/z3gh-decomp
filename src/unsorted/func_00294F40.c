#include "m2c_prelude.h"
#include "task_callback.h"

extern void func_002949F0();

void func_00294F40(void *arg0, s32 arg1, M2C_UNK *arg2, s32 arg3)
{
    M2C_UNK *var_a2;
    var_a2 = arg2;
    *((s32 *)(((s8 *)arg0) + 0x30)) = arg1;
    *((s32 *)(((s8 *)arg0) + 0x34)) = arg3;
    if (var_a2 == ((void *)0)) {
        var_a2 = *((M2C_UNK **)(((s8 *)arg0) + 0x1C));
    }
    *((M2C_UNK **)(((s8 *)(((u8 *)arg0) + 0x30)) + 8)) = var_a2;
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_002949F0);
}

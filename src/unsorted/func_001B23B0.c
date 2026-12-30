#include "m2c_prelude.h"
#include "task_callback.h"

extern void *D_00428160;
extern void func_001B2360();

void func_001B23B0(void *arg0)
{
    void *temp_v1;
    s8 *new_var;
    temp_v1 = *((void **)(((s8 *)D_00428160) + 0x89b0));
    new_var = D_00428160;
    if (temp_v1 == 0 || *((s16 *)(((s8 *)temp_v1) + 4)) != 3) {
        return;
    }
    *((void **)(new_var + 0x89b0)) = 0;
    *((s32 *)(((s8 *)arg0) + 0x30)) = 0;
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_001B2360);
}

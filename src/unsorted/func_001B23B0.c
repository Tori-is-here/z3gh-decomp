#include "m2c_prelude.h"
#include "task_callback.h"

extern void *g_render_data_base;
extern void func_001B2360();

void func_001B23B0(void *arg0)
{
    void *temp_v1;
    s8 *new_var;
    temp_v1 = *((void **)(((s8 *)g_render_data_base) + 0x89b0));
    new_var = (s8 *)g_render_data_base;
    if (temp_v1 == ((void *)0) || *((s16 *)(((s8 *)temp_v1) + 4)) != 3) {
        return;
    }
    *((void **)(new_var + 0x89b0)) = (void *)0;
    *((s32 *)(((s8 *)arg0) + 0x30)) = 0;
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_001B2360);
}

#include "m2c_prelude.h"
#include "task_callback.h"
extern u8 *D_0042855C;
extern void func_003125F0();
void func_00312850(void *task)
{
    if (*(s32 *)(D_0042855C + 0xC) == 1)
        set_task_callback(task, func_003125F0);
}

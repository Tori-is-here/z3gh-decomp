#include "m2c_prelude.h"
#include "task_callback.h"
extern void func_00285910();
void func_002862C0(u8 *task)
{
    if (task != 0) {
        *(s8 *)(task + 0x3C) = 3;
        *(s32 *)(task + 0x44) = 0;
        set_task_callback(task, func_00285910);
    }
}

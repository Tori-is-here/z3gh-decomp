#include "m2c_prelude.h"
#include "task_callback.h"
extern void func_002F2200();
void func_002F22C0(void *task)
{
    set_task_callback(task, func_002F2200);
}

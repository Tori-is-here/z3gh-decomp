#include "m2c_prelude.h"
#include "task_callback.h"
extern void func_002AF3E0(void);
extern void func_002AF4E0();
extern f32 D_004284AC;
void func_002AF4F0(void *task)
{
    func_002AF3E0();
    D_004284AC += 0.060000002f;
    if (!(D_004284AC < 0.6f))
        set_task_callback(task, func_002AF4E0);
}

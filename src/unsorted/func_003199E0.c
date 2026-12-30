#include "m2c_prelude.h"
#include "task_callback.h"
extern f32 D_0042803C;
extern void func_00319960();
void func_003199E0(u8 *task)
{
    u8 *data = task + 0x30;
    *(f32 *)(data + 0x14) += D_0042803C;
    if (!(*(f32 *)(data + 0x14) < 317.0f)) {
        *(s32 *)(data + 0x14) = 0;
        set_task_callback(task, func_00319960);
    }
}

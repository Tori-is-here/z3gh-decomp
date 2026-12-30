#include "m2c_prelude.h"
#include "task_callback.h"

s32 get_scene_runtime_mode();
extern void func_00275DE0();

void func_00275CC0(u8 *arg0)
{
    if (get_scene_runtime_mode() != 6) {
        return;
    }
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_00275DE0);
}

#include "m2c_prelude.h"
#include "task_callback.h"
extern s32 func_002ED7B0(void);
extern void func_002ED7D0(void);
extern void func_0031B2C0();
void func_0031B2D0(u8 *task)
{
    u8 *data = *(u8 **)(task + 0x30);
    if (func_002ED7B0() > 2) {
        func_002ED7D0();
        data[0xF] = 4;
        set_task_callback(task, func_0031B2C0);
    }
}

#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002C56A0();
extern void func_002F6CD0();

void func_002F6DE0(void *arg0)
{
    func_002C56A0(0xB000, 0x80000);
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_002F6CD0);
}

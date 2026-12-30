#include "m2c_prelude.h"
#include "task_callback.h"

s64 func_00300250();
M2C_UNK func_003003A0();
extern void func_002C3400();

void func_002C33A0(void *arg0)
{
    s64 temp_a0;
    temp_a0 = ((s64)(func_00300250() << 0x30)) >> 0x30;
    if (temp_a0 != 4) {
        return;
    }
    func_003003A0(temp_a0);
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_002C3400);
}

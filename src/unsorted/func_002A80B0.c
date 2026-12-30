#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002895D0();
M2C_UNK func_002895E0();
M2C_UNK func_002896C0();
M2C_UNK func_002898F0();
s32 func_002A7A50();
extern void func_002A8050();

void func_002A80B0(void *arg0)
{
    func_002898F0();
    func_002896C0();
    if (func_002A7A50(4) == 0) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_002A8050);
        func_002895E0(0);
        func_002895D0(0x98967F);
    }
}

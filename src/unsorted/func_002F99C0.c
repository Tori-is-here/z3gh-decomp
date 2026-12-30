#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_002ED7B0();
M2C_UNK func_002ED7D0();
M2C_UNK func_002F7460();
M2C_UNK func_002F8710();
extern void func_002F9CC0();

void func_002F99C0(void *arg0)
{
    s32 temp_s0;
    temp_s0 = *((s32 *)(((s8 *)arg0) + 0x30));
    func_002F8710(temp_s0);
    func_002F7460(temp_s0, 1);
    if (func_002ED7B0() <= 3 - 1) {
        return;
    }
    func_002ED7D0();
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_002F9CC0);
}

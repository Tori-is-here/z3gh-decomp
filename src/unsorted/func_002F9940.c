#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002F7460();
M2C_UNK func_002F8710();
s64 func_002FF810();
M2C_UNK func_002FF820();
extern void func_002F9CC0();

void func_002F9940(void *arg0)
{
    s8 *new_var;
    void *temp_s0;
    temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
    new_var = temp_s0;
    func_002F8710(temp_s0);
    func_002F7460(temp_s0, 1);
    if (func_002FF810(*((s32 *)(new_var + 0x5C))) << 0x30 >> 0x30 != 4) {
        return;
    }
    func_002FF820(*((s32 *)(new_var + 0x5C)));
    *((s32 *)(((s8 *)temp_s0) + 0x5C)) = 0;
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_002F9CC0);
}

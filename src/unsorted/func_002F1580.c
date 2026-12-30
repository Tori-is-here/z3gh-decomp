#include "m2c_prelude.h"
#include "task_callback.h"

void func_002F0960(void *arg0, f32 arg1);
extern f32 D_0042803C;
extern void func_002F1540();

void func_002F1580(void *arg0)
{
    f32 temp_f1;
    void *temp_s0;
    temp_s0 = ((u8 *)arg0) + 0x30;
    func_002F0960(temp_s0, M2C_FIELD(arg0, f32 *, 0x34) / 50.0f);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 4) - D_0042803C;
    M2C_FIELD(temp_s0, f32 *, 4) = temp_f1;
    if (temp_f1 >= 0.0f) {
        return;
    }
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_002F1540);
}

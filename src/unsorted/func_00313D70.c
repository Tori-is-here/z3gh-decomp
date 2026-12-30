#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00313190();
extern u8 func_00313B50[];
extern f32 D_0042803C;

void func_00313D70(void *arg0)
{
    f32 temp_f1;
    void *temp_s0;
    temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
    func_00313190(temp_s0);
    temp_f1 = *((f32 *)(((s8 *)temp_s0) + 0x40)) - D_0042803C;
    *((f32 *)(((s8 *)temp_s0) + 0x40)) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = (func_00313B50 == 0) ? (0) : ((TaskCallback)func_00313B50);
}

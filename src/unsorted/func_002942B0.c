#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_0028DBD0();
M2C_UNK func_00293C00();
extern f32 D_00428434;

void func_002942B0(u8 *arg0)
{
    if (!((D_00428434 = D_00428434 + 0.05f) < 1.0f)) {
        D_00428434 = 1.0f;
        *((TaskCallback *)(arg0 + 0x1C)) = (func_00293C00 == 0) ? (0) : ((TaskCallback)func_00293C00);
        func_00293C00();
    } else {
        func_0028DBD0();
    }
}

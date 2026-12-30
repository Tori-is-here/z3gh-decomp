#include "m2c_prelude.h"

void func_002F0F80(u8 *a, f32 b);
extern f32 D_0042803C;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_002F1B80();

void func_002F1C10(u8 *arg0)
{
    void (**new_var)();
    void (*var_v1)();
    f32 temp_f1;
    u8 *temp_s0;
    temp_s0 = arg0 + 0x30;
    func_002F0F80(temp_s0, 1.0f);
    if ((D_0058664E[0] | D_00586706[0]) & 8) {
        *((f32 *)(temp_s0 + 4)) = D_0042803C;
    }
    temp_f1 = *((f32 *)(temp_s0 + 4)) - D_0042803C;
    *((f32 *)(temp_s0 + 4)) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    *((f32 *)(temp_s0 + 4)) = 50.0f;
    if (func_002F1B80 == 0U) {
        var_v1 = 0;
    } else {
        var_v1 = (void (*)())func_002F1B80;
    }
    *((void **)(arg0 + 0x1C)) = (void *)var_v1;
}

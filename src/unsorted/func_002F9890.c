#include "m2c_prelude.h"

M2C_UNK func_002F7460();
M2C_UNK func_002F8710();
extern f32 D_0042803C;

void func_002F9890(void *arg0)
{
    f32 temp_f1;
    void *temp_s0;
    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    func_002F8710(temp_s0);
    func_002F7460(temp_s0, 1);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 0x1C) - D_0042803C;
    M2C_FIELD(temp_s0, f32 *, 0x1C) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    M2C_FIELD(temp_s0, s16 *, 0) = 6;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}

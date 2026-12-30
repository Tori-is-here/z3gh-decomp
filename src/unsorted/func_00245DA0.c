#include "m2c_prelude.h"
M2C_UNK func_00247620();
extern s32 D_00427A54;
extern s8 D_00428074;
extern u8 *D_00428160;
void func_00245DA0(s32 arg0)
{
    f32 var_f2;
    f32 var_f2_2;
    f32 *new_var[2];
    float new_var6;
    u8 *new_var4;
    u8 *temp_a3;
    u8 *temp_v0;
    temp_a3 = D_00428160 + arg0 * 0x2030 + 0x830;
    new_var[1] = (unsigned char *)(D_00427A54 + (arg0 << 7));
    if (*((s32 *)(((s8 *)new_var[1]) + 0x2C)) & 0x80) {
        temp_v0 = *((u8 **)(temp_a3 + 0x1354));
        var_f2 = (*((f32 *)(temp_v0 + 0x1A40)) > 0.0f) ? (((f32 *)(temp_v0 + 0x17D4))[1])
                                                       : (*((f32 *)(temp_v0 + 0x17D4)));
        new_var6 = *((f32 *)(temp_v0 + 0x17D8));
    } else {
        var_f2 = (*((f32 *)(temp_a3 + 0x1A40)) > 0.0f) ? (((f32 *)(temp_a3 + 0x17D4))[1])
                                                       : (*((f32 *)(temp_a3 + 0x17D4)));
        new_var6 = *((f32 *)(temp_a3 + 0x17D8));
    }
    temp_a3--;
    new_var4 = new_var[1];
    if (*((f32 *)(temp_a3 + 0x1 + 0x17C0)) <= 0.0f) {
        if (D_00428160 != 0) {
            var_f2_2 = *((f32 *)(D_00428160 + 0x8930));
        } else {
            temp_a3++;
            var_f2_2 = (D_00428074 != 3) ? (1.0f) : (1.2f);
        }
        new_var4 = new_var4 + 0x24;
        *((f32 *)new_var4) = *((f32 *)new_var4) - 0.005f * var_f2_2;
    } else {
        *((f32 *)(((s8 *)new_var[1]) + 0x24)) = var_f2 / new_var6;
    }
    temp_a3 = new_var[1];
    if (!(*((f32 *)(temp_a3 + 0x24)) <= 1.0f)) {
        *((f32 *)(temp_a3 + 0x24)) = 1.0f;
    }
    if (*((f32 *)(temp_a3 + 0x24)) <= 0.0f) {
        *((f32 *)(temp_a3 + 0x24)) = 0.0f;
    }
    func_00247620(arg0);
}

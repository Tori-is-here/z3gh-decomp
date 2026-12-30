#include "m2c_prelude.h"

void motion_float_angles_to_quaternion(f32 *, f32, f32, f32);
void func_0020BF40(u8 *, f32 *);
extern s32 D_00428340;
extern u8 *D_00543410[];

s32 func_00263800(u8 *arg0, u8 *arg1)
{
    f32 sp20[4];
    u8 *temp_s0;
    u8 *temp_a0;
    f32 x, y, z;
    temp_a0 = *(u8 **)(arg1 + 0x2C);
    z = *(f32 *)(temp_a0 + 8);
    y = *(f32 *)(temp_a0 + 4);
    x = *(f32 *)(temp_a0 + 0);
    temp_s0 = D_00543410[*(s32 *)(temp_a0 + 0xC)];
    if (D_00428340 != 0) {
        return 1;
    }
    if (temp_s0 != 0) {
        motion_float_angles_to_quaternion(sp20, (3.1415927f * (2.0f * z)) / 360.0f, (3.1415927f * (2.0f * y)) / 360.0f, (3.1415927f * (2.0f * x)) / 360.0f);
        func_0020BF40(temp_s0, sp20);
    }
    return 1;
}

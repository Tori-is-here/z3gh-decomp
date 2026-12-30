#include "m2c_prelude.h"
#include "vu_inline.h"

extern s32 D_0042825C;
extern M2C_UNK D_004DBF00[];

s32 func_00204530(u8 *arg0)
{
    s32 temp_a1;
    u8 *var_a3;
    u8 *new_var2;
    var_a3 = *((u8 **)(arg0 + 0x3C));
    new_var2 = arg0 + 0x44;
    while (var_a3 != new_var2) {
        temp_a1 = (int)(var_a3 + 0x40);
        {
            u8 *vu_ptr0 = var_a3 + 0x50;
            asm {
                lqc2 vf1, 0(temp_a1)
                lqc2 vf2, 0(vu_ptr0)
                vadd.xyzw vf1, vf1, vf2
                sqc2 vf1, 0(temp_a1)
            }
        }
        if (*((f32 *)(var_a3 + 0x4C)) <= 0.0f) {
            *(*((u8 ***)(var_a3 + 4))) = *((u8 **)var_a3);
            *((u8 ***)(*((u8 **)var_a3) + 4)) = *((u8 ***)(var_a3 + 4));
            *((s32 *)(arg0 + 0x4C)) = *((s32 *)(arg0 + 0x4C)) - 1;
            *(D_004DBF00 + D_0042825C * 1) = (int)var_a3;
            D_0042825C += 1;
            if (D_0042825C >= 0x800) {
                D_0042825C = 0;
            }
        }
        var_a3 = *((u8 **)var_a3);
    }

    return 0;
}

#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_00263010 (.L0025FEE0). */

s32 func_0020D630();
u8 * func_00211A10();
s32 create_ordered_resource_record_with_children();
extern u8 *D_00428160;

s32 func_00263010(void *arg0, u8 *arg1)
{
    M2C_UNK var_a1;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_s2;
    s32 temp_s1;
    s32 temp_v1;
    u8 *temp_a0;
    u8 *temp_s0_2;
    u8 *temp_s3;
    temp_a0 = *((u8 **)(arg1 + 0x2C));
    temp_s2 = *((s32 *)(temp_a0 + 8));
    temp_s1 = *((s32 *)(temp_a0 + 4));
    temp_v1 = *((s32 *)temp_a0);
    temp_s3 = ((u8 **)(D_00428160 + 0x8974))[*((s32 *)(temp_a0 + 0xC))];
    temp_s0_2 = func_00211A10(*((s32 *)(temp_a0 + 0x10)));
    *((s32 *)(temp_s0_2 + 0x98)) = func_0020D630(*((s32 *)(temp_s3 + 0x1350)), temp_s1, temp_v1);
    temp_a0_2 = *((s32 *)(temp_s0_2 + 0x98));
    if (temp_a0_2 != 0) {
        temp_a1 = *((s32 *)(temp_s3 + 0x1350));
        switch ((s16)temp_s2) {
        case 0x1:
            if (temp_a1 != 0) {
                var_a1 = 0x04000020;
            } else {
                var_a1 = 0x04000010;
            }
            break;

        case 0x2:
            if (temp_a1 != 0) {
                var_a1 = 0x04000008;
            } else {
                var_a1 = 0x04000004;
            }
            break;

        case 0x4:
            if (temp_a1 != 0) {
                var_a1 = 0x400020;
            } else {
                var_a1 = 0x400010;
            }
            break;

        case 0x8:
            var_a1 = 0x400008;
            break;

        case 0x10:
            var_a1 = 0x04000002;
            break;

        case 0x400:
            var_a1 = 0x04000040;
            break;

        case 0x800:
            if (temp_a1 != 0) {
                var_a1 = 0x04000100;
            } else {
                var_a1 = 0x04000080;
            }
            break;

        default:
            var_a1 = 0;
            break;
        }

        *((s32 *)(temp_s0_2 + 0x20E8)) = create_ordered_resource_record_with_children(temp_a0_2, var_a1, 0);
    }
    return 1;
}

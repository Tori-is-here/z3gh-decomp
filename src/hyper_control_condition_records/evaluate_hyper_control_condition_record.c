#include "m2c_prelude.h"

extern s32 D_0049C020[];
extern s8 D_004C6F39[];
extern u8 *D_0055ECC4[];

s32 evaluate_hyper_control_condition_record(u8 *arg0)
{
    s16 *var_a2_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_v1;
    s32 temp_v1_3;
    u32 temp_v0;
    var_a2 = *((s32 *)(arg0 + 0x20));
    temp_v1 = var_a2 >> 0x1C;
    if (var_a2 != -1) {
        switch (temp_v1) {
        case 0:

        case 1:
            var_a2 = *((s32 *)(((u8 *)D_0049C020) + (var_a2 & 0x0FFFFFFC)));
            break;

        case 2:
            var_a2 = *((s32 *)(*D_0055ECC4 + (var_a2 & 0x0FFFFFFC)));
            break;

        case 3:
            var_a2 = 0;
        }

        temp_v0 = *((u32 *)(arg0 + 0x24));
        temp_a1 = *((s64 *)(arg0 + 0x28));
        switch (temp_v0) {
        case 0:
            var_a2 = var_a2 == temp_a1;
            break;

        case 1:
            var_a2 = var_a2 != temp_a1;
            break;

        case 2:
            var_a2 = temp_a1 < var_a2;
            break;

        case 3:
            var_a2 = var_a2 >= temp_a1;
            break;

        case 4:
            var_a2 = var_a2 < temp_a1;
            break;

        case 5:
            var_a2 = var_a2 <= temp_a1;
            break;
        }

        if (var_a2 == 0) {
            return 0;
        }
    }
    temp_a1_2 = *((s32 *)(arg0 + 0x2C));
    if (temp_a1_2 != -1) {
        var_v1 = 0;
        var_a2_3 = (s16 *)(*D_0055ECC4 + 0x11F0);
    loop_26:
        if (*var_a2_3 != temp_a1_2) {
            var_v1 += 1;
            var_a2_3 += 1;
            if (var_v1 < 7) {
                goto loop_26;
            }
        }

        if (var_v1 == 7) {
            return 0;
        }
    }
    temp_v1_2 = *((s32 *)(arg0 + 0x30));
    if (temp_v1_2 != -1 && (*(D_004C6F39 + temp_v1_2) & 0xFF) == 0) {
        return 0;
    }
    temp_v1_3 = *((s8 *)(*D_0055ECC4 + 0x11E7));
    if (*((s32 *)(arg0 + 0x34)) > temp_v1_3) {
    fail:
        return 0;

    } else {
        if (*((s32 *)(arg0 + 0x38)) < temp_v1_3)
            goto fail;
    }
    return 1;
}

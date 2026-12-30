#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_001AEA30 (.L001ACFB0). */

s32 update_character_completion_state();
extern u8 *D_00428160;

typedef struct { s16 status; u8 pad[0x202E]; } ActorStatusRow;
typedef struct { s32 state; u8 pad[0x202C]; } ActorStateRow;
typedef struct {
    s8 pad_0[0x1350];
    s32 unk_1350;
    u8 *unk_1354;
    s8 pad_1358[0x4C];
    s16 unk_13A4;
    s8 pad_13A6[0x41E];
    f32 unk_17C4;
    s8 pad_17C8[0xD0];
    s32 unk_1898;
    s8 pad_189C[0x458];
    u8 *unk_1CF4;
    s8 pad_1CF8[0x31D];
    s8 unk_2015;
    s8 pad_2016[0x7];
    s8 unk_201D;
    s8 pad_201E[0x1362];
    s32 unk_3380;
    s8 pad_3384[0x50];
    s16 unk_33D4;
    s8 pad_33D6[0x41A];
    f32 unk_37F0;
    f32 unk_37F4;
    s8 pad_37F8[0x52C];
    u8 *unk_3D24;
    s8 pad_3D28[0x325];
    s8 unk_404D;
} S_temp_s3;

s32 func_001AEA30(void)
{
    S_temp_s3 *temp_s3;
    s32 var_s2;
    s8 *new_var2;
    f32 temp_f0;
    s32 var_s1;
    s8 *new_var3;
    s16 temp_v1_2;
    s8 *var_s0;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v0_2;
    s8 *new_var4;
    u8 *var_a0;
    float new_var;
    temp_s3 = D_00428160 + 0x830;
    new_var2 = D_00428160;
    if (*(new_var2 + 0x8AF1) > 0) {
        *((s32 *)(new_var2 + 0x893C)) = 4;
        *((s32 *)(new_var2 + 0x8940)) = *(new_var2 + 0x8AF1) - 1;
        *((s32 *)(new_var2 + 0x8944)) =
            ((s16(*)[0x1018])(((u8 *)temp_s3) + 0x13A4))[*((s32 *)(new_var2 + 0x8940))][0];
        ((s32(*)[0x80C])(((u8 *)temp_s3) + 0x1AC4))[1 - *((s32 *)(new_var2 + 0x8940))][0] = 0;
        *(new_var2 + 0x8AF1) = -(*(new_var2 + 0x8AF1));
        return 1;
    }
    var_s2 = 0;
    var_s1 = 0;
    if (0 < *((s32 *)(new_var2 + 0x8918))) {
        var_s0 = temp_s3;
        do {
            if (update_character_completion_state(var_s0) == 0) {
                var_s2 |= 1 << var_s1;
            }
            var_s1 += 1;
            var_s0 += 0x2030;
        } while (var_s1 < *((s32 *)(new_var2 + 0x8918)));
    }
    switch (var_s2) {
    case 2:
        *((s32 *)(new_var2 + 0x893C)) = (temp_s3->unk_201D) ? (2) : (0);
        *((s32 *)(new_var2 + 0x8940)) = temp_s3->unk_1350;
        *((s32 *)(new_var2 + 0x8944)) = temp_s3->unk_13A4;
        break;

    case 1:
        *((s32 *)(new_var2 + 0x893C)) = (temp_s3->unk_404D) ? (2) : (0);
        *((s32 *)(new_var2 + 0x8940)) = temp_s3->unk_3380;
        *((s32 *)(new_var2 + 0x8944)) = temp_s3->unk_33D4;
        break;

    case 3:
        *((s32 *)(new_var2 + 0x893C)) = 1;
        *((s32 *)(new_var2 + 0x8940)) = -1;
        *((s32 *)(new_var2 + 0x8944)) = -1;
        break;
    }

    if (var_s2 != 0) {
        return 1;
    }
    temp_v1 = *((s32 *)(new_var2 + 0x7EC));
    if (temp_v1 > 0 && temp_v1 <= ((s32)(*((f32 *)(new_var2 + 0x8948))))) {
        *((s32 *)(new_var2 + 0x893C)) = 3;
        var_a0 = temp_s3;
        if (temp_s3->unk_2015 != 0) {
            var_a0 = temp_s3->unk_1354;
        }
        temp_v1_2 = *((s16 *)(new_var2 + 0x7FE));
        switch (temp_v1_2) {
        case 1:
            *((s32 *)(new_var2 + 0x8940)) = *((s32 *)(var_a0 + 0x1350));
            *((s32 *)(new_var2 + 0x8944)) = *((s16 *)(var_a0 + 0x13A4));
            break;

        case 2:
            *((s32 *)(new_var2 + 0x8940)) = *((s32 *)(*((u8 **)(var_a0 + 0x1354)) + 0x1350));
            *((s32 *)(new_var2 + 0x8944)) = *((s16 *)(*((u8 **)(var_a0 + 0x1354)) + 0x13A4));
            break;

        default:
            var_v0 = *((s16 *)(temp_s3->unk_1CF4 + 0x1E)) - temp_s3->unk_1898 - 1;
            var_v0 = (var_v0 > 0) ? (var_v0) : (0);
            new_var4 = (new_var3 = temp_s3) + 0x17C0;
            new_var = *((f32 *)new_var4) + var_v0 * temp_s3->unk_17C4;
            var_v0_2 = *((s16 *)(temp_s3->unk_3D24 + 0x1E)) - *((s32 *)(new_var3 + 0x38C8)) - 1;
            var_v0_2 = (var_v0_2 > 0) ? (var_v0_2) : (0);
            temp_f0 = temp_s3->unk_37F0 + var_v0_2 * temp_s3->unk_37F4;
            if (!(new_var <= temp_f0)) {
                *((s32 *)(new_var2 + 0x8940)) = temp_s3->unk_1350;
                *((s32 *)(new_var2 + 0x8944)) = temp_s3->unk_13A4;
            } else {
                if (new_var < temp_f0) {
                    *((s32 *)(new_var2 + 0x8940)) = temp_s3->unk_3380;
                    *((s32 *)(new_var2 + 0x8944)) = temp_s3->unk_33D4;
                } else {
                    *((s32 *)(new_var2 + 0x8940)) = -1;
                    *((s32 *)(new_var2 + 0x8944)) = -1;
                }
            }
            break;
        }

        return 1;
    }
    return 0;
}

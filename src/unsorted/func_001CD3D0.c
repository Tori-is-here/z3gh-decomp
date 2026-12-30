#include "m2c_prelude.h"

M2C_UNK configure_character_audio_resource_request();
u8 * register_tcb();
M2C_UNK retire_tcb_record();
extern M2C_UNK func_001CC120[];
extern M2C_UNK func_001CC160[];
extern M2C_UNK D_004208C0[];
extern u8 *D_00428160;

s32 func_001CD3D0(u8 **arg0, u8 *arg1)
{
    u8 *new_var4;
    f32 var_f1;
    s32 temp_s2;
    f32 temp_f0;
    s32 temp_s5;
    s32 var_a1;
    s32 var_s4;
    u32 var_s3;
    u8 *temp_a0;
    u8 *temp_s0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1;
    u8 **new_var2;
    u8 *var_a0;
    temp_v1 = *((u8 **)(arg1 + 0x2C));
    temp_s0 = D_00428160;
    var_s4 = *((s32 *)(temp_v1 + 8));
    temp_s2 = *((s32 *)temp_v1);
    temp_s5 = *((s32 *)(temp_v1 + 4));
    switch (var_s4) {
    case -1:
        var_s4 = 0x6b;
        break;

    case -2:
        var_s4 = 0x6c;
        break;
    }

    temp_v0 = *arg0;
    temp_v0_2 = register_tcb(func_001CC160, 0, *((s32 *)(temp_v0 + 0x10)), *((s32 *)(temp_v0 + 0x14)),
                             *((s32 *)(temp_v0 + 0x18)), D_004208C0);
    new_var2 = (u8 **)(temp_v0_2 + 0x3C);
    *((s32 *)(temp_v0_2 + 0x30)) = 0;
    *((f32 *)(temp_v0_2 + 0x34)) = temp_s2;
    *((M2C_UNK **)(temp_v0_2 + 0x38)) = func_001CC120;
    var_s3 = 2;
    var_f1 = *((f32 *)(temp_s0 + 0x61C));
    for (var_a1 = 3; var_a1 < 5; var_a1 += 1) {
        var_a0 = temp_s0 + var_a1 * 0x20;
        temp_f0 = *((f32 *)(var_a0 + 0x5DC));
        if (!(var_f1 <= temp_f0)) {
            var_f1 = temp_f0;
            var_s3 = var_a1;
        }
    }

    *new_var2 = D_00428160 + (var_s3 << 5) + 0x5C4;
    configure_character_audio_resource_request(*new_var2, var_s4, temp_s5, -1);
    new_var4 = D_00428160;
    temp_a0 = temp_v0_2 + 0x30;
    if (*((s32 *)(new_var4 + 0x892C)) == 0) {
        *((s32 *)temp_a0) += 1;
        if (!(*((s32 *)temp_a0) * *((f32 *)(new_var4 + 0x8930)) < *((f32 *)(temp_a0 + 4)))) {
            (*((M2C_UNK(**)(u8 *))(temp_a0 + 8)))(temp_v0_2);
            retire_tcb_record(temp_v0_2);
        }
    }
    *((s32 *)arg1) = var_s3;
    return 1;
}

#include "m2c_prelude.h"

u8 * register_priority_ordered_record();
extern M2C_UNK D_00420F00[];
extern s32 D_004D27D4[];
extern s32 D_004D27E0[];
extern void func_001F6850();
extern void func_001F69E0();

void register_ground_callback_record_for_index(s32 arg0)
{
    int new_var;
    s32 temp_a1;
    s8 *new_var3;
    s32 var_a3;
    s8 *var_a2_2;
    int new_var4;
    u8 *temp_a0;
    u8 *temp_s0;
    u8 *temp_v0;
    u8 *temp_v1;
    s8 *new_var2;
    u8 *var_v1;
    new_var4 = *D_004D27D4 + *D_004D27E0 * 0x24;
    temp_s0 = (unsigned char *)(*((s32 *)(new_var4 + 0xC)) + (arg0 << 5));
    new_var3 = (s8 *)temp_s0;
    temp_a0 = *((u8 **)(new_var3 + 4));
    new_var2 = (s8 *)temp_a0;
    for (temp_a1 = (temp_a1 = 0); temp_a1 < *((s32 *)(new_var2 + 4)); temp_a1 += 1) {
        var_v1 = temp_a0 + temp_a1 * 8;
        *((s32 *)(var_v1 + 8)) = 0;
    }

    temp_v0 = register_priority_ordered_record(0x80000000, D_00420F00, temp_s0, &func_001F6850, &func_001F69E0);
    *((s32 *)(temp_v0 + 0x20)) = *((s32 *)(temp_v0 + 0x20)) & ~0x10;
    *((s32 *)(temp_v0 + 0x20)) = *((s32 *)(temp_v0 + 0x20)) | 0x10;
    temp_v1 = *(*((u8 ***)(*((u8 **)(*((u8 **)(new_var3 + 4)))) + 0x1C)));
    new_var = 0;
    if (temp_v1 != 0) {
        temp_a1 = *((s32 *)(temp_v1 + 0x10));
        for (var_a3 = 0; var_a3 < temp_a1; var_a3 += 1) {
            var_a2_2 = *((s8 **)(temp_v1 + 0x1C)) + var_a3 * 0x20;
            if (*var_a2_2 == 0x58) {
                new_var |= 0x200;
            }
        }
    }
    *((s32 *)(temp_v0 + 0x20)) = *((s32 *)(temp_v0 + 0x20)) & ~new_var;
    *((s32 *)(temp_v0 + 0x20)) = *((s32 *)(temp_v0 + 0x20)) | new_var;
}

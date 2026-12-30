#include "m2c_prelude.h"

M2C_UNK memset_00125858();
M2C_UNK release_pool_block();
extern s32 D_0042821C;
extern M2C_UNK D_004C7230[];
extern M2C_UNK D_004D2230[];
extern M2C_UNK D_004D2630[];
extern M2C_UNK *D_004D2654[];
extern M2C_UNK D_004D26E0[];
extern M2C_UNK *D_004D2708[];

void cleanup_callback_record_registry(void)
{
    M2C_UNK *var_s0;
    s32 temp_a0;
    s32 temp_a0_2;
    u8 *temp_a0_3;
    s8 *new_var;
    s32 temp_a0_4;
    var_s0 = D_004D2654[0];
    if (var_s0 != D_004D26E0) {
        do {
            new_var = var_s0;
            if ((*((s32 *)(new_var + 0x20)) & 0x1800) == 0x1800) {
                temp_a0 = *((s32 *)(new_var + 0x3C));
                if (temp_a0 != 0) {
                    release_pool_block(temp_a0);
                }
            }
            if ((*((s32 *)(new_var + 0x20)) & 0x400) == 0x400) {
                temp_a0_2 = *((s32 *)(new_var + 0x30));
                if (temp_a0_2 != 0) {
                    release_pool_block(temp_a0_2);
                }
            }
            if ((*((s32 *)(new_var + 0x20)) & 0x4800) == 0x4800) {
                temp_a0_3 = (u8 *)(*((s32 *)(new_var + 0x44)));
                new_var = (s8 *)(new_var + 0x30);
                if (temp_a0_3 != 0) {
                    release_pool_block(temp_a0_3);
                }
                temp_a0_4 = *((s32 *)(new_var + 0xC));
                if (temp_a0_4 != 0) {
                    release_pool_block(temp_a0_4);
                }
            }
            var_s0 = *((M2C_UNK **)(((s8 *)var_s0) + 0x24));
        } while (var_s0 != D_004D26E0);
    }
    D_0042821C = 0;
    memset_00125858(D_004C7230, 0, 0xB000);
    memset_00125858(D_004D2230, 0, 0x400);
    memset_00125858(D_004D2630, 0, 0xB0);
    memset_00125858(D_004D26E0, 0, 0xB0);
    D_004D2654[0] = D_004D26E0;
    D_004D2708[0] = D_004D2630;
}

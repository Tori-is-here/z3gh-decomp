#include "m2c_prelude.h"

extern M2C_UNK D_00404640[];
extern M2C_UNK D_004046B0[];
extern s32 D_004D3464[];

void dispatch_descriptor_record_phase_callbacks(u8 *arg0) {
    s32 temp_a1;
    s32 temp_a2;
    u8 *temp_a0;
    u8 *var_s0;

    if (((*D_004D3464) != 0) && (M2C_FIELD(arg0, s32 *, 0x38) > 0)) {
        var_s0 = M2C_FIELD(arg0, u8 **, 0x30);
        if (var_s0 != NULL) {
            do {
                temp_a0 = M2C_FIELD(var_s0, u8 **, 8);
                temp_a2 = M2C_FIELD(M2C_FIELD(temp_a0, u8 **, 0x14), s32 *, 4);
                temp_a1 = temp_a2 & 0xFFFF0000;
                switch (temp_a1) {                  /* irregular */
                case 0x10000:
                    if (M2C_FIELD(temp_a0, s32 *, 0x20) != 0) {
                        M2C_FIELD(((u8 *)D_00404640 + ((temp_a2 & 0xFFFF) * 0x10)), M2C_UNK (**)(u8 *, s32, s32), 8)(temp_a0, temp_a1, temp_a2);
                    }
                    break;
                case 0x20000:
                    M2C_FIELD(((u8 *)D_004046B0 + ((temp_a2 & 0xFFFF) * 0x10)), M2C_UNK (**)(u8 *, s32, s32), 8)(temp_a0, temp_a1, temp_a2);
                    break;
                }
                var_s0 = M2C_FIELD(var_s0, u8 **, 0);
            } while (var_s0 != NULL);
        }
    }
}

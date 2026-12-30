#include "m2c_prelude.h"

extern s32 D_00428254;
extern s32 D_0042825C;
extern s32 D_004DBB00[];
extern s32 D_004DBF00[];

void recycle_descriptor_processing_record(u8 *arg0)
{
    M2C_UNK *var_a3;
    s32 temp_a2;
    u8 *temp_a2_2;
    temp_a2 = M2C_FIELD(arg0, s32 *, 0x20);
    if (((void *)temp_a2) != 0) {
        D_004DBF00[D_0042825C] = temp_a2;
        D_0042825C += 1;
        if (D_0042825C >= 0x800) {
            D_0042825C = 0;
        }
    }
    if ((M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x14), s32 *, 4) & 0xFFFF0000) == 0x20000) {
        var_a3 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
        temp_a2_2 = arg0 + 0x44;
        if (var_a3 != temp_a2_2) {
            do {
                D_004DBF00[D_0042825C] = (int)var_a3;
                D_0042825C += 1;
                if (D_0042825C >= 0x800) {
                    D_0042825C = 0;
                }
                var_a3 = (int *)(*var_a3);
            } while (var_a3 != temp_a2_2);
        }
    }
    D_004DBB00[D_00428254] = (int)arg0;
    D_00428254 += 1;
    if (D_00428254 >= 0x100) {
        D_00428254 = 0;
    }
}

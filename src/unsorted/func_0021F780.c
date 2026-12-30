#include "m2c_prelude.h"

s32 func_00244880();
M2C_UNK memcpy_001256A0();
M2C_UNK memset_00125858();
extern M2C_UNK D_00421A80[];
extern M2C_UNK *D_00427A04;
extern M2C_UNK D_00428288;
extern M2C_UNK D_00428290;

s32 func_0021F780(u8 *arg0) {
    M2C_UNK *temp_s0;
    s32 temp_v0;
    s32 var_s0;
    u8 *temp_s1;

    temp_s0 = D_00427A04;
    temp_s1 = temp_s0 + 0x41C;
    memset_00125858(temp_s0, 0, 0x1180);
    memset_00125858(&D_00428288, 0, 4);
    memset_00125858(&D_00428290, 0, 8);
    M2C_FIELD(temp_s1, s16 *, 0) = (s16) M2C_FIELD(arg0, s16 *, 0x152);
    M2C_FIELD(temp_s1, s16 *, 2) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(D_00427A04, f32 *, 0x1074) = (f32) M2C_FIELD(arg0, s32 *, 0x15C);
    memcpy_001256A0(D_00427A04 + 0x3CC, arg0 + 0x10, 0x140);
    if (M2C_FIELD(temp_s0, s16 *, 0x1070) == 3) {
        M2C_FIELD(temp_s0, s16 *, 0x10D2) = 0;
    }
    var_s0 = 0;
    ((M2C_UNK (*)())(*(s32 *)(&(*D_00421A80) + (M2C_FIELD(temp_s1, s16 *, 0) * 1))))();
    temp_v0 = func_00244880();
    if (temp_v0 != 0) {
        var_s0 = temp_v0;
    }
    return var_s0;
}

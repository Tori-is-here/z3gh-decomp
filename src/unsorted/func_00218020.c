#include "m2c_prelude.h"

M2C_UNK func_0020CE20();
M2C_UNK func_0020EFC0();
M2C_UNK func_0020FD40();
M2C_UNK func_00211A40();
M2C_UNK func_00211BC0();
M2C_UNK func_0021A700();
M2C_UNK func_0021A730();
M2C_UNK func_00248400();
M2C_UNK func_00248480();
M2C_UNK func_0024BA60();
M2C_UNK func_0024BB60();
M2C_UNK memset_00125858();
extern u8 *D_004279D0;
extern u8 *D_0051E650[32];
extern s32 D_0051E654[];
extern u8 *D_0051E6D0[32];
extern u8 **D_0051E6D4[];

void func_00218020(void)
{
    s32 temp_v0;
    u8 *var_s0;
    u8 *var_s0_2;
    var_s0 = D_0051E650[0];
    if (var_s0 != ((u8 *)D_0051E6D0)) {
        do {
            if (((u64)(((s64)(*((s16 *)(var_s0 + 0x1E)))) << 0x20)) >> 0x20 != 0) {
                *((s32 *)(var_s0 + 8)) = -1;
                temp_v0 = *((s32 *)(var_s0 + 0xC));
                if (temp_v0 > 0) {
                    ((M2C_UNK (*)(u8 *))temp_v0)(var_s0);
                }
            }
            var_s0 = *((u8 **)var_s0);
        } while (var_s0 != ((u8 *)D_0051E6D0));
    }
    var_s0_2 = D_0051E650[0];
    if (var_s0_2 != ((u8 *)D_0051E6D0)) {
        do {
            if (*((s32 *)(var_s0_2 + 8)) == -1) {
                func_0020EFC0(var_s0_2);
            }
            var_s0_2 = *((u8 **)var_s0_2);
        } while (var_s0_2 != ((u8 *)D_0051E6D0));
    }
    func_00211A40(-1);
    func_0020CE20(-1);
    func_0021A700();
    func_00248400();
    func_0024BA60();
    memset_00125858(D_004279D0, 0, 0xA0);
    memset_00125858(D_0051E650, 0, 0x80);
    memset_00125858(D_0051E6D0, 0, 0x80);
    D_0051E650[0] = (u8 *)D_0051E6D0;
    D_0051E654[0] = 0;
    D_0051E6D0[0] = 0;
    D_0051E6D4[0] = D_0051E650;
    func_00211BC0(-1);
    func_0020FD40(-1);
    func_0021A730();
    func_00248480();
    func_0024BB60();
}

#include "m2c_prelude.h"

extern u8 *D_00428160;

void configure_atr_track_pointer_words(u8 *arg0, u8 *arg1)
{
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_v1;
    u8 *temp_a2;
    temp_a2 = M2C_FIELD(arg1, u8 **, 0);
    temp_v1 = M2C_FIELD(arg1, s32 *, 0x10);
    if (temp_a2 != NULL) {
        M2C_FIELD(arg0, u8 **, 0x20) = temp_a2;
    } else {
        M2C_FIELD(arg0, u8 **, 0x20) = D_00428160 + 0x60;
    }
    temp_a2_2 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_a2_2 != 0) {
        M2C_FIELD(arg0, s32 *, 0x24) = temp_a2_2;
    } else {
        M2C_FIELD(arg0, s32 *, 0x24) = M2C_FIELD(D_00428160, s32 *, 0x264);
    }
    temp_a2_3 = M2C_FIELD(arg1, s32 *, 8);
    if (((void *)temp_a2_3) != 0) {
        M2C_FIELD(arg0, s32 *, 0x28) = temp_a2_3;
    } else if (M2C_FIELD(arg1, s16 *, 0x2C) & 0x8000) {
        M2C_FIELD(arg0, s32 *, 0x28) = temp_v1 + M2C_FIELD(arg1, s32 *, 0x18) * 0x10 + 0x650;
    } else {
        M2C_FIELD(arg0, s32 *, 0x28) = temp_v1 + M2C_FIELD(arg0, s32 *, 0x68) * 0x10 + 0x650;
    }
    temp_a2_4 = M2C_FIELD(arg1, s32 *, 0xC);
    if (((void *)temp_a2_4) != 0) {
        M2C_FIELD(arg0, s32 *, 0x2C) = temp_a2_4;
    } else {
        if (M2C_FIELD(arg1, s16 *, 0x2C) & 0x8000) {
            M2C_FIELD(arg0, s32 *, 0x2C) = temp_v1 + M2C_FIELD(arg1, s32 *, 0x1C) * 0x10 + 0x650;
        } else {
            M2C_FIELD(arg0, s32 *, 0x2C) = temp_v1 + M2C_FIELD(arg0, s32 *, 0x6C) * 0x10 + 0x650;
        }
    }
}

#include "m2c_prelude.h"

void func_002457E0(s32, s32);
extern s32 D_00427A54;
extern s32 D_00428160;

void func_002462C0(s32 arg0, s32 arg1)
{
    s16 state;
    u8 *temp_s0;
    u8 *temp_t0;
    temp_t0 = (u8 *)(D_00428160 + arg0 * 0x2030 + 0x830);
    temp_s0 = (u8 *)(D_00427A54 + (arg0 << 7));
    switch (arg1) {
    case 0:

    case 1:
        if (!(*((s32 *)(temp_s0 + 0x2C)) & 2)) {
            if (*((s16 *)(temp_t0 + 0xCAC)) == 4) {
                *((s32 *)(temp_s0 + 0x2C)) = *((s32 *)(temp_s0 + 0x2C)) | 2;
                *((s32 *)(temp_s0 + 0x2C)) &= ~4;
                break;
            }
            *((s32 *)(temp_s0 + 0x2C)) = *((s32 *)(temp_s0 + 0x2C)) & ~2;
            *((s32 *)(temp_s0 + 0x2C)) &= ~4;
            break;
        }
        state = *((s16 *)(temp_t0 + 0xCAC));
        if (state == 4) {
            break;
        }
        if (state == 14) {
            func_002457E0(arg0, 3);
        }
        *((s32 *)(temp_s0 + 0x2C)) &= ~2;
        *((s32 *)(temp_s0 + 0x2C)) &= ~4;
        break;

    case 2:
        *((s32 *)(temp_s0 + 0x2C)) |= 2;
        *((s32 *)(temp_s0 + 0x2C)) |= 4;
        break;

    case 3:
        *((s32 *)(temp_s0 + 0x2C)) &= ~2;
        *((s32 *)(temp_s0 + 0x2C)) |= 4;
        break;
    }
}

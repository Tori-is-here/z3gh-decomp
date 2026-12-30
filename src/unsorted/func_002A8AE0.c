#include "m2c_prelude.h"

extern u8 *D_00428480;
extern s8 D_0046A659[16];
extern u8 D_0049B1CD[16];
extern u32 D_0049C020[0xAC48];

void func_002A8AE0(void)
{
    s32 i;
    u8 *base = (u8 *)D_0049C020;
    s32 bits = 0;
    u8 *st;
    for (i = 0; i < 0x26; i++) {
        s32 shift = i % 16 * 2;
        if (((s32)((D_0049C020[i / 16] & 3 << shift) >> shift)) > 0) {
            bits |= 1 << i;
        }
    }

    if ((bits & 0x23C9D) == 0x23C9D && base[0x2B11D] < D_0049B1CD[0]) {
        base[0x2B11D]++;
        st = D_00428480;
        *((s32 *)(((u8 *)(*((s32 *)(st + 0xF8)) * 4)) + ((u32)st) + 0x100)) = 0x204;
        *((s32 *)(((u8 *)(*((s32 *)(st + 0xF8)) * 4)) + ((u32)st) + 0x110)) = 1;
        (*((s32 *)(st + 0xF8)))++;
        D_0046A659[0] = 1;
    }
}

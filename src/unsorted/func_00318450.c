#include "m2c_prelude.h"
M2C_UNK func_002F3170();
M2C_UNK func_003179E0();
M2C_UNK memcpy_001256A0();
extern s32 D_004283D8;
extern s8 D_0046A5B1[];
extern s8 D_0046A5CC[];
extern u8 D_00578830[];
void func_00318450(u8 *arg0)
{
    s8 mask = 0;
    s32 i = 0;
    s32 *p = &D_004283D8;
    s8 old;
    s8 index;
    for (; i < 2; i++) {
        p = &D_004283D8 + i;
        if ((*p & 0x7FFF) == 4) {
            mask |= 1 << i;
        }
    }

    old = *(arg0 + 0xE);
    if (old != -1 && old == mask) {
        return;
    }
    *(arg0 + 0xE) = mask;
    index = *(arg0 + 0xB);
    func_002F3170(D_00578830 + index * 0xBC0 + 0x10, *D_0046A5B1, *D_0046A5CC, index);
    memcpy_001256A0(arg0 + 0x20C, D_00578830 + *((s8 *)(arg0 + 0xB)) * 0xBC0 + 0x6B6, 0x4EC);
    func_00317F40(arg0);
    func_003179E0(arg0);
}

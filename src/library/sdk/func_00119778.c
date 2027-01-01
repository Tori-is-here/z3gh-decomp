#include "common.h"

extern s32 D_003A4880;
extern volatile s32 D_003A47E0;
extern volatile s32 D_003A47B4;
extern volatile s32 D_003A47A8;
extern u8 D_003A5950[];

s32 func_00118AC8();
s32 func_00118970(s32);
void func_0010D770(void *, s32);
s32 func_0010E1A8(void *, s32, s32, void *, s32, void *, s32, void (*)(void), void *);
void func_0010A280(s32);
void func_001180B0(void);

s32 func_00119778(s32 arg0)
{
    s32 *data = &D_003A4880;

    if (func_00118AC8() == 6 || func_00118970(9) == 0)
        return 0;
    D_003A4880 = arg0;
    func_0010D770(data, 4);
    D_003A47E0 = 4;
    D_003A47B4 = 1;
    if (func_0010E1A8(D_003A5950, 5, 1, data, 4, 0, 0, func_001180B0, &D_003A47E0) < 0) {
        D_003A47E0 = 0;
        D_003A47B4 = 0;
        func_0010A280(D_003A47A8);
        return 0;
    }
    return 1;
}

#include "common.h"

s32 func_0015B560(void);
s32 func_0015B5A0(s32, s32, s32, s32, s32);

extern s32 D_003C4870;
extern s32 D_00418D38;

s32 func_0015B758(s32 arg0, s32 arg1, s32 arg2)
{
    if (D_003C4870 == 0) {
        func_0015B560();
    }
    func_0015B5A0((s32)&D_00418D38, 6, arg0, arg1, arg2);
    return 0;
}

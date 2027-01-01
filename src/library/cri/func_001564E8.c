#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    u8 *unknown_04;
    u8 pad_08[0x4];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    u8 pad_18[0x1C];
    s32 unknown_34;
    s32 unknown_38;
    s32 unknown_3C;
    s32 unknown_40;
} Object;

void ADXERR_CallErrFunc1(s8 *);
void func_0015E080(void *, s32, s32, s32, s32);
s8 func_0015E150(u8 *);
void func_0015E0F8(void *);
s32 func_0015E950(u8 *);
s32 func_0015E958(u8 *);

extern s8 D_00417DE0;

s32 func_001564E8(Object *arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;

    if (arg1 == 0) {
        ADXERR_CallErrFunc1(&D_00417DE0);
        return -1;
    }
    arg0->unknown_34 = arg2;
    arg0->unknown_38 = arg1;
    arg0->unknown_14 = 0;
    func_0015E080(arg0->unknown_04, arg1, arg2, 0, 0xFFFFF);
    if (func_0015E150(arg0->unknown_04) == 4) {
        func_0015E0F8(arg0->unknown_04);
        return -1;
    }
    arg0->unknown_10 = func_0015E950(arg0->unknown_04);
    temp_v0 = func_0015E958(arg0->unknown_04);
    arg0->unknown_0C = temp_v0;
    arg0->unknown_3C = 0;
    arg0->unknown_40 = temp_v0;
    return 0;
}

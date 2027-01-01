#include "common.h"

typedef struct Words {
    s32 value[3];
} Words;

typedef struct Chars {
    s8 value[4];
} Chars;

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x1];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    Chars unknown_14;
} Object;

void func_001661B8(s32);
s32 func_00118B60(s32);
void func_001713F0(void);
void func_00171468(void);

s32 func_00165408(Object *arg0, s32 arg1, s32 arg2, s32 arg3, Chars *arg4)
{
    s32 result = 0;
    s32 state;

    func_001661B8(0x1200);
    state = func_00118B60(1);
    func_001661B8(0x1201);
    if (state == 1)
        return 0;
    func_001713F0();
    if (arg0->unknown_02 == 0 || arg0->unknown_02 == 3 || arg0->unknown_02 == 9) {
        arg0->unknown_01 = 1;
        arg0->unknown_02 = 1;
        result = 1;
        arg0->unknown_08 = arg1;
        arg0->unknown_14 = *arg4;
        arg0->unknown_0C = arg2;
        arg0->unknown_10 = arg3;
        arg0->unknown_04 = 0;
    }
    func_00171468();
    return result;
}

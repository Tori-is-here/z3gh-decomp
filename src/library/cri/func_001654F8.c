#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x1];
    s32 unknown_04;
    u8 pad_08[0x10];
    s32 unknown_18;
    u8 pad_1C[0x4];
    s64 unknown_20;
    s64 unknown_28;
    s32 unknown_30;
} Object;

void func_001713F0(void);
void func_00171468(void);

s32 func_001654F8(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 var_s4;
    s8 temp_v1;

    var_s4 = 0;
    func_001713F0();
    temp_v1 = arg0->unknown_02;
    if ((temp_v1 == 0) || (temp_v1 == 3) || (temp_v1 == 9)) {
        arg0->unknown_01 = 2;
        arg0->unknown_30 = arg1;
        arg0->unknown_02 = 1;
        var_s4 = 1;
        arg0->unknown_18 = arg4;
        arg0->unknown_20 = arg3;
        arg0->unknown_28 = arg2;
        arg0->unknown_04 = 0;
    }
    func_00171468();
    return var_s4;
}

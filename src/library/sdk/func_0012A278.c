#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
} Object;

s32 func_00124188(s32, s32);

s32 func_0012A278(s32 arg0, Object *arg1)
{
    s32 temp_v0;

    if (arg1->unknown_08 == 0) {
        arg1->unknown_04 = 0;
        return 0;
    }
    temp_v0 = func_00124188(arg0, arg1);
    arg1->unknown_08 = 0;
    arg1->unknown_04 = 0;
    return temp_v0;
}

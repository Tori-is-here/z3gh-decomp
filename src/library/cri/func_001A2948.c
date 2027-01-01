#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

s32 func_001A1E88();
void func_001A2128(s32, s32);

void func_001A2948(Object *arg0, s32 arg1)
{
    s32 temp_s1;

    temp_s1 = arg0->unknown_04;
    if (func_001A1E88() != 0) {
        func_001A2128(temp_s1, arg1);
    }
}

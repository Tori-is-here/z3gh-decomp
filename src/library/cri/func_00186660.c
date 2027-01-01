#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

s32 func_0019AA08(s32);
s32 func_0018B740(const char *, ...);

extern const char D_0041D4A0[];

s32 func_00186660(Object *arg0)
{
    s32 result;
    s32 value = func_0019AA08(arg0->unknown_40);

    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    default:
        func_0018B740(D_0041D4A0, value);
        result = 0;
        break;
    }
    return result;
}

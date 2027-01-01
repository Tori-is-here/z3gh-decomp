#include "common.h"

typedef struct Object {
    u8 pad_00[0x8C];
    u32 unknown_8C;
} Object;

s32 func_0018B740(const char *, ...);

extern const char D_0041DDF8[];

s32 func_001890C0(Object *arg0)
{
    s32 result = 3;

    switch (arg0->unknown_8C) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        func_0018B740(D_0041DDF8);
        break;
    }
    return result;
}

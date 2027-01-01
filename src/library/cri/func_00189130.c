#include "common.h"

typedef struct Object {
    u8 pad_00[0x90];
    u32 unknown_90;
} Object;

s32 func_0018B740(const char *, ...);

extern const char D_0041DE20[];

s32 func_00189130(Object *arg0)
{
    s32 result = 1;

    switch (arg0->unknown_90) {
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
        func_0018B740(D_0041DE20);
        break;
    }
    return result;
}

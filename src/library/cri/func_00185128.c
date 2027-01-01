#include "common.h"

typedef struct Object {
    u8 pad_00[0x3C];
    u32 unknown_3C;
    u8 pad_40[4];
    s32 unknown_44;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_00185FB0(void);
s32 func_0018A100(void *);

extern const char D_0041D0E8[];

s32 func_00185128(void *arg0, Object *arg1)
{
    s32 result = 0;

    switch (arg1->unknown_3C) {
    case 1:
    case 2:
        result = 2;
        break;
    case 3:
        if (arg1->unknown_44 == 0)
            result = 2;
        break;
    case 0:
    default:
        func_0018B740(D_0041D0E8);
        break;
    }
    if (func_00185FB0() == 1) {
        if (func_0018A100(arg0) == 1)
            result = 2;
    }
    return result;
}

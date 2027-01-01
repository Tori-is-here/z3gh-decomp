#include "common.h"

typedef struct Range {
    s32 start;
    s32 size;
} Range;

typedef struct Interface Interface;
typedef struct Methods {
    u8 pad_00[0x1C];
    void (*unknown_1C)(Interface *, s32, Range *);
    void (*unknown_20)(Interface *, s32, Range *);
} Methods;

struct Interface {
    Methods *methods;
};

void func_001704D0(Range *, s32, Range *, Range *);

void func_0018CD28(Interface *arg0, s32 arg1, Range *arg2)
{
    Range rest;

    if (arg1 == 0)
        arg0->methods->unknown_1C(arg0, arg1, arg2);
    else {
        func_001704D0(arg2, arg1, arg2, &rest);
        arg0->methods->unknown_20(arg0, 1, arg2);
        arg0->methods->unknown_1C(arg0, 0, &rest);
    }
}

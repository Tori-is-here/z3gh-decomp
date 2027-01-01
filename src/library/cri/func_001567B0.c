#include "common.h"

typedef struct Interface Interface;
typedef struct Methods {
    u8 pad_00[0xC];
    s32 (*unknown_0C)(Interface *);
} Methods;

struct Interface {
    Methods *methods;
};

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x5];
    Interface *unknown_08;
    u8 pad_0C[0x18];
    s32 unknown_24;
    s32 unknown_28;
} Object;

extern s32 D_003B9150;

void func_001557F8(s32, s32);

void func_001567B0(Object *arg0)
{
    Interface *stream;

    if (arg0->unknown_08 == NULL)
        return;
    if (arg0->unknown_02 != 0)
        return;
    if (D_003B9150 == 1)
        func_001557F8(arg0->unknown_24, arg0->unknown_28);
    stream = arg0->unknown_08;
    arg0->unknown_08 = NULL;
    stream->methods->unknown_0C(stream);
}

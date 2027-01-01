#include "common.h"

typedef struct Hooks {
    u8 pad_00[0x1C];
    s32 (*unknown_1C)(s32);
} Hooks;

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x4];
    s32 unknown_14;
} Object;

s32 func_0018B430(void *);
Hooks *func_0018B410(void);

s32 func_0018AF90(Object *arg0)
{
    s32 result = 0;
    s32 handle;
    Hooks *hooks;

    if (func_0018B430(arg0) != 1)
        return 0;
    hooks = func_0018B410();
    handle = arg0->unknown_14;
    if (hooks != NULL && hooks->unknown_1C != NULL)
        result = hooks->unknown_1C(handle);
    return result;
}

#include "common.h"

typedef struct Hooks {
    u8 pad_00[0x20];
    s32 (*unknown_20)(s32, s32, s32);
} Hooks;

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x4];
    s32 unknown_14;
} Object;

s32 func_0018B430(void *);
Hooks *func_0018B410(void);

void func_0018AFF8(Object *arg0, s32 arg1, s32 arg2)
{
    Hooks *hooks;

    if (func_0018B430(arg0) != 1)
        return;
    hooks = func_0018B410();
    {
        s32 handle = arg0->unknown_14;
        if (hooks != NULL && hooks->unknown_20 != NULL)
            hooks->unknown_20(handle, arg1, arg2);
    }
}

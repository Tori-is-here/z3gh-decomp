#include "common.h"

typedef struct Hooks {
    u8 pad_00[0x18];
    s32 (*unknown_18)(s32);
} Hooks;

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x4];
    s32 unknown_14;
} Object;

s32 func_0018B430(void *);
Hooks *func_0018B410(void);

void func_0018AF38(Object *arg0)
{
    Hooks *hooks;

    if (func_0018B430(arg0) != 1)
        return;
    hooks = func_0018B410();
    {
        s32 handle = arg0->unknown_14;
        if (hooks != NULL && hooks->unknown_18 != NULL)
            hooks->unknown_18(handle);
    }
}

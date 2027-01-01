#include "common.h"

typedef struct Object {
    u8 pad_00[0x828];
    s32 unknown_828;
    s32 unknown_82C;
    u8 pad_830[0x18];
    u32 unknown_848;
    s32 unknown_84C;
} Object;

void func_00104938(Object *);
s64 func_001045A8(Object *);

u32 func_00104810(Object *arg0, s32 arg1)
{
    if (arg0->unknown_828 != 0 || arg0->unknown_84C < arg1) {
        func_00104938(arg0);
        *(volatile u32 *)0x10002000 = 0x40000000;
        arg0->unknown_828 = 0;
        arg0->unknown_82C = 0x40000000;
        arg0->unknown_848 = func_001045A8(arg0);
        arg0->unknown_84C = 0x20;
    }
    return arg0->unknown_848 >> (32 - arg1);
}

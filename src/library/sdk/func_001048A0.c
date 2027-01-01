#include "common.h"

typedef struct Object {
    u8 pad_00[0x828];
    s32 unknown_828;
    u32 unknown_82C;
    u8 pad_830[0x18];
    s32 unknown_848;
    s32 unknown_84C;
} Object;

void func_00104938(Object *);
s64 func_001045A8(Object *);

void func_001048A0(Object *arg0, u32 arg1)
{
    func_00104938(arg0);
    arg1 |= 0x40000000;
    *(volatile u32 *)0x10002000 = arg1;
    arg0->unknown_82C = arg1 & 0xF0000000;
    if (arg0->unknown_82C == 0x20000000 || arg0->unknown_82C == 0x30000000 || arg0->unknown_82C == 0x40000000)
        arg0->unknown_828 = 0;
    else
        arg0->unknown_828 = 1;
    arg0->unknown_848 = func_001045A8(arg0);
    arg0->unknown_84C = 32;
}

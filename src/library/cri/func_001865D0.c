#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019C830(s32, s32 *);

void func_001865D0(Object *arg0, void **arg1, s32 *arg2, s32 *arg3)
{
    s32 info[8];

    func_0019C830(arg0->unknown_40, info);
    *arg1 = (void *)info[0];
    *arg2 = info[1];
    *arg3 = info[5];
}

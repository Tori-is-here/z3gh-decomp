#include "common.h"

typedef struct Object {
    u8 pad_00[0x45];
    s8 unknown_45;
} Object;

s32 func_0015E008(s32, s32, s32, s32, s32);
void func_001574C8(void);

void func_0015E080(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    func_0015E008((s32)arg0, arg1, arg2, arg3, arg4);
    do {
        func_001574C8();
    } while (arg0->unknown_45 != 0);
}

#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

void func_0019F8D0(void *, u32);
s32 func_0019ABE0(s32, s32);

s32 func_0019AB78(Object *arg0, u32 arg1)
{
    if (!((u32)(arg0->unknown_4C - 3) < 2)) {
        return 0;
    }
    func_0019F8D0(arg0, arg1);
    return func_0019ABE0(arg0, arg1);
}

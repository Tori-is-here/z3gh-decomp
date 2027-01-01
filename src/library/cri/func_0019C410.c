#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
} Object;

s32 func_001A0748(s32, s32);

void func_0019C410(Object *arg0)
{
    arg0->unknown_48 = 0;
    arg0->unknown_4C = 0;
    func_001A0748(arg0, 4);
}

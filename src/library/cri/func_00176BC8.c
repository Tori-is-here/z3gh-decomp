#include "common.h"

typedef struct Words {
    s32 value[5];
} Words;

typedef struct Object {
    u8 pad_00[0x4];
    Words unknown_04;
} Object;

s32 func_0017C8D0(Object *);
s32 func_00176C48(s32, u32);

void func_00176BC8(Object *arg0, Words *arg1)
{
    if (func_0017C8D0(arg0) != 0) {
        func_00176C48(0, 0xFF030204);
        return;
    }
    *arg1 = arg0->unknown_04;
}

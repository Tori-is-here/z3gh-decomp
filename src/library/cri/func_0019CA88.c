#include "common.h"

typedef struct Object {
    u8 pad_00[0x964];
    s32 unknown_964;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_001A07E0(s32, s32, s32, s32, s32);

void func_0019CA88(Object *arg0, s32 arg1)
{
    if (func_00191F78(arg0) != 0) {
        func_00191D58(NULL, -0xFFFEC9);
        return;
    }
    arg0->unknown_964 = 0;
    func_001A07E0((s32)arg0, 6, 0xC, arg1, 0);
}

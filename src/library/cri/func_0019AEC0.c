#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_0019AF70(s32);

s32 func_0019AEC0(Object *arg0)
{
    if (func_00191F78(arg0) != 0) {
        return func_00191D58(NULL, -0xFFFEC8);
    }
    arg0->unknown_44 = 1;
    func_0019AF70((s32)arg0);
    return 0;
}

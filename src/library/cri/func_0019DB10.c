#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    void *unknown_31E8;
} Object;

typedef struct Object2 {
    u8 pad_00[0xDC0];
    s32 unknown_DC0;
} Object2;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
void func_0019DD18(void *);

s32 func_0019DB10(Object *arg0, s32 arg1)
{
    s32 var_v0;
    Object2 *temp_v1;

    var_v0 = func_00191F78(arg0);
    if (var_v0 != 0) {
        return func_00191D58(0, -0xFFFEA5);
    }
    temp_v1 = arg0->unknown_31E8;
    if (temp_v1 == 0) {
        return var_v0;
    }
    temp_v1->unknown_DC0 = arg1;
    func_0019DD18(arg0);
    return var_v0;
}

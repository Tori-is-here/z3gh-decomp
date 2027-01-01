#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_00186170(s32);
void func_0018B740(s32 *);
s32 func_0019AC08(s32);
extern s32 D_0041D460;

s32 func_00186550(Object *arg0)
{
    s32 var_v0;

    var_v0 = func_0019AC08(arg0->unknown_40);
    if (var_v0 != 0) {
        func_00186170(-0x137);
        func_0018B740(&D_0041D460);
        var_v0 = -0x137;
    }
    return var_v0;
}

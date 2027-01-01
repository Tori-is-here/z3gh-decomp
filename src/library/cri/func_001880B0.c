#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019E048(s32);

void func_001880B0(Object *arg0)
{
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != NULL) {
        var_v0 = arg0->unknown_40;
    }
    func_0019E048(var_v0);
}

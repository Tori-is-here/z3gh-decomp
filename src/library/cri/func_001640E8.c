#include "common.h"

typedef struct Object {
    void *unknown_00;
    s32 unknown_04;
} Object;

void func_001631A0(s32);

extern s32 D_00419C48;

s32 func_001640E8(Object *arg0)
{
    s32 (*temp_v0)(s32, s32, s32, s32);
    s32 var_v1;

    if (arg0 == 0) {
        func_001631A0((s32)&D_00419C48);
        return -1;
    }
    temp_v0 = (*(s32(**)(s32, s32, s32, s32))((u8 *)arg0->unknown_00 + 0x60));
    var_v1 = 0x7FFFFFFF;
    if (temp_v0 != 0) {
        var_v1 = temp_v0(arg0->unknown_04, 0x12C, 0, 0);
    }
    return var_v1;
}

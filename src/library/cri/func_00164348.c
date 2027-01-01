#include "common.h"

typedef struct Object {
    void *unknown_00;
    s32 unknown_04;
} Object;

void func_001631A0(s32);

extern s32 D_00419D40;
extern s32 D_00419D60;

s32 func_00164348(Object *arg0)
{
    s32 (*temp_v0)(s32);
    s32 var_s0;

    var_s0 = 0;
    if (arg0 == 0) {
        func_001631A0((s32)&D_00419D40);
        return 0;
    }
    temp_v0 = (*(s32(**)(s32))((u8 *)arg0->unknown_00 + 0x38));
    if (temp_v0 != 0) {
        var_s0 = temp_v0(arg0->unknown_04);
    } else {
        func_001631A0((s32)&D_00419D60);
    }
    return var_s0;
}

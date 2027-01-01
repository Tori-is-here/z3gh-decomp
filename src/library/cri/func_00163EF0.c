#include "common.h"

typedef struct Object {
    void *unknown_00;
    s32 unknown_04;
} Object;

void func_001631A0(s32);

extern s32 D_00419AD0;
extern s32 D_00419AF0;

s32 func_00163EF0(Object *arg0)
{
    s32 (*temp_v0)(s32);
    s32 var_s0;

    var_s0 = 3;
    if (arg0 == 0) {
        func_001631A0((s32)&D_00419AD0);
        return 3;
    }
    temp_v0 = (*(s32(**)(s32))((u8 *)arg0->unknown_00 + 0x2C));
    if (temp_v0 != 0) {
        var_s0 = temp_v0(arg0->unknown_04);
    } else {
        func_001631A0((s32)&D_00419AF0);
    }
    return var_s0;
}

#include "common.h"

typedef struct Object {
    void *unknown_00;
    s32 unknown_04;
} Object;

void func_001631A0(s32);

extern s32 D_004199B0;
extern s32 D_004199D0;

s32 func_00163C98(Object *arg0)
{
    s32 (*temp_v0)(s32);
    s32 var_s0;

    if (arg0 == 0) {
        func_001631A0((s32)&D_004199B0);
        return 0;
    }
    temp_v0 = (*(s32(**)(s32))((u8 *)arg0->unknown_00 + 0x1C));
    if (temp_v0 != 0) {
        var_s0 = temp_v0(arg0->unknown_04);
    } else {
        var_s0 = 0;
        func_001631A0((s32)&D_004199D0);
    }
    return var_s0;
}

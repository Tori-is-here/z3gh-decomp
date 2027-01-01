#include "common.h"

typedef struct Object {
    void *unknown_00;
    s32 unknown_04;
} Object;

void func_001631A0(s32);

extern s32 D_00419D00;
extern s32 D_00419D20;

void func_001642F0(Object *arg0)
{
    s32 (*temp_v0)(s32);

    if (arg0 == 0) {
        func_001631A0((s32)&D_00419D00);
        return;
    }
    temp_v0 = (*(s32(**)(s32))((u8 *)arg0->unknown_00 + 0x34));
    if (temp_v0 != 0) {
        temp_v0(arg0->unknown_04);
        return;
    }
    func_001631A0((s32)&D_00419D20);
}

#include "common.h"

typedef struct Object {
    void *unknown_00;
    s32 unknown_04;
} Object;

void func_001631A0(s32);
void func_00163A60(void *);

extern s32 D_00419978;
extern s32 D_00419998;

void func_00163C20(Object *arg0)
{
    s32 (*temp_v0)(s32);

    if (arg0 == 0) {
        func_001631A0((s32)&D_00419978);
        return;
    }
    temp_v0 = (*(s32(**)(s32))((u8 *)arg0->unknown_00 + 0x14));
    if (temp_v0 != 0) {
        temp_v0(arg0->unknown_04);
        func_00163A60(arg0);
        return;
    }
    func_001631A0((s32)&D_00419998);
}

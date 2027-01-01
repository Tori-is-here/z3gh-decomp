#include "common.h"

typedef struct Object {
    void *unknown_00;
    s32 unknown_04;
} Object;

void func_001631A0(s32);

extern s32 D_00419EB0;
extern s32 D_00419ED8;

s32 func_00164700(Object *arg0)
{
    s32 (*temp_v0)(s32);

    if (arg0 == 0) {
        func_001631A0((s32)&D_00419EB0);
    } else {
        temp_v0 = (*(s32(**)(s32))((u8 *)arg0->unknown_00 + 0x4C));
        if (temp_v0 != 0) {
            return temp_v0(arg0->unknown_04);
        }
        func_001631A0((s32)&D_00419ED8);
    }
    return 0;
}

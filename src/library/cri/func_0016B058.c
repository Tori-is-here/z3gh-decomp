#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x22];
    s32 unknown_24;
} Object;

s32 func_0016B640(s32, ...);
void func_0016B0C0(void *);

extern s32 D_0041B3C8;

void func_0016B058(Object *arg0)
{
    s8 var_v0;

    if (arg0 == 0) {
        func_0016B640((s32)&D_0041B3C8);
        return;
    }
    if (arg0->unknown_01 != 0) {
        func_0016B0C0(arg0);
    }
    if (arg0->unknown_24 > 0) {
        var_v0 = 2;
        arg0->unknown_01 = var_v0;
        return;
    }
    var_v0 = 1;
    arg0->unknown_01 = var_v0;
}

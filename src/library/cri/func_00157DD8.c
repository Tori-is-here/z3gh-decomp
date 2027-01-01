#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x92];
    void *unknown_94;
} Object;

void ADXERR_CallErrFunc1(s32);
void func_0016B018(void *);

extern s32 D_00418380;

void func_00157DD8(Object *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1((s32)&D_00418380);
        return;
    }
    if (arg0->unknown_01 == 0) {
        func_0016B018(arg0->unknown_94);
        return;
    }
}

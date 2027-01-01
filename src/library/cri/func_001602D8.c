#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x2];
    void *unknown_04;
} Object;

void ADXERR_CallErrFunc1(s8 *);
s32 func_0015B4B0(void *);

extern s8 D_00419018;

s32 func_001602D8(Object *arg0)
{
    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_00419018);
        return -1;
    }
    if (arg0->unknown_01 >= 2) {
        return func_0015B4B0(arg0->unknown_04);
    }
    return 0;
    return func_0015B4B0(arg0->unknown_04);
}

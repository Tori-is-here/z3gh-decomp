#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x2];
    u8 *unknown_04;
} Object;

void ADXERR_CallErrFunc1(s8 *);
s32 func_0015B2A8(u8 *);

extern s8 D_00418F88;

s32 ADXT_GetNumSmpl(Object *arg0)
{
    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_00418F88);
        return -1;
    }
    if (arg0->unknown_01 >= 2) {
        return func_0015B2A8(arg0->unknown_04);
    }
    return 0;
    return func_0015B2A8(arg0->unknown_04);
}

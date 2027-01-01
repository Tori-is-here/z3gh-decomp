#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
} Object;

void ADXERR_CallErrFunc1(s32 *);
extern s32 D_00418F38;

s8 ADXT_GetStat(Object *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(&D_00418F38);
        return -1;
    }
    return arg0->unknown_01;
}

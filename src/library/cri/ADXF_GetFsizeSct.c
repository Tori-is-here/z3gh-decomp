#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    void *unknown_04;
    u8 pad_08[0x4];
    s32 unknown_0C;
} Object;

void ADXERR_CallErrFunc1(const char *);
void func_0015EB00(void *);
s8 func_0015E150(void *);
s32 func_0015E958(void *);

extern const char D_004180A8[];

s32 ADXF_GetFsizeSct(Object *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_004180A8);
        return -3;
    }
    if (arg0->unknown_0C >= 0xFFFFF) {
        func_0015EB00(arg0->unknown_04);
        if (func_0015E150(arg0->unknown_04) == 4)
            return -5;
    }
    arg0->unknown_0C = func_0015E958(arg0->unknown_04);
    return arg0->unknown_0C;
}

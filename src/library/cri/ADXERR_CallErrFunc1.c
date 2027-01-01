#include "common.h"

char *strncpy_00128990(char *, const char *, u32);
s32 func_001714F0(s32, ...);

extern s32 (*D_003B8800)(s32, s8 *);
extern s32 D_003B8804;
extern s8 D_003B8808;

void ADXERR_CallErrFunc1(s8 *arg0)
{
    strncpy_00128990(&D_003B8808, arg0, 0xFFU);
    if (D_003B8800 != NULL) {
        D_003B8800(D_003B8804, &D_003B8808);
    }
    func_001714F0((s32)&D_003B8808);
}

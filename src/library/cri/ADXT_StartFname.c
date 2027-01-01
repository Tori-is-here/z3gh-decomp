#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0xA9];
    s8 unknown_AC;
    u8 pad_AD[0x3];
    s8 *unknown_B0;
    s8 *unknown_B4;
    s32 unknown_B8;
    s32 unknown_BC;
    s32 unknown_C0;
} Object;

void ADXERR_CallErrFunc1(s8 *);
void adxt_stop(void *);
char *strcpy_001283D8(char *, const char *);
void func_00160FF0(u8 *, s8);

extern s8 D_004195F0;

void ADXT_StartFname(Object *arg0, s8 *arg1)
{
    if ((arg0 == 0) || (arg1 == 0)) {
        ADXERR_CallErrFunc1(&D_004195F0);
        return;
    }
    adxt_stop(arg0);
    strcpy_001283D8(arg0->unknown_B0, arg1);
    arg0->unknown_B4 = (s8 *)arg0->unknown_B0;
    arg0->unknown_C0 = 0xFFFFF;
    arg0->unknown_B8 = 0;
    arg0->unknown_BC = 0;
    arg0->unknown_01 = 1;
    arg0->unknown_AC = 1;
    arg0->unknown_02 = 0;
    func_00160FF0(arg0, 0);
}

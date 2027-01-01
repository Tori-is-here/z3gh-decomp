#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
} Object;

void ADXERR_CallErrFunc1(s32);
void adxt_stop(void *);
void func_00153988(void);
void func_0015F888(void *, s32);
void func_00160FF0(u8 *, s8);
void func_001539A0(void);

extern s32 D_00418EE8;

void ADXT_StartSj(Object *arg0, s32 arg1)
{
    if ((arg0 == NULL) || (arg1 == 0)) {
        ADXERR_CallErrFunc1((s32)&D_00418EE8);
        return;
    }
    adxt_stop(arg0);
    func_00153988();
    func_0015F888(arg0, arg1);
    arg0->unknown_02 = 3;
    func_00160FF0(arg0, 1);
    func_001539A0();
}

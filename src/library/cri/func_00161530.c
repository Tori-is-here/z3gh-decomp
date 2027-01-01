#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
} Object;

void ADXERR_CallErrFunc1(s32);
void adxt_stop(void *);
void func_00153988(void);
void *func_0016F060(s32, s32);
void func_001539A0(void);
void func_0015F888(void *, s32);
void func_00160FF0(u8 *, s8);

extern s32 D_00419620;
extern s32 D_00419650;

void func_00161530(Object *arg0, s32 arg1, s32 arg2)
{
    void *temp_v0;

    if ((arg0 == NULL) || (arg1 == 0) || (arg2 < 0)) {
        ADXERR_CallErrFunc1((s32)&D_00419620);
        return;
    }
    adxt_stop(arg0);
    func_00153988();
    temp_v0 = func_0016F060(arg1, arg2);
    if (temp_v0 == NULL) {
        func_001539A0();
        ADXERR_CallErrFunc1((s32)&D_00419650);
        return;
    }
    func_0015F888(arg0, (s32)temp_v0);
    arg0->unknown_02 = 2;
    func_00160FF0(arg0, 0);
    func_001539A0();
}

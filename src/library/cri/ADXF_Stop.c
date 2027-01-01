#include "common.h"

s32 func_001559C8(s32, s32, s32, s32, s32);
void ADXERR_CallErrFunc1(s8 *);
void func_0015E2B8(void *);
void func_00153988(void);
s32 func_0015E178(void *);
void func_001567B0(void *);
void func_001539A0(void);

extern s8 D_00417F80;
extern s8 D_00417FA8;

s32 ADXF_Stop(s32 arg0)
{
    s8 temp_v1;
    void *temp_a0;

    func_001559C8(5, 0, arg0, -1, -1);
    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_00417F80);
        return -3;
    }
    temp_v1 = (*(s8 *)((u8 *)arg0 + 1));
    if (temp_v1 == 1) {
        return (*(s32 *)((u8 *)arg0 + 0x14));
    }
    if (temp_v1 == 3) {
        (*(s8 *)((u8 *)arg0 + 1)) = 1;
        return (*(s32 *)((u8 *)arg0 + 0x14));
    } else {
        temp_a0 = (*(void **)((u8 *)arg0 + 4));
    }
    if (temp_a0 == NULL) {
        ADXERR_CallErrFunc1(&D_00417FA8);
        return -1;
    }
    func_0015E2B8(temp_a0);
    func_00153988();
    (*(s32 *)((u8 *)arg0 + 0x20)) =
        (s32)(func_0015E178((*(void **)((u8 *)arg0 + 4))) - (*(s32 *)((u8 *)arg0 + 0x14)));
    func_001567B0((void *)arg0);
    (*(s8 *)((u8 *)arg0 + 1)) = 1;
    func_001539A0();
    func_001559C8(5, 1, arg0, -1, -1);
    return (*(s32 *)((u8 *)arg0 + 0x14));
}

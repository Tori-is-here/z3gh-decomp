#include "common.h"

typedef struct Object {
    u8 pad_00[0x94];
    void *unknown_94;
} Object;

void ADXERR_CallErrFunc1(s32);
void func_0016B0C0(void *, s32, s32, s32, s32, s32, s32, s32);
void func_00157B08(void *, s32);
void func_0016B5B0(void *, s8);
void ADXT_StartSeamless(u8 *);

extern s32 D_00418320;

void func_00157D10(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    void *temp_s0;

    if (arg0 != NULL) {
        if (arg1 == 0) {
        } else {
            temp_s0 = arg0->unknown_94;
            goto block_6;
        }
    }
    ADXERR_CallErrFunc1((s32)&D_00418320);
    return;
block_6:
    func_0016B0C0(temp_s0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    func_00157B08(arg0, arg1);
    func_0016B5B0(temp_s0, 1);
    ADXT_StartSeamless(arg0);
}

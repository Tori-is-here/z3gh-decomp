#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    u8 *unknown_40;
} Object;

s32 func_0019C4F0(u8 *);
s32 func_00191E08(s32, s32, s32);
s32 func_00186288(s32, s32);
s32 func_00186170(s32);
s32 func_0018B740(s32, ...);
s32 func_00183C20(void *);

extern s32 D_0041CCF8;
extern s32 D_0041CD30;

s32 func_00183F28(Object *arg0)
{
    s32 *var_a0;
    u8 *temp_s0;

    temp_s0 = arg0->unknown_40;
    if (func_0019C4F0(temp_s0) != 0) {
        var_a0 = &D_0041CCF8;
        func_0018B740(var_a0);
        return -1;
    }
    if (func_00191E08(temp_s0, func_00186288, arg0) != 0) {
        func_00186170(-0x12F);
        var_a0 = &D_0041CD30;
        func_0018B740(var_a0);
        return -1;
    }
    func_00183C20(arg0);
    return 0;
}

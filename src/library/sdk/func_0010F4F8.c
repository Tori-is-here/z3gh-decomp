#include "common.h"

s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
s32 func_0010F2F0(void);
void func_0010EFF0(void);
s32 func_0010E948(void);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

extern s32 D_003A30BC;
extern s32 D_0042B0C0[];
extern u8 D_0042C7C0[];
extern s32 D_0042BD00[];

s32 func_0010F4F8(s32 arg0)
{
    s32 value;
    s32 *result;

    _sceFsWaitS(0xFD);
    if (D_003A30BC == 0)
        func_0010F0E8();
    if (func_0010F2F0() != 0) {
        func_0010EFF0();
        return 0xFFFEFFFC;
    }
    if (func_0010E948() != 0) {
        func_0010EFF0();
        return -16;
    }
    D_0042B0C0[0] = arg0;
    if (func_0010EA50(D_0042C7C0, 0xFD, 0, D_0042B0C0, 8, D_0042BD00, 4, 0, 0, 0) < 0) {
        func_0010EFF0();
        return -11;
    }
    result = (s32 *)((u32)D_0042BD00 | 0x20000000);
    value = *result;
    func_0010EFF0();
    return value;
}

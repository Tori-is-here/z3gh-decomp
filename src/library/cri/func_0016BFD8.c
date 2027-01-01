#include "common.h"

void func_0016BC30(s32, s32);
void func_0016BBE8(void);
void func_0016BC00(void);

extern s32 D_0041B648;

s32 func_0016BFD8(s32 arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;
    s32 temp_v0_2;

    if (arg0 == 0) {
        func_0016BC30(arg0, (s32)&D_0041B648);
        return 0;
    }
    func_0016BBE8();
    if (arg2 == 0) {
        (*(s32 *)((u8 *)arg0 + 0x10)) = arg1;
    } else {
        if (arg2 == 2) {
            (*(s32 *)((u8 *)arg0 + 0x10)) = (s32)((*(s32 *)((u8 *)arg0 + 0xC)) + arg1);
            goto block_9;
        }
        if (arg2 != 1) {
            goto block_9;
        }
        (*(s32 *)((u8 *)arg0 + 0x10)) = (s32)((*(s32 *)((u8 *)arg0 + 0x10)) + arg1);
        goto block_9;
    }
block_9:
    temp_v0 = (*(s32 *)((u8 *)arg0 + 0x10));
    temp_v0_2 = (temp_v0 >= (*(s32 *)((u8 *)arg0 + 0xC))) ? (*(s32 *)((u8 *)arg0 + 0xC)) : temp_v0;
    (*(s32 *)((u8 *)arg0 + 0x10)) = (s32)((temp_v0_2 < 0) ? 0 : temp_v0_2);
    func_0016BC00();
    return (*(s32 *)((u8 *)arg0 + 0x10));
}

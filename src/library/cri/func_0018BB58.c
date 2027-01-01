#include "common.h"

s32 func_0018C898(s32);
s32 func_0018C7B8(u32, u32, u32, u32, u32);
s32 func_0018C830(s32);
s32 func_00186170(s32);
s32 func_0018B740(s32, ...);
s32 func_00183158(void *);

extern s32 D_0041E780;

s32 func_0018BB58(void *arg0)
{
    void **temp_a0;

    if (func_0018C898((*(s32 *)((u8 *)arg0 + 0x44))) == 2) {
        return -1;
    } else {
        temp_a0 = (*(void ***)((u8 *)arg0 + 0x1D0));
    }
    if (temp_a0 != 0) {
        (*(s32(**)(void **))((u8 *)*temp_a0 + 0x14))(temp_a0);
    }
    func_0018C7B8((*(s32 *)((u8 *)arg0 + 0x44)), (*(u32 *)((u8 *)arg0 + 0x1B8)),
                  (*(u32 *)((u8 *)arg0 + 0x1C4)), (*(u32 *)((u8 *)arg0 + 0x1C8)),
                  (*(u32 *)((u8 *)arg0 + 0x1CC)));
    if (func_0018C830((*(s32 *)((u8 *)arg0 + 0x44))) == -1) {
        (*(s32 *)((u8 *)arg0 + 8)) = 4;
        func_00186170(-0x66);
        func_0018B740((s32)&D_0041E780, (*(u32 *)((u8 *)arg0 + 0x1B8)));
        (*(s32 *)((u8 *)arg0 + 0x1C0)) = 0;
        return -1;
    }
    func_00183158(arg0);
    return 1;
}

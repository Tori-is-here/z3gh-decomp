#include "common.h"

extern s32 D_003BC4E0;
extern volatile s32 D_003BC538;
extern s32 D_003BC4B0;
extern s32 D_003C3DD0;
extern s32 D_003C3DD4;

s32 GetThreadId(void);
s32 ChangeThreadPriority(s32, s32);
s32 func_001585F0(s32);

void func_00157E18(void)
{
    if (D_003BC4E0 == 0) {
        s32 thread = GetThreadId();
        D_003C3DD0 = ChangeThreadPriority(thread, D_003BC4B0);
        D_003C3DD4 = thread;
        func_001585F0(D_003BC538);
        D_003BC538;
    }
    D_003BC4E0++;
}

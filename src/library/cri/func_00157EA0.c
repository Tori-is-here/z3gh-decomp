#include "common.h"

extern s32 D_003BC4E0;
extern volatile s32 D_003BC538;
extern s32 D_003C3DD0;

s32 func_00158658(s32);
s32 GetThreadId(void);
s32 ChangeThreadPriority(s32, s32);

void func_00157EA0(void)
{
    if (--D_003BC4E0 == 0) {
        if (func_00158658(D_003BC538) == D_003BC538) {
        }
        ChangeThreadPriority(GetThreadId(), D_003C3DD0);
    }
    if (D_003BC4E0 < 0)
        D_003BC4E0 = 0;
}

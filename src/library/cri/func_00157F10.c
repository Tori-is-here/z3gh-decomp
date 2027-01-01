#include "common.h"

extern volatile s32 D_003BC4E4;
extern s32 D_003BC4B0;
extern const char D_004183E0[];

s32 ChangeThreadPriority(s32, s32);
void func_00158588(s32);
s32 func_001585F0(s32);
void func_00171598(const char *);
void func_00158658(s32);

/* Declared with a result, but the original code never sets one. */
s32 func_00157F10(s32 arg0, s32 arg1)
{
    s32 i;

    if (arg0 != 0) {
        D_003BC4E4 = 1;
        ChangeThreadPriority(arg0, D_003BC4B0);
        for (i = 0; i < 200000000; i++) {
            func_00158588(arg0);
            func_001585F0(arg0);
            if (D_003BC4E4 == 0)
                break;
        }
        if (i == 200000000)
            func_00171598(D_004183E0);
        ChangeThreadPriority(arg0, arg1);
        func_00158658(arg0);
    }
}

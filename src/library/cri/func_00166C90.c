#include "common.h"

typedef void (*Handler)(s32, s32 *, u32);

extern Handler D_003C9050[];
extern s32 D_003C9150[];

s32 func_00166F50(s32, s32, s32, s32);
void func_001670E8(s32);

s32 *func_00166C90(u32 arg0, s32 *arg1, u32 arg2)
{
    switch (arg0) {
    case 0:
    case 1:
        break;
    case 2:
        arg1[0] = func_00166F50(arg1[0], arg1[1], arg1[2], arg1[3]);
        break;
    case 3:
        func_001670E8(arg1[0]);
        break;
    default:
        if (arg0 - 0x400 < 64 && D_003C9050[arg0 - 0x400] != NULL)
            D_003C9050[arg0 - 0x400](D_003C9150[arg0 - 0x400], arg1, arg2 >> 2);
        break;
    }
    return arg1;
}

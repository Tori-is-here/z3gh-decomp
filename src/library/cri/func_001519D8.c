#include "common.h"

s32 func_001517E0(void);
s32 func_00151820(s32, s32, s32, s32, s32);

extern s32 D_003B7884;
extern s32 D_00417A50;

s32 func_001519D8(s32 arg0, s32 arg1, s32 arg2)
{
    if (D_003B7884 == 0) {
        func_001517E0();
    }
    func_00151820((s32)&D_00417A50, 6, arg0, arg1, arg2);
    return 0;
}

#include "common.h"

s32 ADXT_Create(s32, s32, s32);
void func_0016CD68(void *, s32, s32);

s32 func_0015F568(s32 arg0, s32 arg1)
{
    s32 temp_v0;

    temp_v0 = ADXT_Create(2, arg0 + 0x400, arg1 - 0x400);
    if (temp_v0 == 0) {
        return temp_v0;
    }
    func_0016CD68(temp_v0, arg0, 0x400);
    return temp_v0;
}

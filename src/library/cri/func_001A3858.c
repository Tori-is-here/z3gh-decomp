#include "common.h"

s32 func_00175E60(s32, s32, s32, s32);

void func_001A3858(void *arg0, s32 arg1, s32 arg2)
{
    void *temp_v0;

    temp_v0 = arg0 + 8;
    func_00175E60((*(s32 *)((u8 *)arg0 + 8)), (*(s32 *)((u8 *)temp_v0 + 4)), (*(s32 *)((u8 *)temp_v0 + 8)),
                  arg2);
    (*(s32 *)((u8 *)arg0 + 4)) = 0;
}

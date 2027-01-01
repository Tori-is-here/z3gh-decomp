#include "common.h"

s32 *func_00185CF8(void);

void func_0018C038(void)
{
    s32 argument;
    s32 (*temp_v1)(s32);
    s32 *temp_v0;

    temp_v0 = func_00185CF8();
    temp_v1 = (*(s32(**)(s32))((u8 *)temp_v0 + 0x48));
    argument = (*(s32 *)((u8 *)temp_v0 + 0x4C));
    if (temp_v1 != 0) {
        temp_v1(argument);
    }
}

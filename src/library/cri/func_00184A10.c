#include "common.h"

s32 *func_00185CF8(void);

void func_00184A10(s32 arg0)
{
    s32 *temp_v0;

    temp_v0 = func_00185CF8();
    (*(s32(**)(s32, s32))((u8 *)temp_v0 + 0x28))((*(s32 *)((u8 *)temp_v0 + 0x30)), arg0);
}

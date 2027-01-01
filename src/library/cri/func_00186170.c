#include "common.h"

s32 *func_00185CF8(void);

s32 func_00186170(s32 arg0)
{
    (*(s32 *)((u8 *)func_00185CF8() + 0x68)) = arg0;
    return arg0;
}

#include "common.h"

s64 func_00115478(void);

s64 func_00115B20(u32 arg0)
{
    s32 temp_s1;
    s64 var_s0;

    temp_s1 = (arg0 >> 0xA) << 6;
    if ((s32)arg0 < 0) {
        return -1;
    }
    if ((arg0 & 0x3FF) != (*(s32 *)((u8 *)temp_s1 + 8))) {
        return -1;
    }
    var_s0 = (*(s64 *)((u8 *)temp_s1 + 0x18));
    if ((*(s32 *)((u8 *)temp_s1 + 0xC)) & 1) {
        var_s0 += func_00115478() - (*(s64 *)((u8 *)temp_s1 + 0x10));
    }
    return var_s0;
}

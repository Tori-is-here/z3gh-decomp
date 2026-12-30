#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
M2C_UNK memset_00125858();

void func_002F2A70(u8 *arg0, s64 arg1, s64 arg2, u8 *arg3)
{
    unsigned int new_var;
    if (*((s16 *)arg0) != 0 && *(((s8 *)arg0) + 2) == arg1 << 0x30 >> 0x30 &&
        *(((s8 *)arg0) + 3) == arg2 << 0x30 >> 0x30 && *((s64 *)(arg0 + 0x10)) == *((s64 *)(arg3 + 0x30)) &&
        *((s64 *)(arg0 + 0x18)) == *((s64 *)(arg3 + 0x38)) &&
        *((s64 *)(arg0 + 0x20)) == *((s64 *)(arg3 + 0x40)) &&
        *((s64 *)(arg0 + 0x28)) == *((s64 *)(arg3 + 0x48)) &&
        *((s32 *)(arg0 + 0x30)) == *((s32 *)(arg3 + 0x50))) {
        return;
    }
    *((s16 *)arg0) = 1;
    *(arg0 + 2) = arg1;
    *(arg0 + 3) = arg2;
    *((s128 *)(arg0 + 0x10)) = *((s128 *)(arg3 + 0x30));
    *((s128 *)(arg0 + 0x20)) = *((s128 *)(arg3 + 0x40));
    *((s32 *)(arg0 + 0x30)) = *((s32 *)(arg3 + 0x50));
    *((s64 *)(arg0 + 0x38)) = *((s64 *)(arg0 + 0x38)) | *((s64 *)(arg3 + 0x90));
    *((u16 *)(arg0 + 0x40)) = (new_var = *((u16 *)(arg3 + 0xA4))) | *((u16 *)(arg0 + 0x40));
    *((s16 *)(arg0 + 0x42)) = 0;
    memcpy_001256A0(arg0 + 0x42, arg3 + 0x8E0, 0x216);
    memset_00125858(arg0 + 0x258, 0, 0x1C8);
    memcpy_001256A0(arg0 + 0x446, arg3 + 0xD45D, 0x260);
}

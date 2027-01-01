#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    u8 pad_4C[0x1D3C];
    s32 unknown_1D88;
} Object;

s32 func_0018FD50(u8 *, s32, s32);
s32 func_0019FB30(s32, void *);

s32 func_001A1B48(Object *arg0, void **arg1)
{
    s32 temp_v0;
    s32 var_v0;

    if ((u32)(arg0->unknown_48 - 3) >= 2U) {
        *arg1 = NULL;
        goto block_6;
    }
    var_v0 = func_0018FD50(arg0, arg0->unknown_1D88, (s32)arg1);
    if (var_v0 == 0) {
        temp_v0 = func_0019FB30((s32)arg0, *arg1);
        if (temp_v0 == 0) {
            *arg1 = NULL;
            return temp_v0;
        }
    block_6:
        var_v0 = 0;
        /* Duplicate return node #7. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}

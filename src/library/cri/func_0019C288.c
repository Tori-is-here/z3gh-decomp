#include "common.h"

s32 func_0019E0E8(s32, s32);

void func_0019C288(void *arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;
    s32 var_s0;
    s32 var_s2;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = arg2;
    var_s0 = var_s1 + 0x94C;
    (*(s32 *)((u8 *)var_s1 + 0x94C)) = (s32)((*(s32 *)((u8 *)var_s1 + 0x94C)) + arg1);
    temp_v0 = func_0019E0E8((s32)arg0, 0x24);
    if (temp_v0 != 0) {
        ((s32(*)(void *, s32, s32))temp_v0)(var_s1, var_s2, var_s0);
    }
}

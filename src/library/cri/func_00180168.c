#include "common.h"

s32 func_001828E0(void *);
s32 func_00180030(s32, s32);
void *func_0017F308(u32, s32, s32);

void func_00180168(void *arg0, void *arg1, s32 *arg2)
{
    s32 *var_s3;
    s32 var_a1;
    s32 var_s1;
    void *temp_v0;
    void *var_s0;
    void *var_s2;

    var_s0 = arg1;
    var_s2 = arg0;
    var_s3 = arg2;
    if (func_001828E0(arg0) != 0) {
        func_00180030(0, -0xFCFDF6);
        return;
    }
    var_s1 = (*(s32 *)((u8 *)var_s0 + 4));
    var_s0 = (*(void **)((u8 *)var_s0 + 0));
    temp_v0 = func_0017F308((u32)var_s0, var_s1, 0xCC);
    var_s0 = temp_v0 - var_s0;
    var_a1 = -0xFCFCFB;
    if (temp_v0 == NULL) {
        *var_s3 = var_s1;
    } else {
        *var_s3 = (s32)var_s0;
        var_a1 = 0;
    }
    func_00180030((s32)var_s2, var_a1);
}

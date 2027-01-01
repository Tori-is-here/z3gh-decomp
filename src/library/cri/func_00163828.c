#include "common.h"

void func_00163BB8(s8 *);
void func_00164F88(s32, s32);
s32 func_00163500(s8 *);
char *strcpy_001283D8(char *, const char *);

s32 func_00163828(s8 *arg0, s32 arg1, s8 *arg2)
{
    s32 var_s0;
    s32 var_v0;

    if (*arg0 == 0) {
        func_00163BB8(arg0);
        var_v0 = 0;
        if (*arg0 == 0) {
            return var_v0;
        }
    }
    func_00164F88(arg0, arg1);
    var_s0 = func_00163500(arg0);
    if (var_s0 == 0) {
        func_00163BB8(arg0);
        var_v0 = func_00163500(arg0);
        var_s0 = var_v0;
        if (var_s0 == 0) {
            return var_v0;
        }
        strcpy_001283D8((s8 *)arg1, arg2);
    }
    return var_s0;
}

#include "common.h"

s32 *func_001A1BE8(void);
void func_001A1E28(s32, void *);
void func_001A1DE8(void *, s32, s32);

extern s32 *D_0044AA50;
extern s32 D_0044AA58;
extern s32 D_0044AA64;

void func_001A1C08(s32 arg0, void *arg1)
{
    s32 **var_s0;
    s32 var_s2;
    void *var_s1;

    var_s1 = arg1;
    var_s2 = arg0;
    if (D_0044AA64 <= 0) {
        D_0044AA64 += 1;
        var_s0 = &D_0044AA50;
        var_s0 = &D_0044AA50;
        D_0044AA50 = func_001A1BE8();
        func_001A1E28(var_s2, var_s1);
        func_001A1DE8(&D_0044AA58, var_s2, (s32)var_s1);
    }
}

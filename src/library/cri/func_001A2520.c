#include "common.h"

s8 *strstr(s8 *, s8 *);
s8 *func_001A2580(s8 *, s32 *);

extern s8 D_0041F138;

s8 *func_001A2520(s8 *arg0, s32 *arg1, s32 *arg2)
{
    s8 *var_v0;

    var_v0 = strstr(arg0, &D_0041F138);
    if (var_v0 != 0) {
        func_001A2580(func_001A2580(var_v0 + 4, arg1) + 1, arg2);
        return (s8 *)1;
    }
    return var_v0;
}

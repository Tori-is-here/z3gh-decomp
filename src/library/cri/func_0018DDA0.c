#include "common.h"

extern s32 D_003DE8C0;

s32 ADXT_GetStat(void *);
void func_0015FEA0(void *, s32 *, s32 *);
s64 func_001A62F0(void);
s64 func_001A6460(void);
void func_001A0AB0(void *, s64 *, s64 *, s64 *);

void func_0018DDA0(void *arg0, void *arg1, s32 *arg2, s32 *arg3)
{
    s64 first[2];
    s64 second[2];
    s64 result[2];
    s32 time;
    s32 rate;
    D_003DE8C0 = ADXT_GetStat(arg1);

    func_0015FEA0(arg1, &time, &rate);
    first[0] = time;
    first[1] = rate;
    second[0] = func_001A62F0();
    second[1] = func_001A6460();
    func_001A0AB0(arg0, first, second, result);
    *arg2 = result[0];
    *arg3 = result[1];
}

#include "common.h"

void func_0015FEA0(void *, s32 *, s32 *);

s32 func_00160198(void *arg0)
{
    s32 part;
    s32 whole;

    func_0015FEA0(arg0, &part, &whole);
    return (f32)part / (f32)whole * 100.0f;
}

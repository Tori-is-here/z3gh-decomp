#include "m2c_prelude.h"

extern void func_002D5990(s32, s32);
extern void func_002D5950(s32);
void func_00229E20(s32 *arguments)
{
    if (arguments[1] != 0)
        func_002D5990(arguments[0], arguments[1]);
    else
        func_002D5950(arguments[0]);
}

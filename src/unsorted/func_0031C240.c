#include "m2c_prelude.h"

s32 func_0031C240(u8 *task)
{
    u8 value;
    if (task == 0)
        return 0;
    return (*(u8 **)(task + 0x30))[0xF];
}

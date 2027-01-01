#include "common.h"

s32 func_0010A6C0();
s32 func_0010A6D0();
s32 func_00113DB8();

s32 func_00113D78(void)
{
    if (func_0010A6C0() == 0x02000000) {
        return func_00113DB8();
    }
    return func_0010A6D0();
}

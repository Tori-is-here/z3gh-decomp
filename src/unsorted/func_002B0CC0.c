#include "m2c_prelude.h"

extern void begin_fade_increment_with_callbacks(s32, s32, s32);
s32 func_002B0CC0(void)
{
    begin_fade_increment_with_callbacks(10, 0, 0);
    return 1;
}

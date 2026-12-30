#include "m2c_prelude.h"

M2C_UNK begin_fade_increment_with_callbacks();
extern void func_002A8BE0();

s32 func_002A8C40(void)
{
    begin_fade_increment_with_callbacks(-0x1, &func_002A8BE0, 0);
    return 0;
}

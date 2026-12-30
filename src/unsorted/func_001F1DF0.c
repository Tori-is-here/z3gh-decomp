#include "m2c_prelude.h"
#include "mode_exit.h"
void func_001F1DF0(void)
{
    if (leave_mode_if_requested())
        return;
}

#include "common.h"

s32 func_00155B90(s32);
s32 func_00155FE8(s32);
void forward_dispatch_registered_callback_group_5(void);
void func_00155A78(void);

s32 func_00155B10(s32 arg0)
{
    s32 result = func_00155B90(arg0);
    s32 state;

    if (result < 0)
        return result;
    while (1) {
        state = func_00155FE8(arg0);
        if (state == 3) {
            result = 0;
            break;
        }
        if (state == 4) {
            result = -1;
            break;
        }
        forward_dispatch_registered_callback_group_5();
        func_00155A78();
    }
    return result;
}

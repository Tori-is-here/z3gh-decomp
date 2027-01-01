#include "common.h"

s32 func_0017F170(const s8 *);

const s8 *func_0017F208(const s8 *arg0, s32 arg1, s32 arg2)
{
    u32 state = 0;
    const s8 *start = arg0 - arg1;

    while (start < arg0) {
        s8 value = *--arg0;
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (value == 1)
                state = 2;
            break;
        case 2:
            if (value == 0)
                state = 3;
            else if (value != 1)
                state = 1;
            break;
        case 3:
            if (value == 0) {
                if (arg2 & func_0017F170(arg0))
                    return arg0;
                state = 0;
            } else {
                state = value != 1 ? 1 : 2;
            }
            break;
        }
    }
    return 0;
}

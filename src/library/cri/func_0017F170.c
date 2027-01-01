#include "common.h"

s32 func_0017F170(const s8 *arg0)
{
    s32 result;
    s32 code;
    code = (u8)arg0[0];
    code <<= 8;
    code |= (u8)arg0[1];
    code <<= 8;
    code |= (u8)arg0[2];
    code <<= 8;
    code |= (u8)arg0[3];
    if (code == 0x100)
        result = 4;
    else if (code == 0x101)
        result = 3;
    else if (code >= 0x102 && code <= 0x1AF)
        result = 1;
    else if (code == 0x1B2)
        result = 32;
    else if (code == 0x1B3)
        result = 64;
    else if (code == 0x1B5)
        result = 16;
    else if (code == 0x1B7)
        result = 128;
    else if (code == 0x1B8)
        result = 8;
    else
        result = 0;
    return result;
}

const s8 *func_0017F308(const s8 *arg0, s32 arg1, s32 arg2)
{
    u32 state = 0;
    const s8 *end = arg0 + arg1;
    while (arg0 < end) {
        s8 value = *arg0++;
        switch (state) {
        case 0:
            if (value == 0)
                state = 1;
            break;
        case 1:
            state = value != 0 ? 0 : 2;
            break;
        case 2:
            if (value == 1)
                state = 3;
            else if (value != 0)
                state = 0;
            break;
        case 3:
            if (arg2 & func_0017F170(arg0 - 4))
                return arg0 - 4;
            state = 0;
            break;
        }
    }
    return 0;
}

const s8 *func_0017F410(s8 *arg0, const s8 *arg1, s32 arg2, s32 arg3)
{
    u32 state = 0;
    const s8 *end = arg1 + arg2;
    while (arg1 < end) {
        s8 value = *arg1++;
        *arg0++ = value;
        switch (state) {
        case 0:
            if (value == 0)
                state = 1;
            break;
        case 1:
            state = value != 0 ? 0 : 2;
            break;
        case 2:
            if (value == 1)
                state = 3;
            else if (value != 0)
                state = 0;
            break;
        case 3:
            if (arg3 & func_0017F170(arg1 - 4))
                return arg1;
            state = 0;
            break;
        }
    }
    return arg1;
}

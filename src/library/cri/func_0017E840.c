#include "common.h"

s32 func_0017E840(const u8 *arg0)
{
    u8 code;
    s32 result;

    if (arg0[0] == 0 && arg0[1] == 0 && arg0[2] == 1) {
        code = arg0[3];
        switch (code) {
        case 185:
            return 0x80000;
        case 186:
            return 0x10000;
        case 187:
            return 0x20000;
        default:
            if (code >= 188)
                return 0x40000;
        }
    }
    return 0;
}

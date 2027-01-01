#include "common.h"

s32 func_001A1ED0(s32 *arg0)
{
    switch (*arg0) {
    case -1:
    case 0:
    case 1:
        return 0;
    default:
        return 1;
    }
}

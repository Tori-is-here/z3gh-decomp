#include "common.h"

typedef s32 (*Handler)(s32, s32, s32, s32);

s32 func_001A0160(Handler **arg0, s32 arg1)
{
    s32 i;
    s32 result = 0;

    for (i = 0; i < 15; i++) {
        Handler *handlers = arg0[i];
        if (handlers == NULL)
            break;
        result = handlers[arg1](0, 0, 0, 0);
        if (result != 0)
            break;
    }
    return result;
}

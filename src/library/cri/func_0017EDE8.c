#include "common.h"

typedef struct Object {
    s32 (*function)(s32);
    s32 argument;
    s32 error;
} Object;

s32 func_0017EDE8(Object *arg0, s32 arg1)
{
    s32 result = (s32)arg1;

    arg0->error = (s32)result;
    if (result != 0) {
        result = (s32)arg0->function;
        if (result != 0)
            result = arg0->function(arg0->argument);
    }
    return result;
}

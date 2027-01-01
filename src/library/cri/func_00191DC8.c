#include "common.h"

typedef struct Object {
    s32 (*function)(s32, s32);
    s32 argument;
    s32 error;
} Object;

void func_00191DC8(Object *arg0, s32 arg1)
{
    s32 error = arg1;

    if (arg0->error == 0)
        arg0->error = error;
    if (error != 0) {
        if (arg0->function != 0)
            arg0->function(arg0->argument, error);
    }
}

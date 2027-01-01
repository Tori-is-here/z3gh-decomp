#include "common.h"

typedef struct Handler {
    void (*function)(s32, s32);
    s32 argument;
    s32 count;
} Handler;

extern Handler D_003DEC28;

void func_001A4390(s32 arg0, s32 arg1, s32 arg2)
{
    void (*function)(s32, s32);
    s32 argument;

    function = D_003DEC28.function;
    argument = D_003DEC28.argument;
    D_003DEC28.count++;
    if (function != 0)
        function(argument, arg2);
}

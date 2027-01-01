#include "common.h"

typedef struct Object Object;
typedef s32 (*Handler)(Object *, s32, s32);

struct Object {
    u8 pad_00[0xCC0];
    Handler handlers[1];
};

void func_00192010(s32 *);
void func_00192028(s32 *);
s32 func_0019EF50(Object *, s32, s32);
s32 func_0019E0E8(Object *, s32);

s32 func_0019EEB8(Object *arg0, s32 arg1, s32 arg2)
{
    s32 lock[4];
    s32 result;
    Handler handler;
    Handler *entry;

    func_00192010(lock);
    entry = arg0->handlers;
    entry += func_0019E0E8(arg0, 15);
    handler = *entry;
    if (handler == 0)
        handler = func_0019EF50;
    result = handler(arg0, arg1, arg2);
    func_00192028(lock);
    return result;
}

#include "common.h"

typedef struct Object Object;
typedef s32 (*Handler)(Object *, s32, s32, s32);
typedef struct Row {
    u8 pad_00[0xC];
    Handler *handlers;
    u8 pad_10[0x34];
} Row;

struct Object {
    u8 pad_0000[0x1BE0];
    Row rows[9];
};

s32 func_001A07E0(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Row *row = &arg0->rows[arg1];
    Handler *handlers = row->handlers;

    if (handlers == NULL)
        return 0;
    return handlers[arg2](arg0, arg3, arg4, 0);
}

#include "common.h"

typedef struct Ring {
    u8 *buffer;
    s32 unknown_04;
    s32 end;
    s32 start;
    s32 used;
    s32 bytes;
    s32 size;
    u8 pad_1C[0x24];
    s32 sema;
} Ring;

s32 WaitSema(s32);
s32 SignalSema(s32);

void func_00199630(Ring *arg0, u8 **arg1, s32 *arg2, u8 **arg3, s32 *arg4)
{
    s32 offset;
    s32 space;
    s32 total;
    s32 position;
    s32 end;
    u8 *buffer;

    WaitSema(arg0->sema);
    position = (arg0->start + arg0->used) * 2048;
    end = arg0->end;
    position += arg0->bytes;
    offset = position % arg0->size;
    total = (end - arg0->used) * 2048 - 0x1000;
    space = total - arg0->bytes;
    if (arg0->size - offset >= space) {
        *arg2 = space;
        *arg1 = arg0->buffer + offset;
        *arg4 = 0;
        *arg3 = NULL;
    } else {
        *arg2 = arg0->size - offset;
        buffer = arg0->buffer;
        *arg1 = buffer + offset;
        *arg3 = buffer;
        *arg4 = space - (arg0->size - offset);
    }
    SignalSema(arg0->sema);
}

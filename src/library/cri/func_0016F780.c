#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Ring {
    u8 pad_00[0xC];
    s32 room;
    s32 filled;
    s32 read;
    s32 write;
    u8 *buffer;
    s32 size;
    s32 extra;
    s32 total_read;
    u8 pad_2C[4];
    s32 total_written;
    u8 pad_34[4];
    void (*error)(void *, s32);
    void *error_arg;
} Ring;

void func_0016EF58(void);
void func_0016EF70(void);

void func_0016F780(Ring *arg0, s32 arg1, s32 arg2, Chunk *arg3)
{
    func_0016EF58();
    if (!arg1) {
        s32 space = arg0->size - arg0->read + arg0->extra;
        s32 size = space > arg0->filled ? arg0->filled : space;
        arg3->size = arg2 > size ? size : arg2;
        arg3->data = arg0->read + arg0->buffer;
        arg0->read = (arg0->read + arg3->size) % arg0->size;
        arg0->filled -= arg3->size;
        arg0->total_read += arg3->size;
    } else if (arg1 == 1) {
        s32 space = arg0->size - arg0->write + arg0->extra;
        s32 size = arg0->room < space ? arg0->room : space;
        arg3->size = arg2 > size ? size : arg2;
        arg3->data = arg0->write + arg0->buffer;
        arg0->write = (arg0->write + arg3->size) % arg0->size;
        arg0->room -= arg3->size;
        arg0->total_written += arg3->size;
    } else {
        arg3->size = 0;
        arg3->data = 0;
        if (arg0->error)
            arg0->error(arg0->error_arg, -3);
    }
    func_0016EF70();
}

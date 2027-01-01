#include "common.h"

typedef struct Item {
    volatile s32 unknown_00;
    volatile u8 unknown_04[12];
} Item;

typedef struct Queue {
    s32 unknown_00;
    void *unknown_04;
    Item *items;
    s32 unknown_0C;
    s32 count;
} Queue;

typedef struct Object {
    u8 pad_0000[0x1E00];
    Queue queue;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(Object *, s32);
void func_001A1850(u8 *, s32, s32, s32, s32);
void func_0018F0B8(Object *, s32, s32, u8 *);

s32 func_001A13D8(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Queue *queue;
    Item *items;
    s32 count;

    if (func_00191F78(arg0) != 0)
        return func_00191D58(0, 0xFF000192);
    queue = &arg0->queue;
    items = queue->items;
    count = queue->count;
    queue->unknown_00;
    if (count == 8)
        return func_00191D58(arg0, 0xFF000602);
    func_001A1850(items[arg1].unknown_04, arg2, 0, arg3, arg4);
    func_0018F0B8(arg0, count, arg1, items[arg1].unknown_04);
    return 0;
}

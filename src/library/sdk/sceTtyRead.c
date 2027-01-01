#include "common.h"

typedef struct Queue {
    s32 unknown_00;
    volatile s32 count;
    u8 *data;
} Queue;

typedef struct Tty {
    u8 pad_00[0x18];
    Queue *queue;
} Tty;

extern Tty D_00429210;

void QueuePeekReadDone(Queue *);

s32 sceTtyRead(s8 *arg0, s32 arg1)
{
    s32 i;

    for (i = 0; i < arg1; i++) {
        while (D_00429210.queue->count == 0) {
        }
        arg0[i] = *D_00429210.queue->data;
        QueuePeekReadDone(D_00429210.queue);
        if (arg0[i] == 10 || arg0[i] == 13)
            return i + 1;
    }
    return i;
}

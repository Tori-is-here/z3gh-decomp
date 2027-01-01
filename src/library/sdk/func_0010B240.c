#include "common.h"

typedef struct Command {
    u8 kind;
    u8 argument;
} Command;

typedef struct Queue {
    s32 read;
    s32 write;
    Command commands[512];
} Queue;

extern s32 D_003A3018;
extern s32 D_00428CC0;
extern Queue D_00428CC8;

s32 iSignalSema(s32);
s32 func_0010A1A0(s32);
s32 func_0010A1E0(s32);

static __inline__ s32 iGetThreadId(void)
{
    s32 result;

    __asm__ volatile("li $3, -47\n\tsyscall\n\tmove %0, $2" : "=r"(result) : : "$2", "$3");
    return result;
}

s32 func_0010B240(s32 arg0)
{
    s32 id = iGetThreadId();
    s32 i;
    Queue *queue;
    if (id != arg0) {
        return func_0010A1E0(arg0);
    }
    if ((u32)id >= 256 || D_003A3018 == 0)
        return -1;
    queue = &D_00428CC8;
    i = queue->write & 511;
    queue->write = i + 1;
    queue->commands[i].kind = 2;
    queue->commands[i].argument = id;
    iSignalSema(D_00428CC0);
    return id;
}

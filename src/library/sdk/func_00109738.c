#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x858];
    void *unknown_868;
} Object;

s32 func_00107DE0(void *, s32 *);
void _ErrMessage(const char *);

void func_00109738(Object *arg0, s32 arg1)
{
    void *queue = arg0->unknown_868;

    if (queue != NULL && arg0 != NULL && arg0->unknown_0C != 0) {
        s32 command[4];
        command[0] = 0;
        command[1] = arg1;
        func_00107DE0(queue, command);
    } else
        _ErrMessage((const char *)arg1);
}

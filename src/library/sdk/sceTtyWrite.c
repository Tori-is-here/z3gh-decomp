#include "common.h"

s32 disable_interrupts(void);
s32 enable_interrupts(void);

typedef struct Buffer {
    u16 size;
    u8 pad_02[5];
    s8 node;
    u8 pad_08[4];
    char text[256];
} Buffer;

typedef struct Console {
    s32 socket;
    s32 size;
    s32 unknown_08;
    s32 busy;
    Buffer *buffer;
} Console;

extern volatile Console D_00429210;
extern Buffer D_00429240;

s32 sceDeci2ReqSend(s32, s8);
void sceDeci2Poll(s32);

s32 sceTtyWrite(const char *arg0, s32 arg1)
{
    s32 enabled;
    s32 size = 0;
    s32 count = 0;
    Buffer *buffer;
    char *to;

    if (D_00429210.busy != 0)
        return -1;
    enabled = disable_interrupts();
    buffer = (Buffer *)((u32)&D_00429240 | 0x20000000);
    D_00429210.busy = 1;
    D_00429210.buffer = buffer;
    to = buffer->text;
    while (--arg1 != -1) {
        if (*arg0 == 10) {
            *to++ = 13;
            size++;
            if (size >= 256)
                break;
        }
        *to++ = *arg0++;
        size++;
        count++;
        if (size >= 256)
            break;
    }
    D_00429210.size = size + 12;
    buffer->size = D_00429210.size;
    if (sceDeci2ReqSend(D_00429210.socket, buffer->node) < 0) {
        D_00429210.busy = 0;
        if (enabled != 0)
            enable_interrupts();
        return -1;
    }
    while (D_00429210.busy != 0)
        sceDeci2Poll(D_00429210.socket);
    if (enabled != 0)
        enable_interrupts();
    return count;
}

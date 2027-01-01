#include "common.h"

typedef struct Bits {
    u8 pad_000[0x828];
    s32 pending;
    s32 command;
    u8 pad_830[0x18];
    s32 value;
    s32 position;
} Bits;

s64 func_001045A8(Bits *);
void func_00104938(Bits *);

#define IPU_CMD (*(volatile u32 *)0x10002000)

static __inline__ void send_command(Bits *bits, u32 command)
{
    IPU_CMD = command;

    bits->command = command & 0xF0000000;
    if (bits->command == 0x20000000 || bits->command == 0x30000000 || bits->command == 0x40000000) {
        bits->pending = 0;
    } else {
        bits->pending = 1;
    }
}

s32 func_00104728(Bits *arg0, s32 arg1)
{
    u32 result;
    func_00104938(arg0);
    if (arg0->pending != 0 || arg0->position < arg1) {
        send_command(arg0, 0x40000000);
        arg0->value = func_001045A8(arg0);
    }
    result = (u32)arg0->value >> (32 - arg1);
    arg0->position = 32;
    send_command(arg0, 0x40000000 | arg1);
    arg0->value = func_001045A8(arg0);
    return result;
}

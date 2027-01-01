#include "common.h"

typedef struct Info {
    u8 pad_00[0x10];
    s32 unknown_10;
} Info;

s32 func_00190CC0(const u8 *, s32, Info *);
const u8 *func_00190938(const u8 *, s32, s32);
const u8 *func_001909A0(const u8 *, s32);
s32 func_00190A20(const u8 *, s32, Info *);

void func_00190830(const u8 *arg0, s32 arg1, Info *arg2)
{
    const u8 *end = arg0 + arg1;
    s32 limit = arg2->unknown_10;
    const u8 *packet;

    while (arg1 > 0) {
        s32 used;
        packet = func_00190938(arg0, arg1, 0x40000);
        if (packet == NULL)
            break;
        if (packet[3] >= 0xC0 && packet[3] < 0xE0) {
            const u8 *data = func_001909A0(packet, end - packet);
            s32 size = limit;
            if (end - data < size)
                size = end - data;
            if (func_00190A20(data, size, arg2) != 0)
                break;
            if (func_00190CC0(data, size, arg2) != 0)
                break;
        }
        used = packet - arg0 + 1;
        arg0 += used;
        arg1 -= used;
    }
}

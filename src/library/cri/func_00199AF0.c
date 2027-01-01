#include "common.h"

typedef struct Object {
    u32 unknown_00;
    u32 *unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    u32 unknown_1C;
    u32 unknown_20;
    u32 unknown_24;
    u32 unknown_28;
    u32 unknown_2C;
    u32 unknown_30;
    u32 unknown_34;
    u32 unknown_38;
    u32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
} Object;

s32 WaitSema(s32);
s32 SignalSema(s32);
s32 func_00199330(Object *, u32);
void setD3_CHCR(u32);
void setD4_CHCR(u32);

#define DISTANCE(index) (((index) + arg0->unknown_08 - arg0->unknown_0C) % arg0->unknown_08)
#define IS_USED(index) (DISTANCE(index) >= 0 && DISTANCE(index) < arg0->unknown_10)

s32 func_00199AF0(Object *arg0)
{
    u32 position;
    u32 command;
    u32 address;
    u32 tag;
    u32 count;
    u32 control;
    s32 extra;
    s32 id;
    s32 first;
    s32 index;

    WaitSema(arg0->unknown_40);
    position = arg0->unknown_38;
    command = position & 0x7F;
    extra = ((position >> 16) & 3) + ((position >> 8) & 0xF);
    address = arg0->unknown_1C - extra * 16;
    count = arg0->unknown_24 + extra;
    tag = arg0->unknown_20;
    control = arg0->unknown_28 | 0x100;
    if (address < (u32)arg0->unknown_00) {
        count = ((u32)arg0->unknown_00 - address) >> 4;
        address += arg0->unknown_08 * 2048;
        tag = (u32)arg0->unknown_04 & 0x0FFFFFFF;
        id = (arg0->unknown_1C == (u32)arg0->unknown_00 ||
              arg0->unknown_1C == (u32)arg0->unknown_00 + arg0->unknown_08 * 2048)
                 ? 0
                 : 3;
        control = (arg0->unknown_28 & 0x0FFFFFFF) | (id << 28) | 0x100;
        if (!IS_USED(0)) {
            arg0->unknown_0C = arg0->unknown_08 - 1;
            arg0->unknown_10++;
        }
    } else {
        first = func_00199330(arg0, arg0->unknown_1C);
        index = func_00199330(arg0, address);
        if (first != index) {
            count = ((u32)arg0->unknown_00 + first * 2048 - address) >> 4;
            tag = (first * 16 + (u32)arg0->unknown_04) & 0x0FFFFFFF;
            id = ((u32)arg0->unknown_00 +
                      (arg0->unknown_1C - (u32)arg0->unknown_00) % (u32)(arg0->unknown_08 * 2048) ==
                  (u32)arg0->unknown_00 + ((arg0->unknown_0C + arg0->unknown_10) % arg0->unknown_08) * 2048)
                     ? 0
                     : 3;
            control = (arg0->unknown_28 & 0x0FFFFFFF) | (id << 28) | 0x100;
            if (!IS_USED(index)) {
                arg0->unknown_0C = index;
                arg0->unknown_10++;
            }
        }
    }
    if (arg0->unknown_2C != 0 && arg0->unknown_30 != 0) {
        *(volatile u32 *)0x1000B010 = arg0->unknown_2C;
        *(volatile u32 *)0x1000B020 = arg0->unknown_30;
        setD3_CHCR(arg0->unknown_34 | 0x100);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = command;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x1000B410 = address;
    *(volatile u32 *)0x1000B430 = tag;
    *(volatile u32 *)0x1000B420 = count;
    if (arg0->unknown_10 != 0)
        setD4_CHCR(control);
    *(volatile u32 *)0x10002010 = arg0->unknown_3C;
    arg0->unknown_44 = 1;
    SignalSema(arg0->unknown_40);
    return 1;
}

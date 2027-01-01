#include "common.h"

typedef struct Time {
    s32 valid;
    s32 time;
    s32 scale;
} Time;

typedef struct Info {
    s32 unknown_00;
    u8 pad_04[8];
    s32 rate;
    u8 pad_10[0x24];
    s32 count;
    u8 pad_38[0x85C];
} Info;

typedef struct Clock {
    Time out;
    Info info;
    Time given;
    u8 pad_8AC[0x218];
    Time second;
    u8 pad_AD0[0x230];
    Time first;
    u8 pad_D0C[0xA8];
    s32 frames;
} Clock;

typedef struct Object {
    u8 pad_00[0x31E8];
    Clock *clock;
} Object;

s32 func_00182BC8(s32, s32, s32);
s32 func_00191AC8(Object *);
s32 func_0019D4E8(Object *, Time *, s32 *);
s32 func_0019D568(Object *, Time *, s32 *);
s32 func_0019D5E8(Object *);
void func_0019DD18(Object *);

static __inline__ s32 conv(s32 frames, s32 count, s32 rate)
{
    if (frames > 0 && count > 0)
        return func_00182BC8(frames, 1000, count);
    return rate;
}

void func_0019D380(Object *arg0)
{
    Clock *clock = arg0->clock;
    Info *info = &clock->info;
    Time *given = &clock->given;
    Time *second = &clock->second;
    Time *first = &clock->first;
    s32 a;
    s32 b;
    s32 time;
    s32 scale;
    s32 rate;
    if (clock->out.valid != 0)
        return;
    if (func_0019D4E8(arg0, first, &a) != 0)
        return;
    if (func_0019D568(arg0, second, &b) != 0)
        return;
    if (func_0019D5E8(arg0) != 0) {
        given->valid = 1;
        if (info->unknown_00 != 0) {
            rate = info->rate;
            if (rate > 0) {
                time = conv(clock->frames, info->count, rate);
            } else {
                if (func_00191AC8(arg0) < 108)
                    time = given->time * 2048 / 2018;
                else
                    time = given->time;
            }
        } else {
            time = given->time;
        }
        scale = given->scale;
    } else if (b != 0) {
        time = second->time;
        scale = second->scale;
    } else if (a != 0) {
        time = first->time;
        scale = first->scale;
    } else
        return;
    clock->out.valid = 1;
    clock->out.scale = scale;
    clock->out.time = time;
    func_0019DD18(arg0);
}

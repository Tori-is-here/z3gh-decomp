#include "common.h"

typedef struct Time {
    s32 words[8];
} Time;

typedef struct Inner {
    s32 valid;
    Time time;
    s32 start;
    s32 count;
} Inner;

typedef struct Other {
    u8 pad_00[0x24];
    s32 start;
} Other;

typedef struct Object {
    u8 pad_000[0xCFC];
    Other other;
    u8 pad_D24[0x60];
    Time time;
    u8 pad_DA4[0x34];
    Inner inner;
} Object;

s32 func_00196F08(Object *, s32);
s32 func_001970C0(Object *, s32);
void func_0019F518(Time *, s32 *, s32 *);

void func_00197A68(Object *arg0)
{
    Inner *inner = &arg0->inner;
    Other *other = &arg0->other;
    Time time;
    s32 start;
    s32 count;

    if (inner->valid != 0)
        return;
    time = arg0->time;
    if (func_00196F08(arg0, 3) == 0) {
        if (func_001970C0(arg0, 3) == 0)
            time.words[6] = 0;
    }
    func_0019F518(&time, &start, &count);
    inner->time = time;
    inner->start = start - other->start;
    inner->count = count;
    inner->valid = 1;
}

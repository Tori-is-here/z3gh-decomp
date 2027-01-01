#include "common.h"

typedef struct Planes {
    void *first;
    void *second;
    void *third;
} Planes;

typedef struct Source {
    s32 unknown_00;
    s32 first[16];
    s32 second;
    s32 third;
} Source;

typedef struct Object {
    u8 unknown_00[0x3C];
    s32 unknown_3C;
} Object;

void func_00175CF8(Planes *, Planes *, s32);
void func_001766B8(Planes *, Planes *, s32);

void func_001A3620(Object *arg0, Source *arg1, s32 arg2)
{
    Planes input;
    Planes output;
    Planes unused;
    s32 *first = arg1->first;

    input.first = (void *)first[0];
    input.second = (void *)arg1->second;
    input.third = (void *)arg1->third;
    output.first = (void *)arg2;
    output.second = (void *)arg1->second;
    output.third = (void *)(arg1->third / 2);
    func_00175CF8(&input, &output, 0);
    input.first = (void *)first[0];
    input.second = (void *)arg1->second;
    input.third = (void *)arg1->third;
    output.first = (void *)arg2;
    output.second = (void *)arg1->second;
    output.third = (void *)arg1->third;
    func_001766B8(&input, &output, arg0->unknown_3C);
}

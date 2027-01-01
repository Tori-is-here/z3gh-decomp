#include "common.h"

typedef struct Inner {
    u8 pad_00[0xD9C];
    s32 unknown_D9C;
    s32 unknown_DA0;
    s32 unknown_DA4;
    u8 pad_DA8[0x1C];
    s32 unknown_DC4;
} Inner;

typedef struct First {
    u8 pad_00[0x24];
    s32 unknown_24;
    s32 unknown_28;
} First;

typedef struct Second {
    s32 unknown_00;
    s32 unknown_04;
} Second;

typedef struct Object {
    u8 pad_000[0xD54];
    First first;
    u8 pad_D80[0x2468];
    Inner *unknown_31E8;
    Second second;
} Object;

s32 func_0018FF48(Object *);
s32 func_0019DCD0(Object *);
void func_0019DD18(Object *);

void func_0019DBE0(Object *arg0)
{
    First *first = &arg0->first;
    Second *second = &arg0->second;
    Inner *inner = arg0->unknown_31E8;
    s32 changed;

    if (func_0018FF48(arg0) != 0)
        return;
    changed = 0;
    if (inner->unknown_D9C <= 0) {
        s32 start;
        s32 value;
        if (second->unknown_04 == -3)
            start = 0;
        else
            start = inner->unknown_DC4;
        if (start >= 0) {
            value = func_0019DCD0(arg0);
            if (value != -1) {
                inner->unknown_D9C = start + value;
                changed = 1;
            }
        }
    }
    if (inner->unknown_DA0 <= 0 && first->unknown_24 > 0) {
        inner->unknown_DA0 = first->unknown_24;
        changed = 1;
        inner->unknown_DA4 = first->unknown_28;
    }
    if (changed) {
        func_0019DD18(arg0);
        return;
    }
}

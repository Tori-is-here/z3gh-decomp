#include "common.h"

typedef struct Words {
    s32 value[3];
} Words;

typedef struct Chars {
    s8 value[4];
} Chars;

typedef struct Inner {
    u8 pad_00[0xDA8];
    s32 unknown_DA8;
    s32 unknown_DAC;
} Inner;

typedef struct Object {
    u8 pad_000[0x31E8];
    Inner *inner;
    Words unknown_31EC;
} Object;

s32 func_00191F78(Object *);
void func_00191D58(s32, u32);
s32 func_0019C548(Object *);
void func_0019DF20(Object *, s32, s32);
void func_001A0748(Object *, s32);

void func_0019D920(Object *arg0, Words *arg1)
{
    Inner *inner;

    if (func_00191F78(arg0) != 0) {
        func_00191D58(0, 0xFF000158);
        return;
    }
    inner = arg0->inner;
    if (inner == NULL)
        return;
    if (func_0019C548(arg0) != 0)
        return;
    func_0019DF20(arg0, 0x2F, 0);
    if (inner->unknown_DA8 == 0)
        func_0019DF20(arg0, 5, 0);
    if (inner->unknown_DAC == 0)
        func_0019DF20(arg0, 6, 0);
    arg0->unknown_31EC = *arg1;
    func_001A0748(arg0, 13);
}

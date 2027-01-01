#include "common.h"

typedef struct Format {
    u8 pad_00[0xC];
    const void *unknown_0C;
} Format;

typedef struct Inner {
    u8 pad_00[0x64];
    s32 unknown_64;
    u8 pad_68[0xF0];
    s32 unknown_158;
    u8 pad_15C[0x88];
    void *unknown_1E4;
} Inner;

typedef struct Object {
    Format *format;
    u8 pad_04[0xCBC];
    Inner inner;
} Object;

extern const s32 D_0041E8C8;

s32 func_00190128(Object *, s32 *, s32 *);
s32 func_00182BC8(s32, s32, s32);

s32 func_00195780(Object *arg0)
{
    volatile s32 samples;
    volatile s32 rate;
    s32 time;
    Inner *inner = &arg0->inner;

    if (arg0->format->unknown_0C != &D_0041E8C8) {
        samples = 0;
        rate = 44100;
    } else if (func_00190128(arg0, (s32 *)&samples, (s32 *)&rate) == 0)
        return -1;
    inner->unknown_1E4 += samples;
    time = func_00182BC8(inner->unknown_1E4, arg0->inner.unknown_64, rate) - inner->unknown_158;
    return time < 0 ? 0 : time;
}

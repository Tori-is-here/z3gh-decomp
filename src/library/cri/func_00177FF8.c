#include "bit_reader.h"

typedef struct Inner {
    u8 pad_000[0x2C];
    u32 code;
    u8 pad_030[0x2F8];
    s32 unknown_328;
    s32 unknown_32C;
    u8 pad_330[0x1AC];
    s32 unknown_4DC;
    u8 pad_4E0[0xC];
    s32 unknown_4EC;
    u8 pad_4F0[0x60];
    s32 unknown_550;
} Inner;

typedef struct Object {
    u8 pad_000[0x158];
    Inner inner;
} Object;

u8 *func_00177FF8(Object *object, u8 *start)
{
    Inner *inner = &object->inner;
    u32 window;
    u32 word;
    u8 *data;
    s32 bit;
    u8 *result;

    inner->unknown_4DC = 1;
    inner->unknown_4EC++;
    if ((inner->unknown_328 != 0 && inner->unknown_328 != 128) || inner->unknown_32C != 0) {
        inner->unknown_550++;
    }
    START_BITS(start)
    GET_WORD(inner->code)
    result = start + (bit + (data - start) * 8 - 57) / 8;
    inner->unknown_328 = 0;
    inner->unknown_32C = 0;
    return result;
}

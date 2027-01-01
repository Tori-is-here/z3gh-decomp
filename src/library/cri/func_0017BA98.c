#include "bit_reader.h"

typedef struct Reader {
    u8 unknown_000[0xD8];
    u32 code;
    u32 reference;
    u32 type;
    u32 delay;
    u32 forward_full;
    u32 forward_size;
    u32 backward_full;
    u32 backward_size;
    u32 has_extra;
    u32 extra;
    u8 unknown_100[0x228];
    s32 unknown_328;
    s32 unknown_32C;
    u8 unknown_330[0x1AC];
    s32 unknown_4DC;
    u8 unknown_4E0[0x1C];
    s32 pictures;
    s32 types[4];
    u8 unknown_510[0x40];
    s32 errors;
} Reader;

typedef struct Object {
    u8 unknown_000[0x158];
    Reader reader;
} Object;

u8 *func_0017BA98(Object *arg0, u8 *arg1)
{
    Reader *reader = &arg0->reader;
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    u32 type;
    s32 bits;

    reader->unknown_4DC = 3;
    reader->pictures++;
    if ((reader->unknown_328 != 0 && reader->unknown_328 != 4) || reader->unknown_32C != 0)
        reader->errors++;
    START_BITS(arg1);
    GET_WORD(reader->code);
    GET_BITS(reader->reference, 10);
    GET_BITS(reader->type, 3);
    GET_BITS(reader->delay, 16);
    type = reader->type;
    if (type < 1 || type > 3)
        reader->errors++;
    if (type == 2 || type == 3) {
        GET_BITS(reader->forward_full, 1);
        GET_BITS(reader->forward_size, 3);
        if (reader->forward_full != 0)
            reader->errors++;
        if (reader->forward_size != 7)
            reader->errors++;
    }
    if (type == 3) {
        GET_BITS(reader->backward_full, 1);
        GET_BITS(reader->backward_size, 3);
        if (reader->backward_full != 0)
            reader->errors++;
        if (reader->backward_size != 7)
            reader->errors++;
    }
    for (;;) {
        GET_BITS(reader->has_extra, 1);
        if (reader->has_extra == 0) {
            break;
        } else {
            GET_BITS(reader->extra, 8);
        }
    }
    bits = bit + (data - arg1) * 8 - 64;
    reader->types[type]++;
    reader->unknown_328 = 16;
    reader->unknown_32C = 8;
    return arg1 + (bits + 7) / 8;
}

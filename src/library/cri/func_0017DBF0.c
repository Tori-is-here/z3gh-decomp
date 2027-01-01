#include "bit_reader.h"

typedef struct Packet {
    u32 code;
    s32 kind;
    u32 number;
    s32 length;
    u32 buffer;
    u32 present;
    u32 decode;
    s32 size;
} Packet;

/* A 33-bit time stamp in three parts, kept without its last two bits. */
#define GET_TIME(out)                                                                                        \
    GET_BITS(high, 3);                                                                                       \
    SKIP_BITS(1);                                                                                            \
    GET_BITS(middle, 15);                                                                                    \
    SKIP_BITS(1);                                                                                            \
    GET_BITS(low, 15);                                                                                       \
    SKIP_BITS(1);                                                                                            \
    out = (high << 28) | (middle << 13) | (low >> 2)

void func_0017DBF0(Packet *arg0, u8 *arg1, s32 *arg2, s32 arg3)
{
    u8 *data;
    u8 *end;
    u32 window;
    u32 word;
    s32 bit;
    u32 code;
    s32 kind;
    u32 number;
    s32 start;
    u32 scale;
    u32 size;
    u32 next;
    u32 high;
    u32 middle;
    u32 low;

    START_BITS(arg1 + 3);
    GET_BITS(code, 8);
    arg0->code = code;
    number = code - 0xE0;
    if (number < 16) {
        kind = 1;
    } else {
        number = code - 0xC0;
        if (number < 32) {
            kind = 0;
        } else if (code == 0xBD) {
            kind = 2;
            number = 1;
        } else if (code == 0xBF) {
            kind = 2;
            number = 2;
        } else if (code == 0xBE) {
            kind = 3;
            number = 0;
        } else {
            kind = 4;
            number = 0;
        }
    }
    arg0->kind = kind;
    arg0->number = number;
    if (arg3 == 2) {
        GET_BITS(arg0->length, 16);
        start = 6;
    } else {
        GET_WORD(arg0->length);
        start = 8;
    }
    if (code == 0xBE || code == 0xBF) {
        *arg2 = start;
        arg0->size = arg0->length;
        return;
    }
    while (1) {
        PEEK_BITS(next, 8);
        if (next != 0xFF)
            break;
        SKIP_BITS(8);
    }
    PEEK_BITS(next, 2);
    if (next == 1) {
        SKIP_BITS(2);
        GET_BIT(scale);
        GET_BITS(size, 13);
        size <<= 7;
        if (scale)
            size <<= 3;
        arg0->buffer = size;
    }
    PEEK_BITS(next, 4);
    if (next == 2) {
        SKIP_BITS(4);
        GET_TIME(arg0->present);
        arg0->decode = -1;
    } else if (next == 3) {
        SKIP_BITS(4);
        GET_TIME(arg0->present);
        SKIP_BITS(4);
        GET_TIME(arg0->decode);
    } else {
        SKIP_BITS(8);
        arg0->present = -1;
        arg0->decode = -1;
    }
    end = data + ((bit + 7) >> 3) - 8;
    *arg2 = end - arg1;
    arg0->size = arg0->length + start - *arg2;
}

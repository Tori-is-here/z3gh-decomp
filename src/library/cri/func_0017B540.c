#include "bit_reader.h"

typedef struct Reader {
    u8 unknown_000[0x18];
    u32 is_closed;
    u8 unknown_01C[0x9C];
    u32 code;
    u32 drop_frame;
    u32 hours;
    u32 minutes;
    u32 seconds;
    u32 pictures;
    u32 closed_group;
    u32 broken_link;
    u8 unknown_0D8[0x250];
    s32 unknown_328;
    s32 unknown_32C;
    u8 unknown_330[0x1AC];
    s32 unknown_4DC;
    u8 unknown_4E0[0x18];
    s32 groups;
    u8 unknown_4FC[0x54];
    s32 errors;
} Reader;

typedef struct Object {
    u8 unknown_000[0x158];
    Reader reader;
} Object;

u8 *func_0017B540(Object *arg0, u8 *arg1)
{
    Reader *reader = &arg0->reader;
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    s32 bits;

    reader->unknown_4DC = 2;
    reader->groups++;
    if ((reader->unknown_328 != 0 && reader->unknown_328 != 8) || reader->unknown_32C != 0)
        reader->errors++;
    START_BITS(arg1);
    GET_WORD(reader->code);
    GET_BITS(reader->drop_frame, 1);
    GET_BITS(reader->hours, 5);
    GET_BITS(reader->minutes, 6);
    GET_BITS(reader->is_closed, 1);
    GET_BITS(reader->seconds, 6);
    GET_BITS(reader->pictures, 6);
    GET_BITS(reader->closed_group, 1);
    GET_BITS(reader->broken_link, 1);
    bits = bit + (data - arg1) * 8 - 64;
    return arg1 + (bits + 7) / 8;
}

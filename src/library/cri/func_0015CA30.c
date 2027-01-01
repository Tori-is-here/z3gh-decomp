#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Stream *, s32);
} Methods;

typedef struct Object {
    u8 pad_00[0xC];
    Stream *unknown_0C;
    u8 pad_10[0x1C];
    s32 unknown_2C;
    u8 pad_30[0x20];
    s32 unknown_50;
    u8 pad_54[0x18];
    s32 unknown_6C;
} Object;

s32 func_0015B9F0(void *, s32, s32, Stream *);

s32 func_0015CA30(Object *arg0)
{
    u16 word;
    s8 zero;
    Stream *stream = arg0->unknown_0C;
    s32 offset = arg0->unknown_2C;
    s32 size;
    s32 i;
    s32 count;
    s32 room;

    if (arg0->unknown_6C <= 0)
        size = arg0->unknown_50;
    else
        size = (offset + arg0->unknown_50 + 0x7FF) / 2048 * 2048 - offset;
    count = size - 4;
    if (stream->methods->unknown_24(stream, 0) < size)
        return 0;
    word = 0x8001;
    func_0015B9F0(&word, 2, 1, stream);
    word = count;
    func_0015B9F0(&word, 2, 1, stream);
    zero = 0;
    for (i = 0; i < count; i++)
        func_0015B9F0(&zero, 1, 1, stream);
    return size;
}

#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0xC];
    void (*unknown_0C)(Stream *);
    u8 pad_10[0x14];
    s32 (*unknown_24)(Stream *, s32);
} Methods;

typedef struct Block {
    void *data;
    s32 size;
} Block;

Stream *func_0016F060(void *, s32);
s32 func_00180220(void *, Stream *, s32);

s32 func_001800B8(void *arg0, Block *arg1, s32 *arg2, s32 arg3)
{
    s32 result;
    Stream *stream = func_0016F060(arg1->data, arg1->size);

    if (stream == NULL)
        return -1;
    result = func_00180220(arg0, stream, arg3);
    *arg2 = arg1->size - stream->methods->unknown_24(stream, 1);
    stream->methods->unknown_0C(stream);
    return result;
}

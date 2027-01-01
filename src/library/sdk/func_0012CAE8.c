#include "common.h"

typedef struct Stream {
    u8 *position;
    s32 read_left;
    s32 write_left;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    u8 pad_18[0x3C];
    void *data;
} Stream;

s32 vfprintf(Stream *, const char *, void *);

s32 func_0012CAE8(void *arg0, u8 *arg1, const char *arg2, void *arg3)
{
    s32 result;
    Stream stream;

    stream.flags = 0x208;
    stream.base = stream.position = arg1;
    stream.size = stream.write_left = 0x7FFFFFFF;
    stream.data = arg0;
    result = vfprintf(&stream, arg2, arg3);
    *stream.position = 0;
    return result;
}

#include "common.h"

typedef struct Interface Interface;
typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Interface *, s32);
} Methods;

struct Interface {
    Methods *methods;
};

typedef struct Row {
    s32 unknown_00;
    Interface *stream;
    s32 unknown_08;
    s32 size;
    u8 pad_10[0x64];
} Row;

typedef struct Object {
    u8 pad_00[0x1290];
    Row rows[22];
    u8 pad_1C88[0x34];
    s32 row;
} Object;

s32 func_0019BA78(Object *arg0)
{
    Row *row = &arg0->rows[arg0->row];

    if (row->stream->methods->unknown_24(row->stream, 1) < row->size * 80 / 100)
        return 0;
    return 1;
}

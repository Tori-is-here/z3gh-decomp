#include "common.h"

typedef struct Chunk {
    void *data;
    s32 size;
} Chunk;

typedef struct Source {
    u8 pad_00[0x18];
    Chunk chunk;
} Source;

typedef struct Inner {
    Chunk chunk;
    void *unknown_08;
    s32 unknown_0C;
} Inner;

typedef struct Object {
    u8 pad_00[0x200];
    Inner inner;
    s32 unknown_210;
    s32 unknown_214[32];
} Object;

void func_001843C0(Object *arg0, Source *arg1)
{
    Inner *inner = &arg0->inner;
    s32 i;

    inner->chunk.data = arg1->chunk.data;
    inner->chunk.size = arg1->chunk.size;
    inner->unknown_08 = arg1->chunk.data;
    inner->unknown_0C = 0;
    arg0->unknown_210 = 0;
    for (i = 31; i >= 0; i--)
        arg0->unknown_214[i] = 0;
}

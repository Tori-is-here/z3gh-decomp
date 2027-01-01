#include "common.h"

typedef struct Chunk {
    void *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Object {
    u8 pad_00[2];
    s8 channels;
    u8 pad_03[9];
    Stream *streams[2];
    u8 pad_14[0x8C];
    s32 unknown_A0;
    s32 unknown_A4;
} Object;

void *memset(void *, s32, u32);

void func_0015AE10(Object *arg0)
{
    Chunk chunk;
    s32 i;
    s32 size = arg0->unknown_A0 * 2;
    s32 samples;

    for (i = 0; i < arg0->channels; i++) {
        arg0->streams[i]->table->get(arg0->streams[i], 0, 0x7FFFFFFF, &chunk);
        if (!(size < chunk.size))
            size = chunk.size;
        arg0->streams[i]->table->unget(arg0->streams[i], 0, &chunk);
    }
    samples = (u32)size >> 1;
    size = samples * 2;
    if (size > 0) {
        for (i = 0; i < arg0->channels; i++) {
            arg0->streams[i]->table->get(arg0->streams[i], 0, size, &chunk);
            memset(chunk.data, 0, size);
            arg0->streams[i]->table->put(arg0->streams[i], 1, &chunk);
        }
        arg0->unknown_A0 -= samples;
    }
}

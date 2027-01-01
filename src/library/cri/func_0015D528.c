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
    u8 unknown_00;
    s8 unknown_01;
    u8 unknown_02;
    s8 unknown_03;
    Stream *streams[9];
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
    u8 pad_34[0x24];
    s32 count;
    u8 pad_5C[0xC];
    s32 length;
} Object;

void *memset(void *, s32, u32);

void func_0015D528(Object *arg0)
{
    Chunk chunk;
    s32 i;

    for (i = 0; i < arg0->count; i++) {
        s32 size = arg0->length * 2;
        if (size > 0) {
            arg0->streams[i]->table->get(arg0->streams[i], 0, size, &chunk);
            if (chunk.size != size) {
                arg0->streams[i]->table->unget(arg0->streams[i], 0, &chunk);
                while (1) {
                }
            }
            memset(chunk.data, 0, chunk.size);
            arg0->streams[i]->table->put(arg0->streams[i], 1, &chunk);
        }
    }
    arg0->unknown_28 = 0;
    arg0->unknown_2C = 0;
    arg0->unknown_30 = 0;
    arg0->unknown_03 = 0;
    arg0->unknown_01 = 1;
}

#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*count)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Track {
    u8 pad_00[8];
    Stream *stream;
} Track;

typedef struct Object {
    u8 pad_00[8];
    Track *tracks[2];
    void *handles[2];
    u8 pad_18[0x14];
    s32 unknown_2C;
    u8 pad_30[2];
    s8 channels;
    u8 pad_33[0x29];
    s8 state;
    u8 pad_5D[2];
    s8 unknown_5F;
} Object;

s8 func_00166970(void *);
void func_00166BD0(void *);

void func_0016E6A8(Object *arg0)
{
    Chunk chunk;
    s32 i;
    s32 ready;

    if (arg0->state != 1)
        return;
    ready = 0;
    for (i = 0; i < arg0->channels; i++) {
        if (func_00166970(arg0->handles[i]) != 1 &&
            arg0->tracks[i]->stream->table->count(arg0->tracks[i]->stream, 0) == arg0->unknown_2C)
            ready++;
    }
    if (ready == arg0->channels) {
        for (i = 0; i < arg0->channels; i++) {
            arg0->tracks[i]->stream->table->get(arg0->tracks[i]->stream, 0, 0x7FFFFFFF, &chunk);
            arg0->tracks[i]->stream->table->put(arg0->tracks[i]->stream, 0, &chunk);
            arg0->tracks[i]->stream->table->get(arg0->tracks[i]->stream, 0, 0x7FFFFFFF, &chunk);
            if (chunk.size != arg0->unknown_2C) {
                for (;;) {
                }
            }
            arg0->tracks[i]->stream->table->put(arg0->tracks[i]->stream, 0, &chunk);
            arg0->unknown_5F = 0;
            func_00166BD0(arg0->handles[i]);
        }
    }
}

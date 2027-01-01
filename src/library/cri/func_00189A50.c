#include "common.h"

typedef struct Chunk {
    void *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0x14];
    void (*reset)(Stream *);
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    void *(*header)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct State {
    s32 unknown_00;
    void *data;
    s32 size;
} State;

typedef struct Object {
    u8 pad_000[0x190];
    Stream *stream;
    s32 length;
    u8 pad_198[4];
    void *buffer;
    u8 pad_1A0[8];
    State state;
} Object;

extern const char D_0041E1B8[];
extern const char D_0041E1C0[];

s32 func_00170710(Chunk *, const char *, const char *, Chunk *);
void *memcpy(void *, const void *, u32);
void func_00189CA8(Object *);

void func_00189A50(Object *arg0)
{
    Chunk input;
    Chunk found;
    Chunk chunk;
    State *state = &arg0->state;
    void **buffer;
    Stream *stream = arg0->stream;
    void *header = stream->table->header(stream, 1);

    if (header == NULL) {
        state->unknown_00 = 1;
        state->size = 0;
        state->data = NULL;
        return;
    }
    input.data = (void *)arg0->length;
    input.size = (s32)header;
    if (input.size == 0 || func_00170710(&input, D_0041E1B8, D_0041E1C0, &found) == 0) {
        state->unknown_00 = 1;
        state->size = 0;
        state->data = NULL;
        return;
    }
    buffer = &arg0->buffer;
    if (*buffer != NULL) {
        memcpy(*buffer, found.data, found.size);
        state->data = *buffer;
        state->size = found.size;
        state->unknown_00 = 1;
        stream->table->get(stream, 1, 0x7FFFFFFF, &chunk);
        stream->table->put(stream, 0, &chunk);
        stream->table->reset(stream);
    } else {
        state->unknown_00 = 1;
        state->size = found.size;
        state->data = found.data;
        func_00189CA8(arg0);
    }
}

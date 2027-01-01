#include "common.h"

typedef struct Chunk {
    void *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0xC];
    void (*release)(Stream *);
    void *unknown_10;
    void (*reset)(Stream *);
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    void *(*header)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Entry {
    Stream *stream;
    void (*callback)(s32, s32);
    s32 argument;
} Entry;

typedef struct Object {
    u8 pad_000[0x118];
    Entry entries[4];
    s32 unknown_148;
    u8 pad_14C[0x42C];
    s32 unknown_578;
    u8 pad_57C[0xB8];
    s32 index;
} Object;

void *memcpy(void *, const void *, u32);
void func_001784A8(Object *, const void *, s32);

extern const char D_0041C838[];

void func_00178330(Object *arg0, u8 *arg1, s32 arg2)
{
    Chunk first;
    Chunk second;
    s32 index = arg0->index;
    Stream *stream = arg0->entries[index].stream;

    if (stream != NULL) {
        stream->table->get(stream, 0, arg2, &first);
        memcpy(first.data, arg1, first.size);
        stream->table->put(stream, 1, &first);
        if (first.size < arg2) {
            stream->table->get(stream, 0, arg2 - first.size, &second);
            memcpy(second.data, arg1 + first.size, second.size);
            stream->table->put(stream, 1, &second);
        }
        if (arg0->entries[index].callback != NULL)
            arg0->entries[index].callback(arg0->entries[index].argument, index);
    }
    if (index == 3 && arg0->unknown_148 != 0) {
        if (arg0->unknown_578 != 0)
            func_001784A8(arg0, D_0041C838, 8);
        func_001784A8(arg0, arg1, arg2);
    }
}

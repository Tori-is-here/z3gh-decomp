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

typedef struct Entry {
    Stream *stream;
    void (*callback)(s32, s32);
    s32 argument;
} Entry;

typedef struct Object {
    u8 pad_000[0x3B4];
    s32 index;
    Entry entries[4];
    s32 buffer;
    s32 limit;
    s32 size;
} Object;

s32 func_0017F170(const u8 *);
s32 func_00181BE0(Object *, const u8 *, s32);
void *memcpy(void *, const void *, u32);

s32 func_00181A18(Object *arg0, const u8 *arg1, s32 arg2)
{
    Chunk first;
    Chunk second;
    s32 error;
    s32 result = 0;
    s32 index = arg0->index;
    s32 size;
    Stream *stream;

    for (size = 4; size < arg2 - 3; size++) {
        if (func_0017F170(arg1 + size) != 0)
            break;
    }
    error = size != arg2 - 3 ? 0 : -1;
    if (index == 1)
        result = func_00181BE0(arg0, arg1, size);
    stream = arg0->entries[index].stream;
    if (stream != NULL) {
        stream->table->get(stream, 0, size, &first);
        memcpy(first.data, arg1, first.size);
        stream->table->put(stream, 1, &first);
        if (first.size < size) {
            stream->table->get(stream, 0, size - first.size, &second);
            memcpy(second.data, arg1 + first.size, second.size);
            stream->table->put(stream, 1, &second);
        }
        if (arg0->entries[index].callback != NULL)
            arg0->entries[index].callback(arg0->entries[index].argument, index);
    }
    if (index == 3 && arg0->buffer != 0) {
        arg0->size = size < arg0->limit ? size : arg0->limit;
        memcpy((void *)arg0->buffer, arg1, arg0->size);
    }
    if (result != 0)
        return result;
    return error;
}

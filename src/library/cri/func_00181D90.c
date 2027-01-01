#include "common.h"

typedef struct Chunk {
    u8 *data;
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

u8 *func_0017F308(u8 *, s32, s32);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);
s32 func_0017F170(u8 *);

s32 func_00181D90(Stream *arg0)
{
    Chunk chunk;
    Chunk rest;
    u8 *found;
    s32 result;

    for (;;) {
        arg0->table->get(arg0, 1, 0x7FFFFFFF, &chunk);
        if (chunk.size < 4) {
            arg0->table->unget(arg0, 1, &chunk);
            result = 0;
            break;
        }
        found = func_0017F308(chunk.data, chunk.size, -1);
        if (found == NULL) {
            func_001704D0(&chunk, chunk.size - 3, &chunk, &rest);
            arg0->table->put(arg0, 0, &chunk);
            arg0->table->unget(arg0, 1, &rest);
        } else {
            result = func_0017F170(found);
            func_001704D0(&chunk, found - chunk.data, &chunk, &rest);
            arg0->table->put(arg0, 0, &chunk);
            arg0->table->unget(arg0, 1, &rest);
            break;
        }
    }
    return result;
}

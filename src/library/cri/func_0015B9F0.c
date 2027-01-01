#include "common.h"

#define SWAP16(value) ((((value) >> 8) & 0xFF) | (((value) << 8) & 0xFF00))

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

void *memcpy(void *, const void *, u32);

s32 func_0015B9F0(void *arg0, s32 arg1, s32 arg2, Stream *arg3)
{
    Chunk chunk;
    s32 i;
    s32 size = arg1 * arg2;

    arg3->table->get(arg3, 0, size, &chunk);
    if (chunk.size < size) {
        arg3->table->unget(arg3, 0, &chunk);
        return 0;
    }
    if (arg1 == 4) {
        s32 *from = arg0;
        s32 *to = (s32 *)chunk.data;
        for (i = 0; i < arg2; i++) {
            s32 value = *from++;
            *to++ =
                ((u32)value >> 24) | (value << 24) | (((value << 8) & 0xFF0000) | ((value >> 8) & 0xFF00));
        }
    } else if (arg1 == 2) {
        s16 *from = arg0;
        s16 *to = (s16 *)chunk.data;
        for (i = 0; i < arg2; i++) {
            *to++ = SWAP16(*from);
            from++;
        }
    } else if (arg1 == 1) {
        memcpy(chunk.data, arg0, (u16)arg2);
    } else {
        for (;;) {
        }
    }
    arg3->table->put(arg3, 1, &chunk);
    return arg2;
}

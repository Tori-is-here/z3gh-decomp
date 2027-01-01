#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*count)(Stream *, s32);
} Methods;

typedef struct Object {
    s32 unknown_00;
    Stream *streams[2];
    u8 pad_0C[0x4C];
    s32 channels;
} Object;

void *memcpy(void *, const void *, u32);

s32 func_0015C038(Object *arg0, s32 arg1, s32 arg2, s16 **arg3)
{
    Chunk chunk;
    s32 i;
    Stream **streams = arg0->streams;
    s32 done = 0;

    for (i = 0; i < arg0->channels; i++) {
        done = (u32)streams[i]->methods->count(streams[i], 1) / 2;
        if (done < arg2)
            return 0;
    }

    for (i = 0; i < arg0->channels; i++) {
        done = 0;
        while (done < arg2) {
            streams[i]->methods->get(streams[i], 1, arg2 * 2, &chunk);
            memcpy(arg3[i] + done, chunk.data, chunk.size);
            done += (s16)(chunk.size >> 1);
            streams[i]->methods->put(streams[i], 0, &chunk);
        }
    }

    return done;
}

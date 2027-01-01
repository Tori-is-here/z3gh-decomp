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

typedef struct Player {
    u8 unknown_00;
    u8 unknown_01;
    u8 pad_02[2];
    void *unknown_04;
    u8 pad_08[4];
    void *unknown_0C;
    u8 pad_10[8];
    Stream *streams[12];
    s32 unknown_48;
    u8 pad_4C[0x24];
    s8 unknown_70;
    s8 unknown_71;
    s8 unknown_72;
    u8 pad_73[0x29];
    s32 unknown_9C;
    s32 unknown_A0;
} Player;

extern volatile s32 D_003BB414;

s32 func_00159D48(void *);
s32 func_00159D60(void *);
s32 func_0015B278(void *);
s8 func_0015A218(void *);
void func_00159D18(void *, s32);
s32 ADXT_GetNumChan(Player *);
void *memset(void *, s32, u32);

void func_00162330(Player *arg0)
{
    Chunk chunk;
    void *output = arg0->unknown_0C;
    void *decoder = arg0->unknown_04;
    s32 played = func_00159D48(output);
    s32 wanted = func_00159D60(output);

    if (played >= arg0->unknown_48 * 2 || func_0015B278(decoder) >= wanted ||
        func_0015A218(arg0->unknown_04) == 3) {
        if (arg0->unknown_70 == 0) {
            if (arg0->unknown_72 == 0) {
                func_00159D18(output, 1);
                arg0->unknown_9C = 0;
                arg0->unknown_A0 = D_003BB414;
            }
            arg0->unknown_01 = 3;
        }
        arg0->unknown_71 = 1;
    }
    if (func_0015A218(arg0->unknown_04) == 3) {
        s32 i;
        s32 channels = ADXT_GetNumChan(arg0);
        s32 size = arg0->unknown_48 * channels * 2;
        for (i = 0; i < channels; i++) {
            Stream *stream = arg0->streams[i];
            stream->table->get(stream, 0, size, &chunk);
            memset(chunk.data, 0, chunk.size);
            stream->table->put(stream, 1, &chunk);
        }
    }
}

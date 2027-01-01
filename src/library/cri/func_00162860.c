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

typedef struct Player {
    s8 unknown_00;
    s8 state;
    u8 pad_02[2];
    void *decoder;
    void *stream;
    u8 pad_0C[8];
    Stream *input;
    u8 pad_18[0x20];
    s32 rate;
    u8 pad_3C[0x24];
    s16 error;
    u8 pad_62[2];
    s32 position;
    s16 stalls;
    s16 waits;
    u8 pad_6C;
    s8 recovery;
    u8 pad_6E[4];
    s8 paused;
} Player;

s32 func_0015A218(void *);
s32 func_0015B0F8(void *);
void adxt_stop(Player *);
void func_00162770(Player *);
s32 func_0015E150(void *);

void func_00162860(Player *arg0)
{
    s32 state = arg0->state;

    if (state == 3 && arg0->paused == 0 && func_0015A218(arg0->decoder) != 3) {
        s32 position = func_0015B0F8(arg0->decoder);
        if (arg0->position == position) {
            arg0->stalls++;
            if (arg0->stalls > arg0->rate * 5)
                arg0->error = -2;
        } else {
            arg0->stalls = 0;
        }
        arg0->position = position;
        if (arg0->error != 0) {
            if (arg0->recovery == 1 || arg0->recovery == 2)
                adxt_stop(arg0);
            if (arg0->recovery != 0) {
                arg0->error = 0;
                arg0->stalls = 0;
            }
        }
    } else {
        arg0->stalls = 0;
    }
    if ((state == 1 || state == 2 || state == 3) && arg0->paused == 0 && func_0015A218(arg0->decoder) != 3) {
        s32 left = arg0->input != NULL ? arg0->input->table->count(arg0->input, 1) : 0;
        if (left < 64) {
            arg0->waits++;
            if (state == 3) {
                if (arg0->waits > arg0->rate * 5)
                    arg0->error = -1;
            } else {
                if (arg0->waits > arg0->rate * 20)
                    arg0->error = -1;
            }
            if (arg0->error != 0) {
                if (arg0->recovery == 1)
                    adxt_stop(arg0);
                else if (arg0->recovery == 2)
                    func_00162770(arg0);
                if (arg0->recovery != 0) {
                    arg0->error = 0;
                    arg0->waits = 0;
                }
            }
        } else {
            arg0->waits = 0;
        }
    } else {
        arg0->waits = 0;
    }
    if (arg0->stream != NULL && func_0015E150(arg0->stream) == 4) {
        if (arg0->recovery == 1)
            adxt_stop(arg0);
        else if (arg0->recovery == 2)
            func_00162770(arg0);
        if (arg0->recovery != 0) {
            arg0->error = 0;
            arg0->waits = 0;
        }
    }
}

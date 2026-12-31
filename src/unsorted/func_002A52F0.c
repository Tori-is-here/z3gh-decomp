#include "m2c_prelude.h"

typedef struct Sound {
    s32 voice;
    u8 unknown_04[0x1C];
} Sound;

typedef struct Work {
    s32 count;
    s32 unknown_04;
    s32 sounds;
    u8 unknown_0C[0x40];
    Sound **tables;
    u8 unknown_50[8];
    u8 *buffer;
} Work;

extern Work *D_0042847C;
extern void release_pool_block(void *);
extern s32 func_002B04E0(void);
extern void cleanup_audio_routes(s32);

static inline void stop_sound(Work *work, s32 i, s32 index)
{
    s32 voice = work->tables[i][index].voice;

    if (func_002B04E0() == 1 && voice < 2)
        return;
    cleanup_audio_routes(work->tables[i][index].voice);
}

static inline void stop_sounds(Work *work, s32 index)
{
    s32 i;

    for (i = 0; i < work->count; i++) {
        stop_sound(work, i, index);
    }
}

void func_002A52F0(void)
{
    Work *work = D_0042847C;
    s32 i;

    if (work->buffer != 0) {
        for (i = 0; i < work->sounds; i++)
            stop_sounds(work, i);
        release_pool_block(work->buffer);
        work->buffer = 0;
    }
    if (work->tables != 0) {
        for (i = 0; i < work->count; i++) {
            if (work->tables[i] != 0) {
                release_pool_block(work->tables[i]);
                work->tables[i] = 0;
            }
        }
        release_pool_block(work->tables);
        work->tables = 0;
    }
}

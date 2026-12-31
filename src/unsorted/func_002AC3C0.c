#include "m2c_prelude.h"

typedef struct Work { u8 unknown_00[0x10]; void *callback; } Work;
typedef struct Movie { s32 unknown_00; void *buffer; void *task; } Movie;
extern s32 D_0042849C;
extern f32 D_00428498;
extern Movie *D_004284A4;
extern s32 func_002AC300();
extern void func_002AC1A0(void);
extern f32 func_002B7BA0(void);
extern void func_002A7460(s32);
extern void retire_tcb_record(void *);
extern void release_pool_block(void *);
static inline void close_movie(void)
{
    Movie *movie = D_004284A4;
    if (movie->task != 0) {
        retire_tcb_record(movie->task);
        movie->task = 0;
    }
    if (movie->buffer != 0) {
        release_pool_block(movie->buffer);
        movie->buffer = 0;
    }
    if (D_004284A4 != 0) {
        release_pool_block(D_004284A4);
        D_004284A4 = 0;
    }
}

s32 func_002AC3C0(Work *work)
{
    s32 result;

    D_00428498 = 1.0f;
    D_0042849C = 0;
    work->callback = func_002AC300;
    func_002A7460(1);
    func_002AC1A0();
    D_00428498 += D_0042849C * func_002B7BA0();
    if (D_00428498 < 0.0f) {
        D_00428498 = 0.0f;
        func_002A7460(0);
        close_movie();
        work->callback = 0;
        result = 1;
    } else {
        result = 3;
    }
    return result;
}

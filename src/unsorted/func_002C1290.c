#include "m2c_prelude.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_pracmode.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"

typedef struct Work {
    u8 unknown_00[0x54];
    void *resource;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

typedef struct Loader {
    void *requests[3];
    void *blocks[3];
    Task *task;
} Loader;

extern Loader *g_mode_reset_word_004284D8;
extern void func_002BF930(Work *);
extern void func_002C84C0(void *);
extern void release_pool_block(void *);
extern void retire_tcb_record(void *);
extern void release_file_request(void *, s32);
extern void func_002BD700(void);

static inline void release(Loader *loader, s32 index)
{
    if (loader->blocks[index] != NULL)
        release_pool_block(loader->blocks[index]);
    else if (loader->requests[index] != NULL)
        release_file_request(loader->requests[index], 0);
}

/* Frees everything that the training loader holds. */
void func_002C1290(void)
{
    Loader *loader = g_mode_reset_word_004284D8;
    Work *work;

    if (loader == NULL)
        return;
    work = loader->task->work;
    if (loader->task != NULL) {
        func_002BF930(work);
        func_002C84C0(work->resource);
        release_pool_block(work);
        retire_tcb_record(loader->task);
        release(loader, 0);
        release(loader, 1);
        release(loader, 2);
    }
    release_pool_block(loader);
    g_mode_reset_word_004284D8 = NULL;
    func_002BD700();
}

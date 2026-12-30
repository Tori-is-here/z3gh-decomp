#include "m2c_prelude.h"

typedef struct Work {
    void *single[3];
    void *first[2];
    void *second[2];
    u8 unknown_1C[0x1C];
    void *block_38;
    void *block_3C;
    u8 unknown_40[0x2044];
    void *block_2084;
    u8 unknown_2088[0x58];
} Work;
extern void release_file_work_reference(void *);
extern void release_pool_block(void *);
extern void *memset(void *, s32, u32);
void func_002B6350(Work *work)
{
    s32 i;

    if (work->single[0])
        release_file_work_reference(work->single[0]);
    if (work->single[1])
        release_file_work_reference(work->single[1]);
    if (work->single[2])
        release_file_work_reference(work->single[2]);
    for (i = 0; i < 2; i++) {
        if (work->first[i])
            release_file_work_reference(work->first[i]);
    }
    for (i = 0; i < 2; i++) {
        if (work->second[i])
            release_file_work_reference(work->second[i]);
    }
    if (work->block_38)
        release_pool_block(work->block_38);
    if (work->block_3C)
        release_pool_block(work->block_3C);
    if (work->block_2084)
        release_pool_block(work->block_2084);
    memset(work, 0, 0x20E0);
}

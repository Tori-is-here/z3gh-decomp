#include "m2c_prelude.h"

#pragma opt_dead_assignments off
#include "m2c_prelude.h"

typedef struct AudioRecord {
    s32 handle;
    u8 unknown_04[0x1C];
} AudioRecord;

typedef struct AudioPool {
    s32 column_count;
    s32 unknown_04;
    s32 row_count;
    u8 unknown_0C[0x40];
    AudioRecord **entries;
    u8 unknown_50[8];
    s32 *row_handles;
} AudioPool;

extern AudioPool *D_0042847C;
extern char D_00426110[];
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);

/* Allocates the columns of records and the row handles, and marks every entry as free.
 * The pragma keeps the original's choice of registers. */
void func_002A6720(void)
{
    s32 i;
    s32 k;
    s32 j;
    AudioPool *pool = D_0042847C;
    s32 rows = pool->row_count;
    s32 cols = pool->column_count;

    if (rows == 0) {
        pool->entries = 0;
        pool->row_handles = 0;
        return;
    }
    pool->entries = (AudioRecord **)allocate_pool_block(cols * sizeof(AudioRecord *), 0, D_00426110, 0x557);
    for (j = 0; j < cols; ++j) {
        pool->entries[j] = (AudioRecord *)allocate_pool_block(rows * sizeof(AudioRecord), 0, D_00426110, 0x559);
        memset(pool->entries[j], 0, rows * sizeof(AudioRecord));
    }
    pool->row_handles = (s32 *)allocate_pool_block(rows * sizeof(s32), 0, D_00426110, 0x565);
    for (i = 0; i < rows; ++i) {
        pool->row_handles[i] = -1;
        for (k = 0; k < cols; ++k)
            pool->entries[k][i].handle = -1;
    }
}

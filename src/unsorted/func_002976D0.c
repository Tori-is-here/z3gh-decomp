#include "m2c_prelude.h"

/* Sets up the work block of a mode and queues the files that it needs. */
typedef struct Scale {
    s32 value;
    u8 unknown_04[0xC];
} Scale;

typedef struct Entry {
    u8 unknown_00[8];
    s32 id;
    u8 unknown_0C[0x44];
} Entry;

typedef struct Work {
    s32 files[213];
    Scale scales[13];
    u8 unknown_424[0xC];
    Entry entries[72];
    s32 unknown_1AB0;
    s8 mode;
    s8 file_count;
    u8 unknown_1AB6[0x2A];
    s8 kind;
} Work;

extern Work *D_00428454;
extern s8 D_00427C68[8];
extern const char D_004230E8[];
extern s32 D_0040C720[][36];
extern s32 D_0040C8D0[][24];
extern void release_pool_block(void *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *func_00125858(void *, s32, u32);
extern s32 queue_file_read_by_id(s32, s32, s32);

void func_002976D0(s32 mode)
{
    s32 i;
    s32 slot;
    s32 *ids;

    if (D_00428454 != NULL) {
        release_pool_block(D_00428454);
    }
    D_00428454 = allocate_pool_block(0x3CF0, 0, D_004230E8, 0x131);
    func_00125858(D_00428454, 0, 0x3CF0);
    for (i = 0; i < 13; i++) {
        D_00428454->scales[i].value = 0x10000;
    }
    for (i = 0; i < 72; i++) {
        D_00428454->entries[i].id = -1;
    }
    D_00428454->mode = mode;
    D_00428454->unknown_1AB0 = 0;
    D_00428454->kind = D_00427C68[mode];

    switch (mode) {
    case 0:
        D_00428454->files[0] = queue_file_read_by_id(0xEC6, 0, 1);
        D_00428454->files[1] = queue_file_read_by_id(0xEC7, 0, 1);
        D_00428454->files[2] = queue_file_read_by_id(0xEC8, 0, 1);
        D_00428454->files[3] = queue_file_read_by_id(0xEC9, 0, 1);
        D_00428454->files[4] = queue_file_read_by_id(0xECA, 0, 1);
        D_00428454->files[5] = queue_file_read_by_id(0xECB, 0, 1);
        D_00428454->files[6] = queue_file_read_by_id(0xECC, 0, 1);
        D_00428454->files[7] = queue_file_read_by_id(0xECD, 0, 1);
        break;
    case 1:
        D_00428454->files[0] = queue_file_read_by_id(0xF01, 0, 1);
        D_00428454->files[1] = queue_file_read_by_id(0xF02, 0, 1);
        D_00428454->files[2] = queue_file_read_by_id(0xF03, 0, 1);
        D_00428454->files[3] = queue_file_read_by_id(0xF04, 0, 1);
        D_00428454->files[4] = queue_file_read_by_id(0xF05, 0, 1);
        D_00428454->files[5] = queue_file_read_by_id(0xF06, 0, 1);
        D_00428454->files[6] = queue_file_read_by_id(0xF07, 0, 1);
        D_00428454->files[7] = queue_file_read_by_id(0xF08, 0, 1);
        break;
    case 2:
        D_00428454->files[0] = queue_file_read_by_id(0xEE9, 0, 1);
        D_00428454->files[1] = queue_file_read_by_id(0xEEA, 0, 1);
        D_00428454->files[2] = queue_file_read_by_id(0xEEB, 0, 1);
        D_00428454->files[3] = queue_file_read_by_id(0xEEC, 0, 1);
        D_00428454->files[4] = queue_file_read_by_id(0xEED, 0, 1);
        D_00428454->files[5] = queue_file_read_by_id(0xEEE, 0, 1);
        D_00428454->files[6] = queue_file_read_by_id(0xEEF, 0, 1);
        D_00428454->files[7] = queue_file_read_by_id(0xEF0, 0, 1);
        break;
    }

    for (ids = D_0040C720[mode], slot = 28, i = 0; ids[0] != -1; ids += 4, i++, slot += 4) {
        D_00428454->files[slot] = queue_file_read_by_id(ids[0], 0, 1);
        if (ids[1] != -1) {
            D_00428454->files[slot + 1] = queue_file_read_by_id(ids[1], 0, 1);
        }
        if (ids[2] != -1) {
            D_00428454->files[slot + 2] = queue_file_read_by_id(ids[2], 0, 1);
        }
        if (ids[3] != -1) {
            D_00428454->files[slot + 3] = queue_file_read_by_id(ids[3], 0, 1);
        }
    }

    for (ids = D_0040C8D0[mode], slot = 8, i = 0; ids[0] != -1; ids += 4, i++, slot += 4) {
        D_00428454->files[slot] = queue_file_read_by_id(ids[0], 0, 1);
        D_00428454->file_count = slot;
        if (ids[1] != -1) {
            D_00428454->files[slot + 1] = queue_file_read_by_id(ids[1], 0, 1);
            D_00428454->file_count = slot + 1;
        }
        if (ids[2] != -1) {
            D_00428454->files[slot + 2] = queue_file_read_by_id(ids[2], 0, 1);
            D_00428454->file_count = slot + 2;
        }
        if (ids[3] != -1) {
            D_00428454->files[slot + 3] = queue_file_read_by_id(ids[3], 0, 1);
            D_00428454->file_count = slot + 3;
        }
    }
}

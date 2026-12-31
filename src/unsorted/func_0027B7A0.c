#include "m2c_prelude.h"

typedef struct Track {
    s32 index;
    u8 unknown_04[8];
    s32 is_active;
    u8 unknown_10[0x20];
} Track;

typedef struct Work {
    void *files[4];
    u8 unknown_010[0x40];
    s32 slot;
    u8 *record;
    u8 unknown_058[0x18];
    s32 language;
    s32 count;
    u8 unknown_078[0x15C];
    Track tracks[11];
    u8 unknown_3E4[0xC];
} Work;

typedef struct Save {
    u8 unknown_0000[0x98];
    s32 language;
    u8 unknown_009C[0xD3C1];
    u8 record[0x263];
} Save;

extern Work *D_004283A8;
extern Save D_00543C90[];

typedef struct Language {
    s32 language;
    u8 unknown_04[0xD6BC];
} Language;

extern Language D_00543D28[];
extern char D_00422AF0[];
extern void release_pool_block(void *);
extern void *allocate_pool_block(s32, s32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void func_00289EF0(s32, s32, s32, s32);
extern void *queue_file_read_by_id(s32, s32, s32);
extern s32 func_00271470(s32);
extern void func_002895F0(s32, s32);

/* Creates the work area of a menu, asks for its files and sets its first tracks. */
void func_0027B7A0(s32 slot)
{
    if (D_004283A8 != NULL)
        release_pool_block(D_004283A8);
    D_004283A8 = allocate_pool_block(0x3F0, 0, D_00422AF0, 474);
    memset(D_004283A8, 0, 0x3F0);
    D_004283A8->slot = slot;
    D_004283A8->record = D_00543C90[slot].record;
    D_004283A8->language = D_00543D28[slot].language;
    func_00289EF0(0x3210, 1, 0x114012A0, 0);
    D_004283A8->files[0] = queue_file_read_by_id(0x107C2, 0, 1);
    D_004283A8->files[1] = queue_file_read_by_id(0x107C3, 0, 1);
    D_004283A8->files[2] = queue_file_read_by_id(0x10A7C, 0, 1);
    D_004283A8->files[3] = queue_file_read_by_id(0x1081B, 0, 1);
    D_004283A8->count = func_00271470(D_004283A8->slot);
    func_002895F0(D_004283A8->language, D_004283A8->language);
    {
        s32 *index;

        index = &D_004283A8->tracks[0].index;
        *index = 0;
        index = &D_004283A8->tracks[2].index;
        *index = 22;
        index = &D_004283A8->tracks[1].index;
        *index = 19;
        index = &D_004283A8->tracks[10].index;
        *index = 0;
        index = &D_004283A8->tracks[3].is_active;
        *index = 1;
        index = &D_004283A8->tracks[4].is_active;
        *index = 1;
    }
}

#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x3A];
    s16 unknown_3A;
} Task;

typedef struct Item {
    s32 state;
    u8 unknown_04[0xC];
    s32 value;
    s32 time;
    u8 unknown_18[0x18];
} Item;

typedef struct Work {
    void *files[3];
    u8 unknown_00C[0x14];
    Task *task;
    u8 unknown_024[0x3C];
    Item items[11];
    u8 unknown_270[0x10];
} Work;

extern Work *D_0042838C;
extern char D_00422A08[];
extern u8 D_00543B90[];
extern void release_pool_block(void *);
extern void *allocate_pool_block(s32, s32, char *, s32);
extern void *memset(void *, s32, u32);
extern void func_002BD930(void);
extern Task *func_002C8670(s32, s32, s32);
extern void func_002ED860(u64, s32);
extern void *queue_file_read_by_id(s32, s32, s32);
extern void func_002BCAC0(s32);
extern void func_00294360(void);
extern s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s64);

/* Creates the work area of a menu, asks for its files and sets the first states of its items. */
void func_00272670(void)
{
    Item *item;

    if (D_0042838C != NULL)
        release_pool_block(D_0042838C);
    D_0042838C = allocate_pool_block(sizeof(Work), 0, D_00422A08, 249);
    memset(D_0042838C, 0, sizeof(Work));
    memset(D_00543B90, 0, 0x84);
    func_002BD930();
    D_0042838C->task = func_002C8670(0x10819, 0x3110, 0);
    D_0042838C->task->unknown_3A = 3;
    func_002ED860(0x3100, 0);
    D_0042838C->files[0] = queue_file_read_by_id(0x107C0, 0, 0);
    D_0042838C->files[1] = queue_file_read_by_id(0x107C1, 0, 0);
    D_0042838C->files[2] = queue_file_read_by_id(0x30060, 0, 0);
    func_002BCAC0(-1);
    item = &D_0042838C->items[0];
    item->state = 0;
    item = &D_0042838C->items[1];
    item->state = 2;
    item = &D_0042838C->items[2];
    item->state = 8;
    item = &D_0042838C->items[3];
    item->state = 47;
    item = &D_0042838C->items[4];
    item->state = 10;
    item->time = 1000;
    item = &D_0042838C->items[5];
    item->state = 12;
    item = &D_0042838C->items[6];
    item->state = 97;
    item->value = -1;
    item = &D_0042838C->items[7];
    item->state = 13;
    item = &D_0042838C->items[8];
    item->state = 18;
    item = &D_0042838C->items[10];
    item->state = 0;
    func_00294360();
    func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 31);
}

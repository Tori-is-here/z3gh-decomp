#include "m2c_prelude.h"

typedef struct {
    s32 mode;
    s32 id;
    s32 top;
    s32 row;
    s32 unknown10;
    s32 unknown14;
    s32 selected;
    s32 is_selected;
} Arguments;

typedef struct {
    s32 state;
    s32 unknown04;
    s32 timer;
    u8 unknown0C[0x24];
} Arrow;

typedef struct {
    u8 unknown00[0x30];
    u8 work[0x1C];
} Task;

typedef struct {
    s32 files[3];
    u8 unknown00C[0xC];
    Task *task;
    Task *draw_task;
    u8 unknown020[0x20];
    s32 mode;
    s32 id;
    s32 row;
    s32 top;
    s32 unknown050;
    u8 *names;
    s32 count;
    u8 unknown05C[8];
    s32 unknown064;
    s32 unknown068;
    s32 selected;
    s32 is_selected;
    s32 unknown074;
    u8 unknown078[0x2C];
    Arrow arrows[3];
    s16 entries[838];
} Work;

typedef struct {
    u8 unknown0000[0xD45D];
    u8 names[0x263];
} Save;

extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
extern s32 queue_file_read_by_id(s32, u8 *, s32);
extern Task *register_tcb(void (*)(), u32, u32, u32, u32, const char *);
extern void func_002742B0(void);
extern void func_00276850();
extern char D_00422AC0[];
extern char D_00422AD0[];
extern char D_00422AE0[];
extern Work *D_0042839C;
extern Work *D_004283A0[2];
extern Save D_00543C90[];

static inline s32 get_entry(s32 index)
{
    if (index < 0)
        return -1;
    if (index < D_0042839C->count)
        return D_0042839C->entries[index];
    return -1;
}

static inline s32 get_next_entry(s32 entry)
{
    s32 i;
    for (i = 0; i < D_0042839C->count - 1; i++) {
        if (entry == D_0042839C->entries[i])
            return D_0042839C->entries[i + 1];
    }
    return -1;
}

static inline void wrap_value(s32 *value, s32 limit)
{
    if (*value != limit)
        *value %= limit;
}

static inline void clamp_value(s32 *value)
{
    if (*value < 0)
        *value = 0;
}

/* Opens a character list with its tasks and scrolls to the chosen entry. */
void func_002769A0(Arguments *arguments)
{
    s32 id = arguments->id;
    Arrow *arrow;
    Work **slot = &D_004283A0[id];
    if (*slot == 0) {
        *slot = allocate_pool_block(sizeof(Work), 0, D_00422AE0, 0xAB);
        D_0042839C = *slot;
        memset(D_0042839C, 0, sizeof(Work));
        D_0042839C->id = id;
        D_0042839C->files[0] = queue_file_read_by_id(0x107BD, 0, 1);
        D_0042839C->files[1] = queue_file_read_by_id((id + 0x7BE) | 0x10000, 0, 1);
        D_0042839C->files[2] = queue_file_read_by_id(0x10A67, 0, 1);
        D_0042839C->names = D_00543C90[id].names;
    }
    D_0042839C->id = arguments->id;
    D_0042839C->task = register_tcb(func_00276850, 0, 0x3200, 0x200, 8, D_00422AC0);
    D_0042839C->draw_task = register_tcb(0, 0, 0x3200, 0x200, 8, D_00422AD0);
    memset(D_0042839C->task->work, 0, 0x1C);
    func_002742B0();
    D_0042839C->mode = arguments->mode;
    D_0042839C->unknown064 = arguments->unknown10;
    D_0042839C->unknown068 = arguments->unknown14;
    D_0042839C->is_selected = arguments->is_selected;
    D_0042839C->selected = arguments->selected;
    if (D_0042839C->is_selected == 0) {
        D_0042839C->row = arguments->row;
        D_0042839C->top = arguments->top;
    } else {
        s32 entry = get_entry(arguments->row + arguments->top);
        if (arguments->selected == entry) {
            D_0042839C->top = arguments->top;
            D_0042839C->row = arguments->row;
        } else {
            s32 count = 0;
            entry = D_0042839C->entries[0];
            while (entry != arguments->selected) {
                entry = get_next_entry(entry);
                count++;
            }
            D_0042839C->top = count;
            D_0042839C->row = 0;
        }
    }
    clamp_value(&D_0042839C->row);
    D_0042839C->row %= 9;
    clamp_value(&D_0042839C->top);
    wrap_value(&D_0042839C->top, D_0042839C->count - 9);
    D_0042839C->unknown074 = 0;
    arrow = &D_0042839C->arrows[0];
    if (D_0042839C->top > 0) {
        arrow->state = 2;
    } else {
        arrow->state = 3;
        arrow->timer = 10000;
    }
    arrow = &D_0042839C->arrows[1];
    if (D_0042839C->top + D_0042839C->row + 9 < D_0042839C->count) {
        arrow->state = 4;
    } else {
        arrow->state = 5;
        arrow->timer = 10000;
    }
    arrow = &D_0042839C->arrows[2];
    arrow->state = 8;
}

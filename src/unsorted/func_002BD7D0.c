#include "m2c_prelude.h"

typedef struct Help {
    s32 values[6];
} Help;
typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
    u8 unknown_20[0x10];
    Help *help;
} Task;
typedef struct Record {
    Task *control;
    Task *draw;
    u8 unknown_08[0x18];
    u64 buttons;
    s32 is_active;
    u8 unknown_2C[0x34];
    u8 mode;
} Record;
extern Record *g_mode_reset_word_004284D4;
extern f32 D_004960D0[];
extern const char D_00426308[];
extern const char D_00426318[];
extern const char D_00426328[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_002BD6E0(Task *);
extern void func_002BD5C0(Task *);
extern void func_002BCBE0(void);
extern Task *register_tcb(void (*)(Task *), void (*)(Task *), u32, u32, u32, const char *);
extern Help *allocate_pool_block(s32, u32, const char *, s32);

static inline void set_callback(Task *task, void (*callback)(Task *))
{
    task->callback = callback == 0 ? 0 : callback;
}

static inline Help **get_slot(Task *task)
{
    return &task->help;
}

static inline void set_help(Record *record, Help *help, u64 buttons, u8 mode)
{
    record->buttons = (buttons & 0x800000000000000) ? 0x800000000000000 : buttons;
    record->mode = mode;
    record->is_active = 1;
    help->values[0] = 0;
    help->values[1] = 0;
    help->values[2] = 0;
    help->values[3] = 0;
    help->values[4] = 0;
    help->values[5] = 0;
}

void func_002BD7D0(u64 buttons, u8 mode)
{
    Record *record = g_mode_reset_word_004284D4;
    Help *help;

    if (record->control != 0) {
        Task *draw = record->draw;

        help = draw->help;
        set_callback(draw, func_002BD5C0);
    } else {
        Task *draw;
        Help **slot;

        func_00145200(0, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(0, 0, 0x15, 0);
        record->control = register_tcb(func_002BD6E0, 0, 0x1000, 8, 2, D_00426308);
        func_002BCBE0();
        draw = register_tcb(func_002BD5C0, 0, 0xEFFF, 8, 2, D_00426318);
        record->draw = draw;
        slot = get_slot(draw);
        help = *slot = allocate_pool_block(sizeof(Help), 0, D_00426328, 0xD9);
    }
    set_help(record, help, buttons, mode);
}

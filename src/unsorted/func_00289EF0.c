#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x30];
    u8 work[0x10];
} Task;

typedef struct Screen {
    s32 owner;
    u8 unknown_04[4];
    s32 kind;
    u8 unknown_0C[0x14];
    s32 requests[2];
    u8 unknown_28[0x10];
    Task *task;
    u8 unknown_3C[8];
    s32 state;
    s32 unknown_48;
    u8 unknown_4C[0x2C];
    s32 unknown_78;
    u8 unknown_7C[0x30];
} Screen;

extern Screen *g_mode_reset_word_004283C4;
extern s32 g_mode_reset_word_004283C8;
extern const s32 D_00422D68[], D_00422D78[];
extern const char D_00422DC8[], D_00422DD8[];
extern void *allocate_pool_block(s32, s32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void func_002894D0(Task *);
extern s32 queue_file_read_by_id(s32, s32, s32);
extern Task *register_tcb(void (*)(Task *), s32, s32, s32, s32, const char *);

/* Opens the screen that waits for the players, unless it is already open. */
void func_00289EF0(s32 priority, s32 kind, s32 owner)
{
    if (g_mode_reset_word_004283C8++ > 0)
        return;
    g_mode_reset_word_004283C4 = allocate_pool_block(sizeof(Screen), 0, D_00422DC8, 0x70);
    memset(g_mode_reset_word_004283C4, 0, sizeof(Screen));
    g_mode_reset_word_004283C4->requests[0] = queue_file_read_by_id(0x10A8B, 0, 0);
    g_mode_reset_word_004283C4->requests[1] = queue_file_read_by_id(0x10A8C, 0, 0);
    g_mode_reset_word_004283C4->owner = owner;
    g_mode_reset_word_004283C4->kind = kind;
    g_mode_reset_word_004283C4->unknown_48 = D_00422D68[kind];
    g_mode_reset_word_004283C4->unknown_78 = D_00422D78[kind];
    g_mode_reset_word_004283C4->task = register_tcb(func_002894D0, 0, priority, 0x200, 0x100000, D_00422DD8);
    memset(g_mode_reset_word_004283C4->task->work, 0, 0x10);
    g_mode_reset_word_004283C4->state = 3;
}

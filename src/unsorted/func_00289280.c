#include "m2c_prelude.h"
typedef struct Task Task;

typedef struct Work {
    void *files[5];
    u8 unknown_14[0x14];
    Task *task;
    u8 unknown_2C[0x20];
    s32 mode;
    s32 character;
    s32 costume;
    u8 unknown_58[0xC];
    s32 state;
    u8 unknown_68[0x2C];
    s32 next_state;
    u8 unknown_98[0x5C];
} Work;

typedef struct Action {
    u8 unknown_00[0xA];
    u8 flags;
    u8 unknown_0B[0x1D];
} Action;

extern Work *g_mode_reset_word_004283C0;
extern u8 g_character_action_metadata_records[];
extern char D_00422D50[], D_00422D60[];
extern void release_pool_block(void *);
extern void *allocate_pool_block(s32, u32, char *, s32);
extern void *memset(void *, s32, u32);
extern void func_002BD930(void);
extern void *queue_file_read_by_id(s32, s32, s32);
extern Task *register_tcb(void (*)(Task *), s32, s32, s32, s32, char *);
extern void func_00288F80(Task *);

static inline s32 get_file(void)
{
    s32 files[4] = {2068, 2071, 2070, 2069};

    return files[3 - ((((Action *)g_character_action_metadata_records)[g_mode_reset_word_004283C0->character]
                           .flags >>
                       4) &
                      3)];
}

void func_00289280(s32 mode, s32 character, s32 extra, s32 costume)
{
    s32 file;

    if (g_mode_reset_word_004283C0 != 0)
        release_pool_block(g_mode_reset_word_004283C0);
    g_mode_reset_word_004283C0 = allocate_pool_block(0xF4, 0, D_00422D50, 0xC2);
    memset(g_mode_reset_word_004283C0, 0, 0xF4);
    g_mode_reset_word_004283C0->mode = mode;
    g_mode_reset_word_004283C0->character = character;
    g_mode_reset_word_004283C0->costume = costume;
    file = get_file();
    func_002BD930();
    g_mode_reset_word_004283C0->files[0] = queue_file_read_by_id(0x10812, 0, 0);
    g_mode_reset_word_004283C0->files[1] = queue_file_read_by_id(0x10813, 0, 0);
    g_mode_reset_word_004283C0->files[2] = queue_file_read_by_id(file | 0x10000, 0, 0);
    g_mode_reset_word_004283C0->files[3] = queue_file_read_by_id((character + 0x81F) | 0x10000, 0, 0);
    if (extra != 0)
        g_mode_reset_word_004283C0->files[4] = queue_file_read_by_id(0x10811, 0, 0);
    g_mode_reset_word_004283C0->task = register_tcb(func_00288F80, 0, mode, 0x200, 1, D_00422D60);
    g_mode_reset_word_004283C0->state = 2;
    g_mode_reset_word_004283C0->next_state = 10;
}

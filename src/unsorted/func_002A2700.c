#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Task Task;

typedef struct Entry {
    s16 item;
    s16 label;
} Entry;

typedef struct Menu {
    u8 unknown_00[0x10];
    Task *tasks[18];
    void *selector;
    s32 unknown_5C;
    Task *task;
    void *models_64;
    void *models_68;
    void *models_6C;
    u8 unknown_70[0x24];
    void *request;
    u8 unknown_98[0x1C];
    s32 unknown_B4;
    s32 unknown_B8;
    s32 unknown_BC;
    u8 unknown_C0[4];
} Menu;

extern Menu *g_mode_reset_word_0042846C;
extern s8 D_004960D9[];
extern s16 D_0040CF80[], D_0040D0D0[];
extern u8 D_00495599[];
extern char D_004260C8[];
extern s32 func_00230260(void *);
extern Task *register_tcb(void (*)(Task *), s32, s32, s32, s32, char *);
extern void func_002A15B0(Task *);
extern void func_002A1FA0(Task *);
extern void func_002952A0(Task **, void *, void *, void *, Entry *, s32, s32, s32);
extern void func_00294F90(void *, f32, f32);
extern void func_00294F80(void *, void *);

static inline s16 *get_items(void)
{
    if (D_004960D9[0] == 0)
        return D_0040D0D0;
    return D_0040CF80;
}

static inline s32 get_state(void)
{
    s32 item = get_items()[0];

    if (item != -1)
        return D_00495599[item];
    return 0;
}

void func_002A2700(Task *task)
{
    if (func_00230260(g_mode_reset_word_0042846C->request) == 0xFF) {
        Entry entries[10] = {{15, 12}, {-32760, -1}, {16, 13},     {-32758, -1}, {17, 14},
                             {43, -1}, {18, 15},     {-32756, -1}, {255, 0},     {0, 0}};

        if (get_items()[0] != -1 && D_00495599[get_items()[0]] == 0)
            entries[5].item = 42;
        else
            g_mode_reset_word_0042846C->task = register_tcb(func_002A15B0, 0, 0x8014, 2, 0x10000, D_004260C8);
        func_002952A0(g_mode_reset_word_0042846C->tasks, &g_mode_reset_word_0042846C->models_64,
                      &g_mode_reset_word_0042846C->models_68, &g_mode_reset_word_0042846C->models_6C, entries,
                      0x8000, 0x10000, 0x200000);
        func_00294F90(g_mode_reset_word_0042846C->selector, 0.0f, 0.0f);
        if (get_state() == 0)
            func_00294F80(g_mode_reset_word_0042846C->selector, g_mode_reset_word_0042846C->unknown_C0);
        else
            func_00294F80(g_mode_reset_word_0042846C->selector, 0);
        g_mode_reset_word_0042846C->unknown_B4 = 0;
        g_mode_reset_word_0042846C->unknown_B8 = 0;
        set_task_callback(task, func_002A1FA0);
    }
}

#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Item {
    u8 id, flags;
    s16 track;
    s16 unknown_04;
    s16 unknown_06;
} Item;

typedef struct Scene {
    u8 unknown_00[0x10];
    void *tasks[9];
    void *cursor;
    u8 unknown_38[0x24];
    void *task;
    u8 unknown_60[4];
    void *models[1];
    void *resources[1];
    void *records[1];
    u8 unknown_70[0x3C];
    s32 count;
    s32 selected;
} Scene;

extern Scene *g_mode_reset_word_0042846C;
extern s8 D_0046A5D6[];
extern u16 D_0058664E[][0x5C], D_00586652[][0x5C], D_005866B2[][0x5C];
extern f32 D_004960D0[];
extern const char D_00426098[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_00295080(void **, void **, void **, void **, Item *, s32, s32, s32);
extern void func_002952A0(void **, void **, void **, void **, Item *, s32, s32, s32);
extern void func_00294FB0(void *, s32, void *, s32);
extern void func_001F3620(s32, s32);
extern void func_001F3600(s32, s32);
extern void *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void func_00294EE0();
extern void func_002A28E0();
extern void func_002A2990();

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

void func_002A29E0(void *task)
{
    Item items[3] = {{5, 0, 3, 14, -1}, {6, 0, 4, 12, -1}, {255, 0, 0, 0, 0}};
    s32 pressed = D_0058664E[D_0046A5D6[0]][0];
    s32 repeated = D_00586652[D_0046A5D6[0]][0] | D_005866B2[D_0046A5D6[0]][0];
    s32 selected = g_mode_reset_word_0042846C->selected;
    s32 next;
    if (pressed & 0x1000) {
        play_sound(5);
        func_001F3620(5, 0);
        func_001F3600(-1, 0);
        *(void **)((u8 *)task + 0x1C) = 0;
        return;
    }
    if (pressed & 0x4000) {
        Item chosen[2] = {{5, 0, 3, 15, -1}, {255, 0, 0, 0, 0}};
        chosen[0].id = selected + 5;
        chosen[0].track = selected + 3;
        func_00295080(g_mode_reset_word_0042846C->tasks, g_mode_reset_word_0042846C->models,
                      g_mode_reset_word_0042846C->resources, g_mode_reset_word_0042846C->records, chosen,
                      0x8000, 0x10000, 0x200000);
        play_sound(3);
        switch (selected) {
        case 0:
        case 1:
        case 2:
            func_001F3620(7, selected);
            set_task_callback(task, func_002A2990);
            break;
        case 3: {
            Item leaving[3] = {{11, 0, 8, -32764, -1}, {12, 0, 9, -32763, -1}, {255, 0, 0, 0, 0}};
            func_002952A0(g_mode_reset_word_0042846C->tasks, g_mode_reset_word_0042846C->models,
                          g_mode_reset_word_0042846C->resources, g_mode_reset_word_0042846C->records, leaving,
                          0x8000, 0x10000, 0x200000);
            g_mode_reset_word_0042846C->task = register_tcb(func_00294EE0, 0, 0x8013, 2, 0x10000, D_00426098);
            set_task_callback(task, func_002A28E0);
            break;
        }
        }
        return;
    }
    {
        switch (repeated & 0x50) {
        case 0x10:
            next = (selected - 1 + g_mode_reset_word_0042846C->count) % g_mode_reset_word_0042846C->count;
            break;
        case 0x40:
            next = (selected + 1) % g_mode_reset_word_0042846C->count;
            break;
        default:
            return;
        }
        play_sound(2);
        items[0].id = selected + 5;
        items[0].track = selected + 3;
        items[1].id = next + 5;
        items[1].track = next + 3;
        func_00295080(g_mode_reset_word_0042846C->tasks, g_mode_reset_word_0042846C->models,
                      g_mode_reset_word_0042846C->resources, g_mode_reset_word_0042846C->records, items,
                      0x8000, 0x10000, 0x200000);
        func_00294FB0(g_mode_reset_word_0042846C->cursor, 0, g_mode_reset_word_0042846C->models[0],
                      next + 15);
        g_mode_reset_word_0042846C->selected = next;
    }
}

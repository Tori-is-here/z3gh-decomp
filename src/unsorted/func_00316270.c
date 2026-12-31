#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    u8 unknown_00[6];
    u8 flags;
} DialogState;

typedef struct Dialog {
    u8 unknown_00[0x30];
    DialogState *state;
} Dialog;

typedef struct Task {
    u8 unknown_00[0x30];
    struct Work *work;
} Task;

typedef struct Work {
    void *source;
    u8 *textures;
    void *dialogs[2];
    void *panels[2];
    u8 unknown_18;
    u8 is_panel[2];
    u8 unknown_1B;
    void *node;
} Work;

typedef struct Pad {
    u16 pressed;
    u8 unknown_02[0xB6];
} Pad;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s8 D_00543C20[];
extern Pad D_0058664E[];
extern f32 D_004960D0[];
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern s16 func_00318E30(void *);
extern s8 func_00282AF0(void *);
extern void func_00318FC0(void *);
extern void func_00282B60(void *);
extern s16 func_00318E10(void *);
extern s8 func_00282AE0(void *);
extern s16 func_00282B20(void *);
extern s16 func_00282B10(void *);
extern void func_00318E40(void *, s16);
extern void func_00282B00(void *, s8);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(void *node)
{
    if (node) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
}

extern void func_003158A0(Work *);
extern void func_001F3620(s32, s32);
extern void func_001F3600(s32, s32);
extern void func_00294360(void);
extern s16 D_00578816[], D_0057881A[];
extern void func_00316040(void);
extern void func_003161E0(void);
extern void func_00315D40(void);

void func_00316270(Task *task)
{
    Work *work = task->work;
    s8 *settings = D_00543C20;
    void *nodes[1] = {0};
    s32 pressed;
    s32 i;

    nodes[0] = work->node;
    use_textures(work->textures, 0x2000);
    for (i = 0; i < 1; i++)
        draw_node(nodes[i]);
    func_003158A0(work);
    if (work->is_panel[0]) {
        if (func_00318E30(work->panels[0]) < 4)
            return;
    } else {
        if (func_00282AF0(work->dialogs[0]) < 4)
            return;
        D_00578816[0] = func_00282B20(work->dialogs[0]);
        D_0057881A[0] = func_00282B10(work->dialogs[0]);
    }
    pressed = D_0058664E[0].pressed | D_0058664E[1].pressed;
    if (pressed & 0x1000) {
        if (!work->is_panel[0] && func_00282AF0(work->dialogs[0]) == 5)
            return;
        for (i = 0; i < 2; i++) {
            if (work->is_panel[i])
                func_00318FC0(work->panels[i]);
            else
                func_00282B60(work->dialogs[i]);
            settings[0xE + i] = -1;
        }
        func_001F3620(0x17, 2);
        func_001F3600(10, 0);
        func_00145200(0, 0, D_004960D0[0]);
        if (D_004960D0[0] > 0.0f)
            func_00145040(0, 0, 5, 0);
        func_00294360();
        set_task_callback(task, func_003161E0);
        return;
    }
    if (pressed & 0x300) {
        if (work->is_panel[0]) {
            func_00318FC0(work->panels[0]);
            settings[0xE] = -1;
        } else {
            func_00282B60(work->dialogs[0]);
            settings[0xE] = -2;
        }
        set_task_callback(task, func_00316040);
        return;
    }
    if (work->is_panel[0]) {
        if (func_00318E10(work->panels[0]) != 1)
            return;
    } else {
        if (func_00282AE0(work->dialogs[0]) != 1)
            return;
    }
    if (work->is_panel[1]) {
        func_00318E40(work->panels[1], 4);
    } else {
        DialogState *state = ((Dialog *)work->dialogs[1])->state;

        if (state->flags & 8) {
            state->flags &= ~8;
            func_00282B00(work->dialogs[1], 4);
        }
    }
    set_task_callback(task, func_00315D40);
}

#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Dialog { u8 unknown_00[0x30]; struct { u8 unknown_00[6]; u8 flags; } *state; } Dialog;
typedef struct Work { void *source; u8 *textures; void *left; void *right; void *left_panel; void *right_panel; u8 unknown_18; u8 is_left_panel; u8 is_right_panel; u8 unknown_1B; void *node; } Work;
typedef struct Pad { u16 pressed; u8 unknown_02[0xB6]; } Pad;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s8 D_00543C20[];
extern s16 D_00578818[], D_0057881C[];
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
extern void func_002F08C0(void);
extern s16 func_00282B20(void *);
extern s16 func_00282B10(void *);
extern s32 func_00318F50(void *);
extern void func_00318E40(void *, s16);
extern void func_00282B00(void *, s8);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00315BA0(void);
extern void func_00315A40(void);
extern void func_00316270(void);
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
void func_00315D40(void *task)
{
    Work *work = *(Work **)((u8 *)task + 0x30);
    s8 *settings = D_00543C20;
    void *nodes[1] = {0};
    s32 pressed;
    s32 i;

    nodes[0] = work->node;
    use_textures(work->textures, 0x2000);
    for (i = 0; i < 1; i++)
        draw_node(nodes[i]);
    if (work->is_right_panel) {
        if (func_00318E30(work->right_panel) < 4)
            return;
    } else {
        if (func_00282AF0(work->right) < 4)
            return;
        D_00578818[0] = func_00282B20(work->right);
        D_0057881C[0] = func_00282B10(work->right);
    }
    pressed = D_0058664E[0].pressed | D_0058664E[1].pressed;
    if (pressed & 0x1000) {
        s32 is_confirmed;

        if (work->is_right_panel) {
            func_00318F50(work->right_panel);
            is_confirmed = 1;
        } else {
            if (func_00282AF0(work->right) == 5)
                return;
            ((Dialog *)work->right)->state->flags |= 8;
            is_confirmed = 1;
        }
        if (is_confirmed) {
            if (work->is_left_panel)
                func_00318E40(work->left_panel, 4);
            else
                func_00282B00(work->left, 4);
            set_task_callback(task, func_00316270);
            func_00145200(0, 0, D_004960D0[0]);
            if (D_004960D0[0] > 0.0f)
                func_00145040(0, 0, 5, 0);
        }
        return;
    }
    if (pressed & 0x300) {
        if (work->is_right_panel) {
            func_00318FC0(work->right_panel);
            settings[0xF] = -1;
        } else {
            func_00282B60(work->right);
            settings[0xF] = -2;
        }
        set_task_callback(task, func_00315BA0);
    }
    if (work->is_right_panel) {
        if (func_00318E10(work->right_panel) != 1)
            return;
    } else {
        if (func_00282AE0(work->right) != 1)
            return;
    }
    func_002F08C0();
    set_task_callback(task, func_00315A40);
}

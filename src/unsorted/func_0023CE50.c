#include "m2c_prelude.h"

typedef struct Display {
    s32 unknown_00;
    s32 unknown_04;
    s32 count;
    void *records[3];
    void *frame;
} Display;
typedef struct Task {
    u8 unknown_00[0x30];
    Display *display;
} Task;
typedef struct Panel {
    u8 unknown_0000[0x1110];
    u8 *textures;
} Panel;
typedef struct Scene {
    u8 unknown_0000[0x89B5];
    s8 is_hidden;
} Scene;
extern Scene *g_render_data_base;
extern Panel *D_00427A04;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 func_0021E7B0(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void set_render_dispatch_mode(s32);
extern void render_record_if_active(void *);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_0023CE50(u8 *task)
{
    s32 i;
    void *frame;
    Panel *panel = D_00427A04;
    Display **shown = (Display **)(task + 0x30);
    Display **display = shown;

    if (g_render_data_base->is_hidden == 1) {
        return;
    }
    if (!func_0021E7B0(4)) {
        return;
    }
    use_textures(panel->textures, 0x4010000);
    if ((*shown)->count < 2) {
        return;
    }
    set_render_dispatch_mode(1);
    for (i = 0; i < 3; i++) {
        if ((*shown)->records[i] != 0)
            render_record_if_active((*display)->records[i]);
    }
    frame = (*display)->frame;
    if (frame != 0)
        render_record_if_active(frame);
    set_render_dispatch_mode(0);
}

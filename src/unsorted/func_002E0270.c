#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

extern u8 *g_mode_reset_word_00428500;
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void func_002E6D60(void);
extern void func_002E7FA0(void);
extern void func_002E6B20(void);
extern void func_002E5D10(void);
extern void func_002E5820(void);
static inline void copy_color(u8 *node, void *color)
{
    vu_copy(*(u8 **)(node + 0x30) + 0x50, color);
}

static inline void draw_node(u8 *node, f32 *color)
{
    u8 *scene = g_mode_reset_word_00428500;
    push_render_state_record(0);
    push_render_state_record(0);
    use_textures(*(u8 **)(scene + 0x14), 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (color != 0)
        copy_color(node, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline u8 *first_node(u8 *scene)
{
    return scene + 0xBC;
}

void func_002E0270(void)
{
    u8 *scene = g_mode_reset_word_00428500;
    f32 color[4];
    void (*callback)(void) = *(void (**)(void))(scene + 0x370);
    if (callback == func_002E6D60 || !callback || callback == func_002E7FA0) {
        vu_copy(color, scene + 0x3F0);
        color[3] = 1.0f;
    } else if (callback == func_002E6B20 || callback == func_002E5D10) {
        vu_copy(color, scene + 0x3F0);
        color[3] = 1.0f - *(f32 *)(scene + 0x3D0) / 25.0f;
        if (color[3] <= 0.0f)
            color[3] = 0.0f;
    } else if (callback == func_002E5820) {
        vu_copy(color, scene + 0x3F0);
        color[3] = (*(f32 *)(scene + 0x3D0) - 60.0f) / 25.0f;
        if (!(color[3] < 1.0f)) {
            color[3] = 1.0f;
            *(void (**)(void))(scene + 0x370) = func_002E6D60;
        }
        if (color[3] < 0.0f)
            color[3] = 0.0f;
    }
    draw_node(*(u8 **)first_node(scene), color);
    draw_node(*(u8 **)(scene + 0xC0), 0);
}

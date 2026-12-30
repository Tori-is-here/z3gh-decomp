#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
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
extern void apply_render_position_vector(f32 *);
extern u8 *D_00428504;
extern f32 D_0042803C;
extern void func_002E0270(void);
extern void func_002E5830(void);
extern void func_002E5D10(void);
extern void func_002E45C0(void);
extern void func_002E5820(void);
typedef void (*Callback)(void);
#define F(o) (*(f32 *)(scene + (o)))
#define CALLBACK (*(Callback *)(scene + 0x370))
static inline void apply_position(void * position)
{
    if (position)
        apply_render_position_vector(position);
}
static inline void draw_node(u8 *node, f32 *position)
{
    u8 *scene = g_mode_reset_word_00428500;
    push_render_state_record(0);
    push_render_state_record(0);
    apply_position(position);
    use_textures(*(u8 **)(scene + 0x14), 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    pop_render_state_record();
}
static inline void place_speech(u8 *node)
{
    vu_copy(D_00428504 + 0x40, *(u8 **)(node + 0x30) + 0x20);
}
void func_002E2550(void)
{
    u8 *scene = g_mode_reset_word_00428500;
    F(0x3BC) += D_0042803C;
    if (!(F(0x3BC) < 60.0f)) {
        draw_node(*(u8 **)(scene + 0x40), 0);
        func_002E0270();
    } else {
        f32 position[4] = {0};
        position[1] = 167.0f * F(0x3BC) / 30.0f;
        position[0] = -52.0f * F(0x3BC) / 30.0f;
        draw_node(*(u8 **)(scene + 0x274), position);
    }
    scene = g_mode_reset_word_00428500;
    if (CALLBACK != func_002E5830 && CALLBACK != func_002E5D10 && CALLBACK != func_002E45C0 && CALLBACK != func_002E5820) {
        place_speech(*(u8 **)(scene + 0x40));
    } else if (CALLBACK == func_002E5820 && !(F(0x3BC) < 60.0f)) {
        place_speech(*(u8 **)(scene + 0x40));
    } else {
        place_speech(*(u8 **)(scene + 0x274));
        *(f32 *)(*(u8 **)(*(u8 **)(scene + 0x40) + 0x30) + 0x24) += 20.0f;
    }
}

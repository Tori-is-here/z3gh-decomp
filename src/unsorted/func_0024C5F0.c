#include "m2c_prelude.h"
#include "character_component_state.h"
#include "resource_translation_context.h"
#include "scene_effect_template_init.h"

typedef struct MotionEffectState {
    u8 unknown_00[8];
    const void *motion;
    u8 unknown_0c[0x10];
    u32 template_block;
} MotionEffectState;

extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *D_004D27C0[];
extern void func_001F6BE0(u8 *);
extern void func_001F6B60(void *);

void func_0024C5F0(void *record)
{
    MotionEffectState *effect = (MotionEffectState *)((u8 *)record + 0x30);
    const void *header = *(const void **)((u8 *)D_004D27C0[0] + 0x1c);
    if (header != 0) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        set_resource_translation_context(header, 0x02001000);
    }
    store_effect_template_block_index(effect->template_block);
    copy_masked_effect_rows_from_block(0);
    store_effect_template_block_index(0);
    func_001F6BE0((u8 *)record);
    process_resource_transform_object(effect->motion);
    func_001F6B60(record);
}

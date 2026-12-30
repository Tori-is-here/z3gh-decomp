#include "m2c_prelude.h"
#include "vu_inline.h"
void *memcpy_001256A0(void *, const void *, s32);
extern u8 D_0044AAB8[], D_0044AAF8[];
void set_resource_translation_context(u8 *, s32);
void store_effect_template_block_index(s32);
void copy_masked_effect_rows_from_block(u8 *);
u8 *get_current_collision_scene_record(void);
s32 exchange_render_packed_color_word(s32);
void set_render_alpha_factor(f32);
void update_render_state_words(s32,s32,s32,s32,s32);
void process_transform_matrix_descriptor(const void *);
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern u8 *D_0042823C;
extern union { u128 quad; f32 lanes[4]; } D_004D2790;
typedef struct Resource { u8 pad[0xA4]; u8 *context; } Resource;
typedef struct Entry { s32 pad; Resource *resource; u8 rest[0x1C]; } Entry;
typedef struct Globals { u8 pad[0x34]; Entry *entries; } Globals;
extern Globals g_scene_resource_context_clear_target[];
extern s32 D_004D27E0[];
typedef struct Descriptor { s32 pad; void *transform; s32 pad2[2]; void *block; } Descriptor;
typedef struct Object { u8 pad[0x10]; Descriptor *descriptor; u8 pad2[0xC]; s32 flags; u8 pad3[0xC]; s32 scene; } Object;
void func_001F60F0(Object *arg0)
{
    u8 *resource;
    void *block;
    s32 entry_index;
    u8 *descriptor = ((u8 *)arg0) + 0x30;
    if (arg0->scene) {
        memcpy_001256A0(D_0044AAB8, descriptor + 0x10, 0x10);
        memcpy_001256A0(D_0044AAF8, descriptor + 0x20, 0x10);
    }
    entry_index = *D_004D27E0;
    resource = ((Globals *)g_scene_resource_context_clear_target)->entries[entry_index].resource->context;
    if (resource != 0) {
        D_00427EB8 = 1;
        set_resource_translation_context(resource, 0x02002000);
    }
    block = arg0->descriptor->block;
    if (*((s32 *)block) != 0) {
        store_effect_template_block_index(*((s16 *)(((u8 *)block) + 0xE)));
        copy_masked_effect_rows_from_block(0);
        store_effect_template_block_index(0);
    }
    {
        u32 flags = arg0->flags;
        if (flags & 0x800 || flags & 0x8000) {
            if (arg0->scene) {
                vu_copy(&D_004D2790, get_current_collision_scene_record());
                D_004D2790.lanes[3] = 1.0f;
                D_0042823C = (u8 *)(&D_004D2790);
            }
            if (!(*((f32 *)(D_00428160 + 0x896C)) <= 0.0f)) {
                exchange_render_packed_color_word(*((s32 *)(D_00428160 + 0x8968)));
                set_render_alpha_factor(*((f32 *)(D_00428160 + 0x896C)));
                update_render_state_words(0x8000, 0, 0, 0x8000, 0);
            }
        }
    }
    process_transform_matrix_descriptor(arg0->descriptor->transform);
    {
        u32 flags = arg0->flags;
        if (flags & 0x800 || flags & 0x8000) {
            D_0042823C = 0;
            if (!(*((f32 *)(D_00428160 + 0x896C)) <= 0.0f)) {
                update_render_state_words(0, 0x8000, 0, 0, 0);
            }
        }
    }
}

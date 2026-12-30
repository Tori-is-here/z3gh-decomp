#include "m2c_prelude.h"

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
typedef struct Node { u8 unknown_00[0x1C]; s8 color[4]; } Node;
typedef struct Source { u8 unknown_00[0x14]; void **nodes; u32 unknown_18; void **records; } Source;
typedef struct Panel { Node *node; u8 unknown_04[0x50]; void *first; void *second; s32 unknown_5C; void *third; u8 unknown_64[0x190]; } Panel;
typedef struct Work { u8 unknown_0000[0x10FC]; void *first; void *second; s32 unknown_1104; void *description; void *descriptor; u8 *textures; Source *source; } Work;
extern Work *D_00427A04;
extern u8 D_00541CE0[][100];
extern s32 find_character_animation_scale_key_index(void *);
extern u8 *func_0021EC40(u32);
extern void set_record_word_0x38_to_minus_one(void *);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void *build_render_node_from_source(void *, f32);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void *initialize_resource_descriptor(void *, void *);
void func_00243A40(void *character, s32 state)
{
    s32 slot = find_character_animation_scale_key_index(character);
    Work *work = D_00427A04;
    Panel *panel = (Panel *)(D_00541CE0[slot] + 0x210);

    *(s32 *)(func_0021EC40((u32)character) + 0x24) = 0;
    use_textures(work->textures, 0x4010000);
    switch (state) {
    case 3:
        if (work->descriptor == 0)
            work->descriptor = initialize_resource_descriptor(work->description, 0);
        if (panel->first)
            set_record_word_0x38_to_minus_one(panel->first);
        panel->first = create_ordered_resource_record_with_children(work->first, 0, 0);
        if (panel->second)
            set_record_word_0x38_to_minus_one(panel->second);
        panel->second = create_ordered_resource_record_with_children(work->second, 0, 0);
        panel->third = build_render_node_from_source(work->source->nodes[(slot & 1) + 29], 0.0f);
        break;
    case 0:
    case 2:
    default:
        build_render_record_from_timeline(work->source->records[slot & 1], panel->node, 0.0f);
        panel->node->color[0] = 0;
        panel->node->color[1] = 0;
        panel->node->color[2] = 0;
        panel->node->color[3] = 0x78;
        break;
    }
}

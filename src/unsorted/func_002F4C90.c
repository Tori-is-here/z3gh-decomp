#include "m2c_prelude.h"
typedef struct Node Node;

typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width;
    s16 height;
} Texture;

typedef struct Resource {
    u8 unknown_00[0x1C];
    void **table;
} Resource;

typedef struct Choice {
    u8 unknown_00;
    s8 row;
    s8 column;
} Choice;

typedef struct Panel {
    s32 character;
    Node *node;
    u8 unknown_08[4];
    s32 state;
    u8 unknown_10[8];
    Choice *choice;
    u8 unknown_1C[0xC];
    s32 widths[4];
    s32 heights[4];
    s32 costume;
    Texture *texture;
    Resource *resource;
    u8 *textures;
} Panel;

extern Panel *D_00428538;
extern u8 *g_render_data_base;
extern s8 D_00410690[];
extern s8 D_004960D9[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern Node *acquire_render_record_node(void *, f32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_node_graph(Node *, s32);
extern void reset_character_audio_resource_request_state(void *);
extern void begin_character_audio_resource_transition(void *, s32, s32, s32);

static inline void use_textures(u8 *textures, s32 context)
{
    D_004282F8 = textures;
    D_00428300 = context;
    D_004282FC = 0;
    set_resource_translation_context(textures, context);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void show(s32 row, s32 column, s32 state)
{
    Panel *panel = D_00428538;
    s32 index;

    if ((s32)panel->node != 0) {
        collect_render_node_graph(panel->node, 1);
        panel->node = 0;
    }
    index = column + row * 8;
    if (0.75f * panel->widths[column] < panel->texture->width ||
        0.75f * panel->heights[column] < panel->texture->height)
        index += 4;
    panel->node = acquire_render_record_node(panel->resource->table[D_00410690[index] + state], 0.0f);
    use_textures(panel->textures, 0x5000000);
    advance_render_animation_node(panel->node, 0.0f);
}

void func_002F4C90(void)
{
    u8 *scene = g_render_data_base;
    Panel *panel = D_00428538;

    panel->state = 1;
    show(panel->choice->row, panel->choice->column, panel->state);
    if (D_004960D9[0] == 1)
        return;
    reset_character_audio_resource_request_state(scene + 0x604);
    begin_character_audio_resource_transition(scene + 0x604, panel->character + 0x6E, panel->costume, -1);
}

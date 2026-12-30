#include "m2c_prelude.h"
#include "task_callback.h"
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(void *, s32);
extern void *acquire_render_record_node(void *, f32);
extern void *build_render_node_from_source(void *, f32);
extern f32 D_004960D0[];
extern f32 D_0042803C;
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_002BE990(void *, s32, s32);
extern void func_002862C0(void *);
extern void func_002809D0(void *);
typedef struct Pack { u8 unknown_00[0x14]; void **models; u8 unknown_18[4]; void **textures; } Pack;
typedef struct State { u8 unknown_00[8]; Pack *pack; u8 *textures; } State;
typedef struct Marker { u8 unknown_00[0x10]; f32 time; } Marker;
typedef struct Panel { s8 state, mode, unknown_02[2]; s8 player, choice; s8 unknown_06; u8 enabled; u8 unknown_08[3]; s8 next; u8 unknown_0C[0x20]; void *child, *window; u8 unknown_34[4]; void *nodes_38[3]; Marker *marker; void *node_48; u8 unknown_4C[4]; void *frame; f32 time; } Panel;
extern State *g_mode_reset_word_004283B0;
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline void play_sound(s32 channel, s32 track)
{
    func_00145200(channel, 0, *D_004960D0);
    if (*D_004960D0 > 0.0f)
        func_00145040(channel, 0, track, 0);
}
static inline void set_frame(Panel *panel, s32 mode, s32 number)
{
    State *state = g_mode_reset_word_004283B0;
    if (panel->mode != 1)
        return;
    panel->mode = mode;
    use_textures(state->textures, 0x3000);
    if (panel->frame)
        collect_render_node_graph(panel->frame, 1);
    panel->frame = build_render_node_from_source(state->pack->models[number], 0.0f);
}
static inline void set_nodes(Panel *panel)
{
    State *state = g_mode_reset_word_004283B0;
    void **nodes[4] = {0};
    nodes[0] = &panel->nodes_38[0];
    nodes[1] = &panel->nodes_38[1];
    nodes[2] = &panel->nodes_38[2];
    nodes[3] = &panel->node_48;
    {
    s16 numbers[4][2] = {{2, 5}, {8, 11}, {38, 42}, {31, 34}};
    s32 i;
    use_textures(state->textures, 0x3000);
    for (i = 0; i < 4; i++) {
        if (*nodes[i])
            collect_render_node_graph(*nodes[i], 1);
        *nodes[i] = acquire_render_record_node(state->pack->textures[numbers[i][panel->enabled]], 0.0f);
    }
    }
}
void func_00282E40(u8 *task)
{
    Panel *panel = *(Panel **)(task + 0x30);
    set_nodes(panel);
    set_frame(panel, 2, panel->enabled ? 2 : 3);
    play_sound(1, 9);
    if (panel->window)
        func_002BE990(panel->window, panel->player, panel->choice);
    if (panel->child)
        func_002862C0(panel->child);
    panel->time = 60.0f;
    panel->marker->time = D_0042803C;
    panel->state = 7;
    panel->next = 2;
    set_task_callback(task, func_002809D0);
}

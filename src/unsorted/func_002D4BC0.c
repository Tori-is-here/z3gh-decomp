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
typedef struct Node { u8 unknown_00[0x2C]; struct Node *next; } Node;
typedef struct State { u8 unknown_00[8]; f32 time; } State;
typedef struct Panel { State *state; Node *rows[3]; Node *gauge; } Panel;
typedef struct Result {
    u8 unknown_00[0xC8]; s32 kind; s32 unknown_CC; s32 score; s32 combo; s32 damage; s32 bonus; f32 maximum; f32 current;
} Result;
typedef struct Format { f32 label; s32 has_time; s32 has_number; } Format;
typedef struct Lines { s32 unknown_00; s32 kinds[3]; } Lines;
typedef struct Globals { u8 unknown_0000[0x1110]; u8 *textures; } Globals;
extern Globals *D_00427A04;
extern Lines D_00426780[];
extern Format D_00426860[];
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void set_render_record_value(Node *, s32, f32);
extern void update_render_animation_node(Node *);
static inline f32 get_number(Result *result, s32 kind)
{
    switch (kind) {
    case 0:
    case 1:
        return result->score < 0 ? -result->score : result->score;
    case 2:
    case 3:
    case 4:
        return result->combo < 0 ? -result->combo : result->combo;
    case 6:
    case 7:
        return result->damage < 0 ? -result->damage : result->damage;
    case 8:
    case 9:
        return result->bonus < 0 ? -result->bonus : result->bonus;
    }
    return 0.0f;
}
static inline f32 get_percentage(Result *result)
{
    return result->maximum > 0.0f ? 100.0f * (result->current / result->maximum) : 100.0f;
}
void func_002D4BC0(Panel *panel, Result *result, s32 mode)
{
    State *state = panel->state;
    s32 number = result->kind;
    s32 i;

    use_textures(D_00427A04->textures, 0x4010000);
    for (i = 0; i < 3; i++) {
        Node *node = panel->rows[i];
        s32 kind;

        if (node == 0)
            continue;
        kind = D_00426780[number].kinds[i];
        push_render_state_record(0);
        set_render_record_value(node, 0, i);
        node = node->next;
        if (mode != 2) {
            set_render_record_value(node, 0, state->time);
            node = node->next;
        }
        if (kind == 12) {
            set_render_record_value(node, 0, state->time);
            set_render_record_value(node->next, 0, state->time);
            node = node->next;
        } else {
            set_render_record_value(node, 0, D_00426860[kind].label);
        }
        node = node->next;
        if (D_00426860[kind].has_time != -1) {
            set_render_record_value(node, 0, mode == 2 ? state->time : 0.0f);
            node = node->next;
        }
        if (D_00426860[kind].has_number != -1)
            set_render_record_value(node, 1, get_number(result, kind));
        update_render_animation_node(panel->rows[i]);
        pop_render_state_record();
    }
    if (panel->gauge != 0) {
        Node *node = panel->gauge;

        if (mode != 2) {
            set_render_record_value(node, 0, state->time);
            node = panel->gauge->next;
        }
        set_render_record_value(node, 1, get_percentage(result));
        update_render_animation_node(panel->gauge);
    }
}

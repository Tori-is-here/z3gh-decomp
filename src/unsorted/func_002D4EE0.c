#include "m2c_prelude.h"

extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(s32 flags, u8 *textures)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

typedef struct Node {
    u8 unknown_00[0x2C];
    struct Node *next;
} Node;

typedef struct Panel {
    void *state;
    Node *rows[3];
    Node *gauge;
} Panel;

typedef struct Result {
    u8 unknown_00[0xC8];
    s32 kind;
    s32 flags;
    s32 score;
    s32 combo;
    s32 damage;
    s32 bonus;
    f32 maximum;
    f32 current;
} Result;

typedef struct Format {
    f32 label;
    s32 timeline;
    s32 number;
} Format;

typedef struct Lines {
    s32 unknown_00;
    s32 kinds[3];
} Lines;

typedef struct Layout {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **timelines;
} Layout;

typedef struct Globals {
    u8 unknown_0000[0x1110];
    u8 *textures;
    Layout *layout;
} Globals;

extern Globals *D_00427A04;
extern Lines D_00426780[];
extern Format D_00426860[];
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void collect_render_node_graph(Node *, s32);
extern Node *build_render_node_from_source(void *, f32);
extern Node *acquire_render_record_node(void *, f32);
extern void func_002D4BC0(Panel *, Result *, s32);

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

void func_002D4EE0(Panel *panel, Result *result, s32 side, u32 mode)
{
    Globals *globals;
    s32 i;
    s32 kind;
    Node *node;
    Node **target;
    s32 number = result->kind;

    globals = D_00427A04;
    for (i = 0; i < 3; i++) {
        if (panel->rows[i]) {
            collect_render_node_graph(panel->rows[i], 1);
            panel->rows[i] = 0;
        }
    }

    if (panel->gauge) {
        collect_render_node_graph(panel->gauge, 1);
        panel->gauge = 0;
    }
    use_textures(0x4010000, globals->textures);
    side &= 1;
    for (i = 0; i < 3; i++) {
        kind = D_00426780[number].kinds[i];
        if (kind != -1) {
            s32 source;

            push_render_state_record(0);
            panel->rows[i] = build_render_node_from_source((&globals->layout->sources[side])[10], i);
            node = panel->rows[i];
            if (mode) {
                if (mode == 1) {
                    node->next = build_render_node_from_source(globals->layout->sources[13], 0.0f);
                    node = node->next;
                }
            } else {
                node->next = build_render_node_from_source(globals->layout->sources[12], 0.0f);
                node = node->next;
            }
            if (kind == 12) {
                node->next = build_render_node_from_source((&globals->layout->sources[side])[22], 0.0f);
                node = node->next;
            } else
                node->next = build_render_node_from_source((&globals->layout->sources[side])[14],
                                                           D_00426860[kind].label);
            node = node->next;
            if (D_00426860[kind].timeline != -1) {
                node->next = acquire_render_record_node(
                    (&globals->layout->timelines[side])[D_00426860[kind].timeline], 0.0f);
                node = node->next;
            }
            source = D_00426860[kind].number;
            if (D_00426860[kind].number != -1)
                node->next = build_render_node_from_source((&globals->layout->sources[side])[source],
                                                           get_number(result, kind));
            pop_render_state_record();
        }
    }

    if (!(result->flags & 0x20040000)) {
        push_render_state_record(0);
        if (!mode) {
            panel->gauge = build_render_node_from_source(globals->layout->sources[12], 0.0f);
            target = &panel->gauge->next;
        } else if (mode == 1) {
            panel->gauge = build_render_node_from_source(globals->layout->sources[13], 0.0f);
            target = &panel->gauge->next;
        } else {
            target = &panel->gauge;
        }
        *target = build_render_node_from_source(
            (&globals->layout->sources[side])[20],
            result->maximum > 0.0f ? result->current / result->maximum * 100.0f : 100.0f);
        pop_render_state_record();
    }
    func_002D4BC0(panel, result, mode);
}

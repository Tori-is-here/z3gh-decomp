#include "m2c_prelude.h"

typedef struct Task Task;

typedef struct RenderNode {
    u8 unknown_00[0x30];
    void *payload;
} RenderNode;

typedef struct Nodes {
    s32 unknown_00;
    RenderNode *primary;
    RenderNode *banner;
    RenderNode *pictures[2];
    RenderNode *overlays[2];
    RenderNode *transitions[2];
    RenderNode *winner;
    s32 unknown_28;
    RenderNode *extras[2];
} Nodes;

typedef struct Result {
    Task *render_task;
    s32 phase;
    s32 changing_sides;
    f32 time;
    f32 unknown_10;
    f32 duration;
    f32 side_times[2];
    f32 unknown_20[2];
    f32 scores[2];
    s16 variants[2];
    s16 characters[2];
} Result;

struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(Task *);
    u8 unknown_20[0x10];

    union {
        Result result;
        Nodes nodes;
    } work;
};

typedef struct Assets {
    u8 unknown_00[0x14];
    void **sources;
} Assets;

typedef struct Files {
    u8 unknown_0000[0x10EC];
    void *textures;
    s32 unknown_10F0;
    Assets *assets;
} Files;

typedef struct Render {
    u8 unknown_0000[0x892C];
    s32 is_paused;
} Render;

extern Files *D_00427A04;
extern Render *g_render_data_base;
extern f32 D_00428304;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(void *, s32);
extern void advance_render_animation_node(RenderNode *, f32);
extern void set_render_record_value(RenderNode *, s32, f32);
extern void update_render_animation_node(RenderNode *);
extern void collect_render_node_graph(RenderNode *, s32);
extern RenderNode *build_render_node_from_source(void *, f32);
extern s32 find_character_animation_scale_key_index(s32);
extern RenderNode *func_0025E760(RenderNode *, s32);
extern void func_00258F00(void *, s32);
extern void func_0025B780(Task *);
extern void func_0025BC10(Task *);

static inline s32 is_paused(void)
{
    return g_render_data_base != 0 ? g_render_data_base->is_paused : 0;
}

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void set_callback(Task *task, void (*callback)(Task *))
{
    task->callback = callback == 0 ? 0 : callback;
}

/* Runs the first part of the result screen and starts the next one when its time is over. */
void func_0025BF40(Task *task)
{
    Files *files = D_00427A04;
    Result *result = &task->work.result;
    Nodes *nodes = &result->render_task->work.nodes;
    s32 side;

    if (is_paused())
        return;
    result->time += D_00428304;
    use_textures(files->textures, 0x4000000);
    advance_render_animation_node(nodes->banner, 1.0f);
    set_render_record_value(nodes->primary, 1, result->time);
    update_render_animation_node(nodes->primary);
    for (side = 0; side < 2; side++) {
        RenderNode *found;

        if (find_character_animation_scale_key_index(result->characters[side]) & 1)
            found = func_0025E760(nodes->primary, 0xF);
        else
            found = func_0025E760(nodes->primary, 0xE);
        if (found != 0)
            func_00258F00(found->payload, result->characters[side]);
    }
    for (side = 0; side < 2; side++) {
        s32 kind = find_character_animation_scale_key_index(result->characters[side]);

        if (result->changing_sides & (1 << side)) {
            result->side_times[side] += D_00428304;
            if (result->side_times[side] >= 10.0f) {
                result->changing_sides ^= 1 << side;
                result->side_times[side] = 0.0f;
                set_render_record_value(nodes->transitions[side], 1, 0.0f);
                collect_render_node_graph(nodes->overlays[side], 1);
                nodes->overlays[side] = 0;
                if (result->variants[side] == 3) {
                    collect_render_node_graph(nodes->pictures[side], 1);
                    nodes->pictures[side] = 0;
                    nodes->pictures[side] =
                        build_render_node_from_source(files->assets->sources[(kind & 1) + 0x78], 0.0f);
                } else {
                    nodes->overlays[side] = build_render_node_from_source(
                        files->assets->sources[result->variants[side] + (kind & 1) * 3 + 0x7C], 0.0f);
                    set_render_record_value(nodes->pictures[side], 1, 0.0f);
                    update_render_animation_node(nodes->pictures[side]);
                }
            } else {
                advance_render_animation_node(nodes->transitions[side], 1.0f);
            }
        } else {
            advance_render_animation_node(nodes->pictures[side], 1.0f);
            if (nodes->overlays[side] != 0)
                advance_render_animation_node(nodes->overlays[side], 1.0f);
        }
        if (nodes->extras[side] != 0)
            advance_render_animation_node(nodes->extras[side], 1.0f);
    }
    if (result->time >= result->duration) {
        result->time = 0.0f;
        result->phase = 2;
        set_callback(task, func_0025BC10);
        set_callback(result->render_task, func_0025B780);
        for (side = 0; side < 2; side++) {
            s32 kind;

            result->side_times[side] = 0.0f;
            kind = find_character_animation_scale_key_index(result->characters[side]);
            if (nodes->overlays[side] != 0) {
                collect_render_node_graph(nodes->overlays[side], 1);
                collect_render_node_graph(nodes->pictures[side], 1);
                nodes->overlays[side] = 0;
                nodes->pictures[side] = 0;
                nodes->pictures[side] =
                    build_render_node_from_source(files->assets->sources[(kind & 1) + 0x78], 0.0f);
            }
            set_render_record_value(nodes->transitions[side], 1, 0.0f);
            update_render_animation_node(nodes->transitions[side]);
        }
        if (result->scores[0] >= result->scores[1]) {
            s32 kind = find_character_animation_scale_key_index(result->characters[0]) & 1;

            nodes->winner = build_render_node_from_source(files->assets->sources[kind + 0x74], 0.0f);
        } else {
            s32 kind = find_character_animation_scale_key_index(result->characters[1]) & 1;

            nodes->winner = build_render_node_from_source(files->assets->sources[kind + 0x76], 0.0f);
        }
        set_render_record_value(nodes->banner, 1, 240.0f);
        update_render_animation_node(nodes->banner);
    }
}

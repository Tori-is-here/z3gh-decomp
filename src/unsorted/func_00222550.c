#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Text {
    f32 x, y, z, w;
    Vector4 color;
    f32 unknown_20[2];
    f32 scale[2];
    u32 flags;
    s16 character, unknown_36;
    u8 unknown_38[8];
} Text;

typedef struct RenderRecord {
    f32 angle;
    u32 flags;
    s32 blend;
    u32 clip;
    u8 *resource;
    s32 resource_flags;
    s16 resource_id, resource_group;
    u8 red, green, blue, alpha;
    Vector4 position;
    f32 left, top, right, bottom;
    f32 min_u, min_v, max_u, max_v;
    Vector4 color;
} RenderRecord;

typedef struct Timelines {
    u8 unknown_00[0x14];
    void **graphs;
    u8 unknown_18[4];
    void **items;
} Timelines;

typedef struct Runtime {
    u8 unknown_0000[0x10B0];
    s32 flags;
    u8 unknown_10B4[0xC];
    s16 player;
    s16 profile;
    u8 unknown_10C4[0x88];
    void *characters[2];
    u8 unknown_1154[0x10];
    void *archive;
    Timelines *timelines;
} Runtime;

typedef struct Panel {
    u8 unknown_00[4];
    s32 action;
    u8 unknown_08[2];
    s16 cursor;
    u8 unknown_0C[8];
    s32 top;
    s32 count;
    f32 time;
    u8 unknown_20[0x10];
    f32 x, y;
} Panel;

extern Runtime *D_00427A04;
extern void *D_004282F8;
extern u32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s32 D_00541894[];
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void build_render_record_from_timeline(void *, f32, void *);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern s32 find_character_animation_scale_key_index(s32);
extern s32 func_001C87B0(s32, s32);
extern s32 func_0021EA90(s32);
extern void func_0021FC80(f32, f32, s32);
extern void func_002208B0(void);
extern void func_00220D60(Panel *);
extern void func_00221DF0(Panel *);
extern void func_00222230(Panel *);
extern void func_00228C70(Panel *);
extern void func_00243690(Text *, s32, void *, s32);
extern f32 func_002583C0(void *, Text *);
extern f32 func_00258650(void *, Text *);
extern f32 func_002588F0(void *, Text *);
extern f32 func_00258A30(void *, Text *);
extern void *memset(void *, s32, u32);
extern void pop_render_state_record(void);
extern void push_render_state_record(const void *);
extern void render_record_if_active(void *);
extern void scale_vector4(void *, const void *, f32);
extern void set_render_dispatch_mode(s32);
extern void set_resource_translation_context(void *, s32);

static inline s32 get_player(Runtime *runtime)
{
    s16 player;

    if (runtime->profile != -1)
        player = runtime->profile;
    else
        player = runtime->player;
    return player;
}

static inline void use_textures(void *archive, s32 flags)
{
    D_004282F8 = archive;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(archive, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void build_record(Runtime *runtime, RenderRecord *record, s32 index)
{
    push_render_state_record(NULL);
    build_render_record_from_timeline(runtime->timelines->items[index], 0.0f, record);
    pop_render_state_record();
}

static inline void draw_shade(f32 alpha)
{
    Vector4 color = {0.0f, 0.0f, 0.0f, 0.4f};

    if (alpha < 0.0f)
        alpha = 0.0f;
    if (!(alpha <= 1.0f))
        alpha = 1.0f;
    color.v[3] *= alpha;
    emit_tiled_quad_packet(0.0f, 0x902, &color, -1, 0x44, 0);
}

static inline void set_color(Text *text, f32 red, f32 green, f32 blue, f32 alpha)
{
    text->color.v[0] = red;
    text->color.v[1] = green;
    text->color.v[2] = blue;
    text->color.v[3] = alpha;
}

static inline void dim_color(Text *text)
{
    Vector4 color;

    scale_vector4(&color, &text->color, 0.5f);
    vu_copy(&text->color, &color);
}

static inline f32 blend(f32 from, f32 to, f32 ratio)
{
    return from + (to - from) * ratio;
}

void func_00222550(Panel *panel)
{
    Runtime *runtime;
    RenderRecord record;
    Text text;
    s32 player;
    s32 i;

    if (D_00541894[0] == 1) {
        func_00220D60(panel);
        return;
    }
    runtime = D_00427A04;
    player = get_player(runtime);
    find_character_animation_scale_key_index(player);
    set_render_dispatch_mode(1);
    switch (panel->action) {
    case 4:
        use_textures(runtime->archive, 0x4040000);
        func_0021FC80(550.0f, 410.0f, 0);
        set_render_dispatch_mode(0);
        push_render_state_record(NULL);
        build_and_dispatch_render_records_from_source_graph(runtime->timelines->graphs[0], 1, panel->time);
        pop_render_state_record();
        set_render_dispatch_mode(1);
        build_record(runtime, &record, 17);
        for (i = 0; i < 6; i++) {
            render_record_if_active(&record);
            record.position.v[1] += 56.0f;
        }
        i = func_0021EA90(player) == 0 ? 2 : 3;
        build_record(runtime, &record, i);
        record.position.v[1] -= 205.0f + record.top - 5.0f;
        render_record_if_active(&record);
        if (panel->count == 0) {
            memset(&text, 0, sizeof(Text));
            text.x = 66.0f;
            text.y = 76.0f;
            text.character = 0;
            text.unknown_36 = 0;
            text.z = 0.0f;
            text.w = 1.0f;
            set_color(&text, 1.0f, 1.0f, 1.0f, 1.0f);
            text.flags = 8;
            func_00258A30(runtime->characters[player], &text);
        } else {
            s32 row;
            s32 offset;

            for (row = 0, offset = 0; row < panel->count && row < 6; offset++) {
                f32 y;
                s32 index;
                s32 kind;

                set_render_dispatch_mode(0);
                set_render_dispatch_mode(1);
                y = 75.0f + 56.0f * row;
                if (panel->count < 7) {
                    index = offset;
                } else {
                    index = panel->top + offset;
                    if (index >= panel->count)
                        index -= panel->count;
                }
                memset(&text, 0, sizeof(Text));
                func_00243690(&text, player, runtime->characters[player], index);
                if (panel->cursor == row) {
                    set_color(&text, 1.0f, 0.6f, 0.2f, 1.0f);
                    use_textures(runtime->archive, 0x4040000);
                    build_record(runtime, &record, 27);
                    record.position.v[1] += 56.0f * row;
                    render_record_if_active(&record);
                } else {
                    set_color(&text, 1.0f, 1.0f, 1.0f, 1.0f);
                }
                kind = func_001C87B0(player, text.character);
                switch (kind) {
                case 0:
                    continue;
                case 1:
                    dim_color(&text);
                    break;
                }
                text.x = 66.0f;
                text.y = 76.0f + 56.0f * offset;
                text.flags = 8;
                func_00258A30(runtime->characters[player], &text);
                set_color(&text, 1.0f, 1.0f, 1.0f, 1.0f);
                if (kind == 1)
                    dim_color(&text);
                text.x = 56.0f;
                text.y += 26.0f;
                text.flags = 8;
                func_002588F0(runtime->characters[player], &text);
                text.flags = 9;
                text.x = 520.0f;
                set_color(&text, 1.0f, 1.0f, 1.0f, 1.0f);
                text.y = y;
                func_00258650(runtime->characters[player], &text);
                text.x = 56.0f;
                text.y = y;
                text.z = 0.0f;
                text.w = 1.0f;
                set_color(&text, 1.0f, 1.0f, 1.0f, 1.0f);
                text.scale[0] = 0.68f;
                text.scale[1] = 0.68f;
                text.flags = 0x6A;
                func_002583C0(runtime->characters[player], &text);
                row++;
            }
        }
        set_render_dispatch_mode(0);
        set_render_dispatch_mode(1);
        func_00222230(panel);
        func_00221DF0(panel);
        func_002208B0();
        if (runtime->flags & 2) {
            draw_shade(1.0f);
            func_00228C70(panel);
        }
        break;
    default: {
        f32 width;
        f32 height;

        if (panel->action == 3) {
            width = blend(panel->x, 550.0f, panel->time / 8.0f);
            height = blend(panel->y, 410.0f, panel->time / 8.0f);
        } else {
            width = blend(panel->x, 550.0f, (8.0f - panel->time) / 8.0f);
            height = blend(panel->y, 410.0f, (8.0f - panel->time) / 8.0f);
        }
        func_0021FC80(width, height, 0);
        if (runtime->flags & 2) {
            draw_shade(1.0f);
            func_00228C70(panel);
        }
        break;
    }
    }
    set_render_dispatch_mode(0);
}

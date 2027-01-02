#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Style {
    Vector4 color;
    u8 red, green, blue, alpha;
    s32 unknown_14;
    u32 flags;
    f32 x, y;
    u8 unknown_24[12];
} Style;

typedef struct Skill {
    u8 unknown_00[8];
    s32 flags;
    u16 buttons;
    u8 unknown_0E[0x12];
    s32 options;
} Skill;

typedef struct Cards {
    Skill *skills[16];
    u16 usable, limited, marked, flags;
    u16 character;
    u8 unknown_4A[6];
} Cards;

typedef struct Decks {
    s32 unknown_00, player, count;
    Cards *entries;
} Decks;

typedef struct Browser {
    u8 unknown_00[0x28];
    Decks *decks;
    s32 selected, deck_count, slot;
} Browser;

typedef struct Character {
    u8 unknown_00[0x10];
    s16 kind;
} Character;

typedef struct PositionSample {
    Vector4 position;
    f32 unknown_10[4];
} PositionSample;

typedef struct Names {
    u8 unknown_00[8];
    s16 *items;
} Names;

typedef struct Font {
    u8 unknown_00[8];
    Names **names;
} Font;

typedef struct Text {
    f32 x, y, z, w;
    Vector4 color;
    f32 unknown_20[2];
    f32 scale[2];
    u32 flags;
    s16 character, unknown_36;
    u8 unknown_38[4];
    s8 icon;
    u8 unknown_3D[3];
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
    Font *characters[2];
    u8 unknown_1154[0x10];
    void *archive;
    Timelines *timelines;
} Runtime;

typedef struct Player {
    u8 unknown_0000[0x2030];
} Player;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Player players[2];
} RenderData;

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
extern RenderData *g_render_data_base;
extern void *D_004282F8;
extern u32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s32 D_00428298;
extern Browser D_00541870;
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void *build_render_node_from_source(void *, f32);
extern void build_render_record_from_timeline(void *, f32, void *);
extern void collect_and_render_records_for_node(void *);
extern void collect_render_node_graph(void *, s32);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern s32 find_character_animation_scale_key_index(s32);
extern s32 func_001E27B0(void *);
extern Character *func_0021EA30(s32);
extern s32 func_0021EA90(s32);
extern void func_0021E300(void *, const void *, s32);
extern void func_0021FC80(f32, f32, s32);
extern void func_002208B0(void);
extern void func_00221A80(Panel *);
extern void func_00222230(Panel *);
extern void func_00228C70(Panel *);
extern s32 func_002582D0(s32, s32);
extern f32 func_00258520(void *, Text *);
extern f32 func_00258A30(void *, Text *);
extern s32 func_0031EBF0(Decks *, s32, s32);
extern f32 func_0031ECC0(void *, Skill *, Style *);
extern void *memset(void *, s32, u32);
extern void pop_render_state_record(void);
extern void prepare_and_render_timeline_record(void *, f32);
extern void push_render_state_record(const void *);
extern void render_record_if_active(void *);
extern void sample_render_track_c_from_segment_chain(void *, void *, s32, f32);
extern void set_render_dispatch_mode(s32);
extern void set_resource_translation_context(void *, s32);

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

static inline f32 blend(f32 from, f32 to, f32 ratio)
{
    return from + (to - from) * ratio;
}

static inline void set_bright(Vector4 *color, f32 value)
{
    color->v[0] = value;
    color->v[1] = value;
    color->v[2] = value;
    color->v[3] = 1.0f;
}

static inline void draw_mark(Runtime *runtime, s32 index, s32 is_on)
{
    if (is_on)
        prepare_and_render_timeline_record(runtime->timelines->items[index], 1.0f);
    else
        prepare_and_render_timeline_record(runtime->timelines->items[index], 0.0f);
}

static inline s32 get_frame(void)
{
    D_00428298++;
    if (D_00428298 > 90)
        D_00428298 = 0;
    return D_00428298;
}

static inline void flash(Style *style)
{
    get_frame();
    style->flags |= 0x40;
    style->red = 255;
    style->green = 255;
    style->blue = 255;
    if (D_00428298 < 46)
        style->alpha = 31 + D_00428298 * 32 / 45;
    else
        style->alpha = 63 - (D_00428298 - 45) * 32 / 45;
}

static inline s16 get_player(Runtime *runtime)
{
    if (runtime->profile != -1)
        return runtime->profile;
    return runtime->player;
}

void func_00220D60(Panel *panel)
{
    RenderRecord record;
    void *node;
    Skill *skill;
    s32 name;
    Text text;
    s32 player;
    s32 options;
    f32 y;
    Skill *current;
    Style style;
    Runtime *runtime;
    s32 kind;
    s32 deck;
    s32 row;
    s32 i;
    s32 offset;
    Vector4 position;
    Cards *cards;
    s32 index;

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
        build_record(runtime, &record, func_0021EA90(player) == 0 ? 2 : 3);
        record.position.v[1] -= 205.0f + record.top - 5.0f;
        render_record_if_active(&record);
        y = 0.0f;
        for (row = 0, offset = 0; row < panel->count && row < 7; offset++, row++) {
            set_render_dispatch_mode(0);
            set_render_dispatch_mode(1);
            if (panel->count < 8) {
                index = offset;
            } else {
                index = panel->top + offset;
                if (index >= panel->count)
                    index -= panel->count;
            }
            deck = func_0031EBF0(D_00541870.decks, index, 0);
            use_textures(runtime->archive, 0x4040000);
            build_record(runtime, &record, 17);
            record.position.v[1] += y;
            render_record_if_active(&record);
            memset(&text, 0, sizeof(Text));
            cards = &D_00541870.decks->entries[deck];
            if (cards->flags & 0x20)
                set_bright(&text.color, 0.3f);
            else
                set_bright(&text.color, 1.0f);
            text.x = 66.0f;
            text.y = 76.0f + y;
            text.flags = 8;
            if (cards->flags & 1) {
                text.icon = func_002582D0(1, 0);
                text.x += func_00258520(runtime->characters[player], &text);
                text.x += func_00258520(runtime->characters[player], &text);
            }
            memset(&style, 0, sizeof(Style));
            vu_copy(&style.color, &text.color);
            style.x = text.x;
            style.y = text.y;
            for (i = 0; i < 16; i++) {
                skill = cards->skills[i];
                if (skill == NULL)
                    break;
                if (cards->usable & (1 << i))
                    break;
                if (!(cards->flags & 0x20) && (cards->limited & (1 << i)))
                    set_bright(&style.color, 0.3f);
                style.flags = 8;
                if (panel->cursor == row && i == D_00541870.slot)
                    flash(&style);
                style.x += func_0031ECC0(runtime->characters[player], skill, &style);
            }
            if (panel->cursor == row) {
                set_render_dispatch_mode(0);
                set_render_dispatch_mode(1);
                use_textures(runtime->archive, 0x4040000);
                position.v[0] = 0.0f;
                position.v[1] = y;
                position.v[2] = 0.0f;
                position.v[3] = 1.0f;
                push_render_state_record(NULL);
                node = build_render_node_from_source(runtime->timelines->graphs[1], 0.0f);
                func_0021E300(node, &position, 3);
                collect_and_render_records_for_node(node);
                collect_render_node_graph(node, 1);
                pop_render_state_record();
                current = cards->skills[D_00541870.slot];
                options = current->options;
                build_and_dispatch_render_records_from_source_graph(runtime->timelines->graphs[2], 1, 0.0f);
                if ((options & 0x14) == 0x14)
                    options = (options & ~0x14) | 0x200;
                draw_mark(runtime, 64, options & 0x80);
                if (current->buttons == 0x4000 || (current->flags & 0x2000))
                    prepare_and_render_timeline_record(runtime->timelines->items[65], 1.0f);
                else
                    prepare_and_render_timeline_record(runtime->timelines->items[65], 0.0f);
                draw_mark(runtime, 71, options & 0x400);
                draw_mark(runtime, 70, options & 0x200);
                draw_mark(runtime, 69, options & 0x100);
                draw_mark(runtime, 66, options & 0x20);
                draw_mark(runtime, 67, options & 0x10);
                if (current->flags & 2) {
                    PositionSample sample;
                    sample_render_track_c_from_segment_chain(runtime->timelines->items[72], &sample, 0, 0.0f);
                    memset(&text, 0, sizeof(Text));
                    set_bright(&text.color, 1.0f);
                    vu_copy(&text, &sample);
                    text.flags = 10;
                    text.character = D_00541870.decks->entries[deck].character;
                    func_00258A30(runtime->characters[player], &text);
                }
                if (D_00541870.decks->entries[deck].flags & 2) {
                    PositionSample sample;
                    void *target;
                    void *from;
                    sample_render_track_c_from_segment_chain(runtime->timelines->items[72], &sample, 0, 0.0f);
                    memset(&text, 0, sizeof(Text));
                    set_bright(&text.color, 1.0f);
                    /* The addresses have to be taken in statements of their own to match. */
                    target = &text;
                    from = &sample;
                    vu_copy(target, from);
                    text.flags = 10;
                    name = func_001E27B0(&g_render_data_base->players[D_00541870.decks->player]);
                    if (name != 0) {
                        kind = func_0021EA30(D_00541870.decks->player)->kind;
                        if (kind == 0x48 || kind == 0x49)
                            name -= 2;
                        else if (kind == 0x47)
                            name -= 2;
                        else if (kind == 0x40 || kind == 0x41)
                            name -= 3;
                        text.character = runtime->characters[player]->names[0]->items[name - 1];
                        func_00258A30(runtime->characters[player], &text);
                    }
                }
            }
            y += 31.0f;
        }
        set_render_dispatch_mode(0);
        set_render_dispatch_mode(1);
        func_00222230(panel);
        func_00221A80(panel);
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

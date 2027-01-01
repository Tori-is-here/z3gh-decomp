#include "m2c_prelude.h"
#include "vector4.h"

typedef struct RenderRecord {
    f32 angle;
    u32 flags;
    s32 blend;
    u32 clip;
    u8 *resource;
    s32 resource_flags;
    s16 resource_id;
    s16 resource_group;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    Vector4 position;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 min_u;
    f32 min_v;
    f32 max_u;
    f32 max_v;
    Vector4 color;
} RenderRecord;

typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width;
    s16 height;
} Texture;

typedef struct Archive {
    u8 unknown_00[0x14];
    s32 offsets;
    s32 first_id;
} Archive;

typedef struct Timelines {
    u8 unknown_00[0x1C];
    void **items;
} Timelines;

typedef struct Runtime {
    u8 unknown_0000[0x10C2];
    s16 profile;
    s16 result;
    s16 menu;
    s16 opponent;
    s16 level;
    s16 time_limit;
    s16 is_unlimited;
    s16 is_fixed;
    s16 stage;
    u8 unknown_10D4[0x90];
    Archive *archive;
    Timelines *timelines;
} Runtime;

typedef struct Header {
    s32 count;
    s32 mode;
    f32 width;
    f32 height;
} Header;

typedef struct Panel {
    u8 unknown_00[8];
    s16 kind;
} Panel;

typedef struct ColorSample {
    Vector4 color;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    f32 unknown_14[3];
} ColorSample;

extern Header D_004085B0;
extern s32 D_004087E0[];
extern s32 *D_00408874[];
extern Runtime *D_00427A04;
extern f32 D_004280AC;
extern Archive *D_004282F8;
extern u32 D_004282FC;
extern u32 D_00428300;
extern u32 g_mode_render_context_reset_word_00427EB8;
extern void build_render_record_from_timeline(void *, void *, f32);
extern s32 func_0021EA90(s32);
extern void pop_render_state_record(void);
extern void push_render_state_record(const void *);
extern void render_record_if_active(void *);
extern void sample_render_track_d_from_segment_chain(void *, void *, s32, f32);
extern void set_render_dispatch_mode(s32);
extern void set_resource_translation_context(Archive *, s32);

static inline void use_textures(Archive *archive, s32 flags)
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
    build_render_record_from_timeline(runtime->timelines->items[index], record, 0.0f);
    pop_render_state_record();
}

static inline Texture *get_texture(Archive *archive, u32 id)
{
    return (Texture *)((u8 *)archive + ((s32 *)(archive->offsets + (s32)archive))[id - archive->first_id]);
}

static inline void set_color(ColorSample *sample, RenderRecord *record)
{
    record->color.v[0] = sample->color.v[0];
    record->color.v[1] = sample->color.v[1];
    record->color.v[2] = sample->color.v[2];
    record->color.v[3] = sample->color.v[3];
    record->red = sample->red;
    record->green = sample->green;
    record->blue = sample->blue;
    record->alpha = sample->alpha;
}

static inline void place_center(RenderRecord *record, Texture *texture)
{
    record->left = -(texture->width - 1.0f) / 2.0f;
    record->right = -record->left;
    record->top = -(texture->height - 1.0f) / 2.0f;
    record->bottom = -record->top;
    record->min_v = 0.5f;
    record->min_u = 0.5f;
    record->max_v = texture->height - 0.5f;
    record->max_u = texture->width - 0.5f;
}

static inline void place_left(RenderRecord *record, Texture *texture)
{
    f32 size;

    record->left = 0.0f;
    record->right = texture->width - 1.0f;
    size = -(texture->height - 1.0f) / 2.0f;
    record->top = size;
    record->bottom = -size;
    record->min_v = 0.5f;
    record->min_u = 0.5f;
    record->max_v = texture->height - 0.5f;
    record->max_u = texture->width - 0.5f;
}

static inline ColorSample *get_color(Panel *panel, s32 kind, ColorSample *selected, ColorSample *normal)
{
    if (panel->kind == kind)
        return selected;
    return normal;
}

static inline f32 get_left(Header *header)
{
    return 20.0f + (D_004280AC / 2.0f - header->width / 2.0f);
}

static inline f32 get_next(RenderRecord *record)
{
    return 15.0f + (record->position.v[1] + record->bottom);
}

/* Draws the battle settings menu: a title, six rows with a name and a value, and four buttons. Rows that
 * cannot be changed against this kind of opponent are shown as disabled. */
void func_00223630(Panel *panel)
{
    u32 id;
    Texture *texture;
    f32 y;
    RenderRecord record;
    ColorSample *color;
    ColorSample selected;
    ColorSample normal;
    ColorSample disabled;
    s16 none;
    Header *header = &D_004085B0;
    Runtime *runtime = D_00427A04;

    header = header;
    set_render_dispatch_mode(1);
    use_textures(runtime->archive, 0x4040000);
    none = -1;
    if (runtime->profile == none)
        build_record(runtime, &record, 7);
    else
        build_record(runtime, &record, func_0021EA90(runtime->profile) == 0 ? 2 : 3);
    record.position.v[1] = record.position.v[1] - ((170.0f + record.top) - 5.0f);
    render_record_if_active(&record);
    y = 10.0f + (record.position.v[1] + record.bottom);

    build_record(runtime, &record, 8);
    sample_render_track_d_from_segment_chain(runtime->timelines->items[8], &selected, none, 0.0f);
    sample_render_track_d_from_segment_chain(runtime->timelines->items[10], &normal, none, 0.0f);
    sample_render_track_d_from_segment_chain(runtime->timelines->items[12], &disabled, none, 0.0f);

    id = D_004087E0[0];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    color = get_color(panel, 0, &selected, &normal);
    set_color(color, &record);
    record.position.v[1] = y;
    place_center(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[1];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    color = get_color(panel, 1, &selected, &normal);
    set_color(color, &record);
    record.position.v[0] = get_left(header);
    record.position.v[1] = y;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    id = D_00408874[0][runtime->opponent];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    record.position.v[0] = 15.0f + D_004280AC / 2.0f;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[2];
    record.resource_id = id;
    texture = (Texture *)(s32)get_texture(runtime->archive, id);
    if (runtime->opponent != 3)
        color = &disabled;
    else if (panel->kind == 2)
        color = &selected;
    else
        color = &normal;
    set_color(color, &record);
    record.position.v[0] = get_left(header);
    record.position.v[1] = y;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    id = D_00408874[1][runtime->level];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    record.position.v[0] = 15.0f + D_004280AC / 2.0f;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[3];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    if (runtime->opponent == 3 || runtime->opponent == 4)
        color = &disabled;
    else if (panel->kind == 3)
        color = &selected;
    else
        color = &normal;
    set_color(color, &record);
    record.position.v[0] = get_left(header);
    record.position.v[1] = y;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    id = D_00408874[2][runtime->time_limit];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    record.position.v[0] = 15.0f + D_004280AC / 2.0f;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[4];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    if (runtime->opponent == 3 || runtime->opponent == 4)
        color = &disabled;
    else if (panel->kind == 4)
        color = &selected;
    else
        color = &normal;
    set_color(color, &record);
    record.position.v[0] = get_left(header);
    record.position.v[1] = y;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    id = D_00408874[3][runtime->is_unlimited];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    record.position.v[0] = 15.0f + D_004280AC / 2.0f;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[5];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    if (runtime->opponent == 3 || runtime->opponent == 4)
        color = &disabled;
    else if (panel->kind == 5)
        color = &selected;
    else
        color = &normal;
    set_color(color, &record);
    record.position.v[0] = get_left(header);
    record.position.v[1] = y;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    id = D_00408874[4][runtime->is_fixed];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    record.position.v[0] = 15.0f + D_004280AC / 2.0f;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[6];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    color = get_color(panel, 6, &selected, &normal);
    set_color(color, &record);
    record.position.v[0] = get_left(header);
    record.position.v[1] = y;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    id = D_00408874[5][runtime->stage];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    record.position.v[0] = 15.0f + D_004280AC / 2.0f;
    place_left(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);
    record.position.v[0] = D_004280AC / 2.0f;

    id = D_004087E0[7];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    color = get_color(panel, 7, &selected, &normal);
    set_color(color, &record);
    record.position.v[1] = y;
    place_center(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    if (runtime->profile == none)
        id = 9;
    else
        id = D_004087E0[8];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    color = get_color(panel, 8, &selected, &normal);
    set_color(color, &record);
    record.position.v[1] = y;
    place_center(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[9];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    color = get_color(panel, 9, &selected, &normal);
    set_color(color, &record);
    record.position.v[1] = y;
    place_center(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    y = get_next(&record);

    id = D_004087E0[10];
    record.resource_id = id;
    texture = get_texture(runtime->archive, id);
    color = get_color(panel, 10, &selected, &normal);
    set_color(color, &record);
    record.position.v[1] = y;
    place_center(&record, (Texture *)(s32)texture);
    render_record_if_active(&record);
    set_render_dispatch_mode(0);
}

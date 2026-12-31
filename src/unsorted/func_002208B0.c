#include "m2c_prelude.h"

typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width, height;
} Texture;

typedef struct Archive {
    u8 unknown_00[0x14];
    u32 table_offset;
    s32 first_id;
} Archive;

typedef struct Timelines {
    u8 unknown_00[0x1C];
    void **items;
} Timelines;

typedef struct Globals {
    u8 unknown_0000[0x1164];
    Archive *archive;
    Timelines *timelines;
} Globals;

typedef union Record {
    u128 aligned;

    struct {
        u8 unknown_00[0x18];
        s16 texture;
        u8 unknown_1A[6];
        f32 x, y;
        u8 unknown_28[8];
        f32 left, top, right, bottom;
        f32 min_u, min_v, max_u, max_v;
        u8 unknown_50[0x10];
    } field;
} Record;

extern Globals *D_00427A04;
extern u8 *g_render_data_base;
extern Archive *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void build_render_record_from_timeline(void *, Record *, f32);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void render_record_if_active(Record *);
extern void set_resource_translation_context(Archive *, s32);

static inline void use_textures(Archive *archive, s32 flags)
{
    D_004282F8 = archive;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(archive, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void build_record(Globals *globals, Record *record, s32 index)
{
    push_render_state_record(NULL);
    build_render_record_from_timeline(globals->timelines->items[index], record, 0.0f);
    pop_render_state_record();
}

static inline Texture *get_texture(Archive *archive, s32 id)
{
    const s32 *offsets = (const s32 *)(archive->table_offset + (u32)archive);

    return (Texture *)((u32)archive + offsets[id - archive->first_id]);
}

static inline Texture *fit_to_texture(Record *record, Archive *archive)
{
    Texture *texture = get_texture(archive, record->field.texture);

    record->field.min_u = 0.5f;
    record->field.max_u = texture->width - 0.5f;
    record->field.min_v = 0.5f;
    record->field.max_v = texture->height - 0.5f;
    record->field.left = -texture->width;
    record->field.top = -texture->height / 2.0f;
    record->field.bottom = texture->height / 2.0f;
    return texture;
}

void func_002208B0(void)
{
    Globals *globals = D_00427A04;
    Record record;
    Texture *texture;
    f32 width;

    use_textures(globals->archive, 0x4040000);
    if (*(s16 *)(g_render_data_base + 0x7E2) == 3) {
        build_record(globals, &record, 0x16);
        texture = fit_to_texture(&record, globals->archive);
        width = texture->width;
        render_record_if_active(&record);
        build_record(globals, &record, 0x17);
        texture = fit_to_texture(&record, globals->archive);
        record.field.x -= width;
        width += texture->width;
        render_record_if_active(&record);
        build_record(globals, &record, 0x32);
        fit_to_texture(&record, globals->archive);
        record.field.x -= width;
        render_record_if_active(&record);
    } else {
        build_record(globals, &record, 0x32);
        fit_to_texture(&record, globals->archive);
        render_record_if_active(&record);
    }
}

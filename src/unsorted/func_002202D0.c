#include "m2c_prelude.h"
#include "vector4.h"

#define ABS(x) ((x) < 0.0f ? -x : x)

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

typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width, height;
} Texture;

typedef struct Archive {
    u8 unknown_00[0x14];
    s32 offsets, first_id;
} Archive;

typedef struct Timelines {
    u8 unknown_00[0x1C];
    void **items;
} Timelines;

typedef struct Runtime {
    u8 unknown_0000[0x10B0];
    s32 flags;
    u8 unknown_10B4[0xB0];
    Archive *archive;
    Timelines *timelines;
} Runtime;

typedef struct Panel {
    u8 unknown_00[4];
    s32 action;
    u8 unknown_08[2];
    s16 cursor;
    u8 unknown_0C[0x10];
    f32 time;
} Panel;

extern Runtime *D_00427A04;
extern Archive *D_004282F8;
extern u32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void build_render_record_from_timeline(void *, void *, f32);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern void func_0021FC80(f32, f32, s32);
extern void func_00228C70(Panel *);
extern void pop_render_state_record(void);
extern void push_render_state_record(const void *);
extern void render_record_if_active(void *);
extern void set_resource_translation_context(Archive *, s32);

static inline void build_record(Runtime *runtime, RenderRecord *record, s32 index)
{
    push_render_state_record(NULL);
    build_render_record_from_timeline(runtime->timelines->items[index], record, 0.0f);
    pop_render_state_record();
}

static inline Texture *get_texture(Archive *archive, s32 id)
{
    s32 *offsets = (s32 *)(archive->offsets + (s32)archive);

    return (Texture *)((u8 *)archive + offsets[id - archive->first_id]);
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

void func_002202D0(Panel *panel)
{
    s32 labels[2] = {13, 14};
    RenderRecord record;
    Runtime *runtime = D_00427A04;
    f32 width;
    f32 height;
    f32 y;
    f32 scale;
    s32 index;

    {
        Archive *archive = runtime->archive;

        D_004282F8 = archive;
        D_00428300 = 0x04040000;
        D_004282FC = 0;
        set_resource_translation_context(archive, 0x04040000);
    }
    g_mode_render_context_reset_word_00427EB8 = 0;
    build_record(runtime, &record, 6);
    width = ABS(record.right - record.left);
    height = ABS(record.bottom - record.top);
    for (index = 0; index < 2; index++) {
        Texture *texture = get_texture(runtime->archive, labels[index]);

        if (texture != NULL) {
            if (width < texture->width)
                width = texture->width;
            height += texture->height;
        }
    }
    height += 48.0f;
    width += 30.0f;
    switch (panel->action) {
    case 3:
        scale = panel->time / 8.0f;
        func_0021FC80(width * scale, height * scale, 0);
        if (runtime->flags & 2) {
            draw_shade(1.0f);
            func_00228C70(panel);
        }
        break;
    case 4: {
        s32 i;

        func_0021FC80(width, height, 0);
        build_record(runtime, &record, 6);
        record.position.v[1] -= height / 2.0f + record.top - 10.0f;
        render_record_if_active(&record);
        y = 10.0f + (record.position.v[1] + record.bottom);
        for (i = 0; i < 2; i++) {
            s32 timeline;
            s32 label;
            Texture *texture;
            f32 size;

            if (panel->cursor == i)
                timeline = 8;
            else
                timeline = 10;
            label = labels[i];
            build_record(runtime, &record, timeline);
            record.resource_id = label;
            texture = get_texture(runtime->archive, label);
            size = -(texture->width - 1.0f) / 2.0f;
            record.left = size;
            record.right = -size;
            size = -(texture->height - 1.0f) / 2.0f;
            record.top = size;
            size = -size;
            record.bottom = size;
            record.position.v[1] = y + size;
            record.min_v = 0.5f;
            record.min_u = 0.5f;
            record.max_v = texture->height - 0.5f;
            record.max_u = texture->width - 0.5f;
            render_record_if_active(&record);
            y = 8.0f + (record.position.v[1] + record.bottom);
        }
        if (runtime->flags & 2) {
            draw_shade(1.0f);
            func_00228C70(panel);
        }
        break;
    }
    case 5:
        scale = (8.0f - panel->time) / 8.0f;
        func_0021FC80(width * scale, height * scale, 0);
        if (runtime->flags & 2) {
            draw_shade(1.0f);
            func_00228C70(panel);
        }
        break;
    }
}

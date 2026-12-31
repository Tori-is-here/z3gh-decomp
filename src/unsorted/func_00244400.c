#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Resource {
    u8 unknown_00[0x40];
    void *data;
    u8 unknown_44[0xC];
    void *registered;
} Resource;

typedef struct Request {
    u8 unknown_00[0x40];
    Resource *resource;
} Request;

typedef struct Color {
    f32 r, g, b, a;
} Color;

typedef struct Material {
    Color color;
    u8 unknown_10[0x10];
} Material;

typedef struct MaterialSet {
    u8 unknown_00[0x1C];
    Material *materials;
} MaterialSet;

typedef struct Library {
    u8 unknown_00[0x10];
    MaterialSet *set;
} Library;

typedef struct Panel {
    u8 unknown_00[0x14];
    s32 *sources;
    u8 unknown_18[4];
    s32 *timelines;
    u8 unknown_20[4];
    Library *library;
} Panel;

typedef struct Globals {
    u8 unknown_0000[0x1070];
    s16 mode;
    u8 unknown_1072[0x9E];
    s32 textures;
    Panel *panel;
    void *resources[4];
    Panel *meters;
    u8 unknown_112C[0x20];
    void *objects[4];
} Globals;

typedef struct Record {
    u8 unknown_00[0x20];
    f32 position[4];
    f32 left, top, right, bottom;
    f32 color[4];
} Record;

typedef struct Meter {
    f32 color[8];
    f32 position[8];
    s32 value[8];
} Meter;

typedef struct Side {
    Record *frame, *name, *face;
    s32 node;
    Record *back;
    u8 unknown_14[0x38];
    Record *icon;
    u8 unknown_50[0x14];
} Side;

typedef struct Board {
    f32 width, height, unknown_08, unknown_0C;
    f32 positions[4][4];
    f32 colors[4][4];
    Meter meters[4];
    Side sides[4];
    u8 unknown_3A0[0x1C0];
    Color palette[14];
} Board;

typedef struct Loads {
    Request *requests[4];
    Resource *resources[4];
} Loads;

extern Globals *D_00427A04;
extern Loads D_00541CC0;
extern Board D_00541CE0;
extern s32 D_004282F8, D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 *g_render_data_base;
extern const s32 D_00422270[];
extern const char D_00422290[];
extern Record *acquire_render_record_buffer(s32, f32);
extern s32 build_render_node_from_source(s32, f32);
extern s32 dispatch_registered_resource_format(void *);
extern void enqueue_render_graph_record(Record *, s32);
extern s32 func_0021E790(s32);
extern s16 *func_0021EC30(void);
extern s32 func_0021EC70(s32);
extern void func_0023E860(u32);
extern void func_002430F0(void);
extern void func_00258C30(void *);
extern void load_default_render_state_record(s32);
extern void *memcpy(void *, const void *, u32);
extern void *memset(void *, s32, u32);
extern void pop_render_state_record(void);
extern void push_render_state_record(const void *);
extern void *register_tcb(void (*)(void), s32, s32, s32, s32, const char *);
extern void release_file_request(Request *, s32);
extern void sample_render_track_b_from_segment_chain(f32, s32, void *, s32);
extern void sample_render_track_c_from_segment_chain(f32, s32, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, s32, void *, s32);
extern void set_resource_translation_context(s32, s32);

static inline void use_textures(s32 textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void get_color(Panel *panel, s32 index, f32 *r, f32 *g, f32 *b, f32 *a)
{
    Material *material;

    if (r && panel) {
        material = &panel->library->set->materials[index];
        *r = material->color.r;
        *g = material->color.g;
        *b = material->color.b;
        *a = material->color.a;
    }
}

void func_00244400(void)
{
    Globals *globals = D_00427A04;
    s32 i, j;
    Record *record;

    for (i = 0; i < *(s32 *)(g_render_data_base + 0x8918); i++) {
        if (D_00541CC0.requests[i] != NULL) {
            D_00541CC0.resources[i] = D_00541CC0.requests[i]->resource;
            D_00541CC0.requests[i]->resource = NULL;
            globals->resources[i] = D_00541CC0.resources[i]->registered;
            release_file_request(D_00541CC0.requests[i], 0);
            D_00541CC0.requests[i] = NULL;
            dispatch_registered_resource_format(globals->resources[i]);
        }
    }
    memset(&D_00541CE0, 0, sizeof(D_00541CE0));
    push_render_state_record(NULL);
    load_default_render_state_record(0);
    for (i = 0; i < *(s32 *)(g_render_data_base + 0x8918); i++) {
        Side *side = &D_00541CE0.sides[i];

        use_textures(globals->textures, 0x4010000);
        side->face = acquire_render_record_buffer(
            globals->panel->timelines[*func_0021EC30() == 2 ? i + 0xA2 : i + 0x9E], 0.0f);
        side->frame = acquire_render_record_buffer(globals->panel->timelines[i], 0.0f);
        side->name = acquire_render_record_buffer(globals->panel->timelines[i + 0x58], 0.0f);
        record = acquire_render_record_buffer(globals->panel->timelines[i + 4], 0.0f);
        D_00541CE0.width = record->right - record->left;
        D_00541CE0.height = record->bottom - record->top;
        vu_copy(D_00541CE0.positions[i], record->position);
        memcpy(D_00541CE0.colors[i], record->color, 0x10);
        enqueue_render_graph_record(record, 1);
        func_0021EC70(i);
        side->icon = acquire_render_record_buffer(globals->panel->timelines[i * 4 + 0x2C], 0.0f);
        side->back = acquire_render_record_buffer(globals->panel->timelines[i + 0x2A], 0.0f);
        if (globals->resources[i] != NULL) {
            sample_render_track_c_from_segment_chain(0.0f, globals->meters->timelines[D_00422270[0] + i],
                                                     D_00541CE0.meters[i].color, 0);
            sample_render_track_d_from_segment_chain(0.0f, globals->meters->timelines[D_00422270[0] + i],
                                                     D_00541CE0.meters[i].position, 0);
            sample_render_track_b_from_segment_chain(0.0f, globals->meters->timelines[D_00422270[0] + i],
                                                     D_00541CE0.meters[i].value, 0);
        }
        if (func_0021E790(0x100000))
            side->node = build_render_node_from_source(globals->panel->sources[i & 1 ? 0x30 : 0x2F], 0.0f);
        if (globals->mode == 3)
            func_0023E860(i);
        if (globals->objects[i] != NULL)
            func_00258C30(globals->objects[i]);
    }
    pop_render_state_record();
    for (j = 0; j < 14; j++)
        get_color(globals->panel, j, &D_00541CE0.palette[j].r, &D_00541CE0.palette[j].g,
                  &D_00541CE0.palette[j].b, &D_00541CE0.palette[j].a);
    if (globals->mode == 3)
        register_tcb(func_002430F0, 0, 0x3A10, 0x1000, 0x2000008, D_00422290);
}

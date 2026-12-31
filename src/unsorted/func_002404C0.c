#include "m2c_prelude.h"

typedef struct Record {
    s32 unknown_00;
    s32 flags;
    u8 unknown_08[0x58];
} Record;

typedef struct Info {
    s32 flags;
    u8 unknown_04[0x1C];
    s32 energy;
    u8 unknown_24[0x10];
    f32 time;
    f32 frame;
} Info;

typedef struct Status {
    u8 unknown_00[0xE8];
    s32 is_active;
    f32 value;
    f32 maximum;
} Status;

typedef struct Shape {
    u8 unknown_00[0x38];
    f32 width;
    f32 unknown_3C;
    f32 left;
    f32 unknown_44;
    f32 right;
} Shape;

typedef struct Part {
    u8 unknown_00[0x28];
    struct Part *next;
    u8 unknown_2C[4];
    Shape *shape;
} Part;

typedef struct Node {
    u8 unknown_00[0x2C];
    Part *parts;
} Node;

typedef struct Source {
    u8 unknown_00[0x14];
    void **nodes;
    u8 unknown_18[4];
    void **timelines;
} Source;

typedef struct Globals {
    u8 unknown_0000[0x1110];
    void *textures;
    Source *source;
} Globals;

typedef struct Gauge {
    u8 unknown_00[0x10];
    Record *record;
    f32 levels[7];
    s32 is_empty[7];
    u8 unknown_4C[0x18];
} Gauge;

typedef struct Panel {
    u8 unknown_000[0x210];
    Gauge gauges[4];
} Panel;

typedef struct Bar {
    f32 left;
    f32 right;
    f32 level;
    f32 slant;
    s32 is_empty;
} Bar;

extern Globals *D_00427A04;
extern Panel D_00541CE0;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 func_0021EA20(s32);
extern Info *func_0021EA50(s32);
extern Status *func_0021EA70(s32);
extern void render_record_if_active(Record *);
extern void build_render_record_from_timeline(void *, Record *, f32);
extern Node *build_render_node_from_source(void *, f32);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void set_resource_translation_context(void *, s32);
extern void set_render_dispatch_mode(s32);
extern void func_0023FA80(s32, Bar *, f32 *, f32);
extern void func_0021E130(Node *, s32);
extern void collect_and_render_records_for_node(Node *);
extern void collect_render_node_graph(Node *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node)
{
    func_0021E130(node, 0x18);
    collect_and_render_records_for_node(node);
    collect_render_node_graph(node, 1);
}

/* Draws the energy bars of a fighter. */
void func_002404C0(s32 side, s32 energy)
{
    Globals *globals = D_00427A04;
    Gauge *gauge = &D_00541CE0.gauges[side];
    s32 number = func_0021EA20(side);
    Info *info = func_0021EA50(number);
    Status *status = func_0021EA70(number);
    Record record;
    f32 color[4];
    Bar bar;
    Node *node;
    s32 i;
    if (status->is_active != 0) {
        f32 ratio = status->value / status->maximum;
        use_textures(globals->textures, 0x04010000);
        if (info->flags & 0x100000) {
            Part *part;
            push_render_state_record(0);
            node = build_render_node_from_source(globals->source->nodes[(side & 1) + 44], info->time);
            pop_render_state_record();
            for (part = node->parts; part != 0; part = part->next) {
                f32 width = part->shape->right - part->shape->left;
                if (side & 1) {
                    part->shape->width *= ratio;
                    part->shape->left = part->shape->right - width * ratio;
                } else {
                    part->shape->width *= ratio;
                    part->shape->right = part->shape->left + width * ratio;
                }
            }
            draw_node(node);
        } else {
            ratio *= 100.0f;
            push_render_state_record(0);
            node = build_render_node_from_source(globals->source->nodes[(side & 1) + 42], ratio);
            pop_render_state_record();
            draw_node(node);
        }
    } else {
        if (info->flags & 0x400) {
            gauge->record->flags |= 0x18;
            render_record_if_active(gauge->record);
        } else {
            use_textures(globals->textures, 0x04010000);
            set_resource_translation_context(globals->textures, 0x04010000);
            for (i = 0; i < 7; i++) {
                f32 level;
                if (side & 1) {
                    bar.right = 549.0f - 11.0f * i;
                    bar.left = bar.right - 9.0f;
                    bar.level = 1000.0f;
                    bar.slant = gauge->is_empty[i] ? -4.0f : -6.0f;
                    bar.is_empty = gauge->is_empty[i];
                } else {
                    bar.left = 50.0f + 11.0f * i;
                    bar.right = bar.left + 9.0f;
                    bar.level = 1000.0f;
                    bar.slant = gauge->is_empty[i] ? 4.0f : 6.0f;
                    bar.is_empty = gauge->is_empty[i];
                }
                set_render_dispatch_mode(1);
                color[0] = 1.0f;
                color[1] = 1.0f;
                color[2] = 1.0f;
                color[3] = 0.8f;
                func_0023FA80(0, &bar, color, 0.0f);
                level = gauge->levels[i];
                bar.level = level;
                if (info->flags & 0x100000) {
                    color[0] = 1.0f;
                    color[1] = 0.0f;
                    color[2] = 0.0f;
                    color[3] = 1.0f;
                    if (info->energy / 1000 == i)
                        bar.level = info->energy % 1000;
                    else if (i < info->energy / 1000)
                        bar.level = 1000.0f;
                    else
                        bar.level = 0.0f;
                    func_0023FA80(2, &bar, color, 0.0f);
                    if (info->time < 15.0f) {
                        color[0] = 1.0f;
                        color[1] = 1.0f - (0.5f < info->time / 15.0f ? 0.5f : info->time / 15.0f);
                        color[2] = 1.0f - (1.0f < info->time / 15.0f ? 1.0f : info->time / 15.0f);
                        color[3] = 1.0f;
                        func_0023FA80(4, &bar, color, 0.0f);
                    } else {
                        bar.level = gauge->levels[i];
                        color[0] = 1.0f;
                        color[1] = 1.0f;
                        color[2] = 1.0f;
                        color[3] = 1.0f;
                        func_0023FA80(3, &bar, color, info->time + 10.0f * i);
                    }
                } else if (level > 1000.0f) {
                    color[0] = 1.0f;
                    color[1] = 1.0f;
                    color[2] = 1.0f - (1.0f < (level - 1000.0f) / 10.0f ? 1.0f : (level - 1000.0f) / 10.0f);
                    color[3] = 1.0f;
                    func_0023FA80(4, &bar, color, 0.0f);
                } else {
                    if (level == 1000.0f) {
                        color[0] = 1.0f;
                        color[1] = 1.0f;
                        color[2] = 0.0f;
                        color[3] = 1.0f;
                    } else if (i == 0) {
                        color[0] = 1.0f;
                        color[1] = 0.0f;
                        color[2] = 0.0f;
                        color[3] = 1.0f;
                    } else {
                        color[0] = 1.0f;
                        color[1] = 0.6f;
                        color[2] = 0.0f;
                        color[3] = 1.0f;
                    }
                    func_0023FA80(1, &bar, color, 0.0f);
                }
                set_render_dispatch_mode(0);
            }
            if (energy <= 999 && !(info->flags & 0x100000)) {
                use_textures(globals->textures, 0x04010000);
                push_render_state_record(0);
                build_render_record_from_timeline(globals->source->timelines[(side & 1) + 40], &record,
                                                  info->frame);
                pop_render_state_record();
                record.flags |= 0x18;
                render_record_if_active(&record);
            }
        }
    }
    if ((info->flags & 0x100000) && info->time <= 15.0f) {
        use_textures(globals->textures, 0x04010000);
        push_render_state_record(0);
        node = build_render_node_from_source(globals->source->nodes[(side & 1) + 39], info->time);
        pop_render_state_record();
        draw_node(node);
    }
}

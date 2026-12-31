#include "m2c_prelude.h"

typedef struct {
    u8 prefix[0x24];
    f32 time;
} RenderRecord;

typedef struct {
    const void *records[0x48];
} ResultsRenderTable;

typedef struct {
    u8 prefix[0x1C];
    ResultsRenderTable *table;
} ResultsResources;

typedef struct {
    s32 mode;
} MenuData;

typedef struct {
    u8 prefix[0x30];
    MenuData data;
} ResultsMenu;

typedef struct {
    s32 reserved[2];
    s32 frame;
} Clock;

typedef struct {
    u8 prefix[0x28];
    const void *resource;
    u8 gap[8];
    ResultsResources *resources;
    u8 gap2[8];
    ResultsMenu *menu;
    u8 gap3[0x218];
    Clock clock;
    u8 gap4[0x24];
    Clock mode_clock;
} ResultsState;

extern ResultsState *volatile D_00428554;
extern const void *D_004282F8;
extern u32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s8 D_0057E940[];
extern void func_0030C180(void);
extern void set_resource_translation_context(const void *, u32);
extern void queue_zbuf_register_update(s32, s32);
extern void prepare_and_render_timeline_record(const void *, f32);
extern RenderRecord *acquire_render_record_buffer(const void *, f32);
extern void render_record_if_active(RenderRecord *);
extern void enqueue_render_graph_record(RenderRecord *, s32);

#define DRAW(offset, clock)                                                                                  \
    prepare_and_render_timeline_record(resources->table->records[(offset) / 4],                              \
                                       (f32)(clock)->frame *D_0042803C)

static inline void draw_overlay(MenuData *menu, ResultsResources *resources, const void *resource,
                                const Clock *clock)
{
    D_004282F8 = resource;
    D_00428300 = 0x11406000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x11406000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    switch (menu->mode) {
    case 0: {
        RenderRecord *first = acquire_render_record_buffer(resources->table->records[0x34 / 4],
                                                           ((f32)clock->frame) * D_0042803C);
        RenderRecord *second;
        render_record_if_active(first);
        enqueue_render_graph_record(first, 1);
        second = acquire_render_record_buffer(resources->table->records[0x40 / 4], 0.0f);
        second->time = first->time;
        render_record_if_active(second);
        enqueue_render_graph_record(second, 1);
        DRAW(0x5C, clock);
        break;
    }

    case 1: {
        const Clock *mode_clock = &D_00428554->mode_clock;
        DRAW(0x38, mode_clock);
        DRAW(0x118, mode_clock);
        DRAW(0x11C, mode_clock);
        break;
    }
    }

    queue_zbuf_register_update(0, 0);
}

void func_003061E0(void)
{
    MenuData *menu;
    ResultsState *state;
    const Clock *clock;
    ResultsResources *resources;
    const void *resource;
    s32 conditional_overlay;
    menu = &D_00428554->menu->data;
    func_0030C180();
    state = D_00428554;
    resources = state->resources;
    resource = state->resource;
    D_004282F8 = resource;
    conditional_overlay = D_0057E940[0] == 1;
    D_00428300 = 0x11406000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x11406000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    clock = &D_00428554->clock;
    DRAW(0xE8, clock);
    DRAW(0xD8, clock);
    DRAW(0xDC, clock);
    DRAW(0xF4, clock);
    DRAW(0xF8, clock);
    DRAW(0xFC, clock);
    DRAW(0x100, clock);
    DRAW(0x104, clock);
    DRAW(0x108, clock);
    DRAW(0x10C, clock);
    DRAW(0x110, clock);
    DRAW(0x114, clock);
    queue_zbuf_register_update(0, 0);
    if (conditional_overlay)
        draw_overlay(menu, resources, resource, clock);
}

#include "m2c_prelude.h"

typedef struct {
    u8 unknown_00[0x18];
    s16 frame;
    u8 unknown_1A[0x1E];
    f32 speed;
} RenderRecord;

typedef struct {
    u8 unknown_00[0x18];
    s32 level;
    s32 base;
    u8 unknown_20[0xC];
    s32 star;
    s32 mark;
    s32 empty;
    u8 unknown_38[0xB8];
    s32 name;
} TimelineList;

typedef struct {
    u8 unknown_00[0x1C];
    TimelineList *timelines;
} Resources;

typedef struct {
    u8 unknown_00[0x20];
    Resources *resources;
    s32 context_a;
    s32 context_b;
    u8 unknown_2C[0x28];
    s32 levels;
} CapsuleMenu;

typedef struct {
    u8 unknown_00[8];
    u8 rank;
    u8 unknown_09;
    u8 kind;
    u8 flags;
    u8 unknown_0C[0x1C];
} CapsuleData;

extern CapsuleMenu *D_0042839C;
extern CapsuleData g_character_action_metadata_records[];
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

extern RenderRecord *acquire_render_record_buffer(s32 timeline, f32 frame);
extern void enqueue_render_graph_record(RenderRecord *record, s32);
extern void func_00271320(RenderRecord *record, s32 context, s32 capsule, s32);
extern void prepare_and_render_timeline_record(s32 timeline, f32 frame);
extern void render_record_if_active(RenderRecord *record);
extern void set_resource_translation_context(s32 data, s32 base);

static inline void select_resources(s32 data, s32 base)
{
    D_004282F8 = data;
    D_004282FC = 0;
    D_00428300 = base;
    set_resource_translation_context(data, base);
    D_00427EB8 = 0;
}

void func_00275180(s32 *selected)
{
    Resources *resources = D_0042839C->resources;
    RenderRecord *record;
    CapsuleData *capsule = &g_character_action_metadata_records[*selected];
    s32 rank;

    select_resources(D_0042839C->context_b, 0x11401380);
    record = acquire_render_record_buffer(resources->timelines->name, 0.0f);
    record->frame = *selected;
    func_00271320(record, D_0042839C->context_b, record->frame, 9);
    record->speed *= 0.8f;
    render_record_if_active(record);
    enqueue_render_graph_record(record, 1);

    select_resources(D_0042839C->context_a, 0x11401300);
    prepare_and_render_timeline_record(resources->timelines->base, capsule->kind & 3);
    if (*(u8 *)(D_0042839C->levels + *selected) > 0) {
        prepare_and_render_timeline_record(resources->timelines->level, *(u8 *)(D_0042839C->levels + *selected) - 1);
    }
    rank = capsule->rank & 7;
    if (rank > 0) {
        prepare_and_render_timeline_record(resources->timelines->star, rank - 1);
    }
    if (capsule->flags & 8) {
        prepare_and_render_timeline_record(resources->timelines->mark, 0.0f);
    }
    if (!(capsule->flags & 1)) {
        prepare_and_render_timeline_record(resources->timelines->empty, 0.0f);
    }
}

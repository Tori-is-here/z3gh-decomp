#include "m2c_prelude.h"
#include "resource_mapping.h"

typedef struct {
    u8 prefix[0x30];
    s32 cached_a, cached_b, cached_c;
    u32 reserved;
} EffectNode;

typedef struct {
    u32 mode, reserved;
    f32 time, previous_sample;
    volatile EffectNode *volatile nodes;
} EffectSamplingState;

typedef struct {
    u8 prefix[0x418];
    s32 node_count;
    EffectSamplingState sampling;
} EffectObject;
typedef struct EffectCallback EffectCallback;

typedef struct {
    void *track;
    u32 reserved;
    EffectObject *object;
    void *work;
    u32 unused;
    u32 mode;
    s32 sample, block;
    u32 unknown20;
    void (*callback)(EffectCallback *);
} EffectPayload;

struct EffectCallback {
    u8 prefix[0x20];
    s32 flags;
    u8 links[0xC];
    EffectPayload payload;
};

typedef struct {
    u8 unknown0[4];
    u8 *indices;
} ContextTable;

typedef struct {
    u8 unknown0[8];
    u8 *resource;
    ContextTable *table;
} ContextSource;

typedef struct {
    ContextSource *source;
    u8 unknown4[4];
    EffectObject **objects;
} Context;

extern EffectCallback *register_priority_ordered_record(u32, const char *, void *, void (*)(void *),
                                                        void (*)());
extern Context *get_context_record_by_index(u32, u32);
extern void *get_resource_header_entry(u8 *, s32);
extern EffectObject *create_motion_object(void *, s32, s32);
extern void *memset(void *, s32, u32);
extern void apply_render_parameter_pair_if_second_nonzero(void *, f32, f32);
extern void func_0024C5F0(void *);
extern void func_0024C470();
extern void func_0024C2E0(EffectCallback *);
extern void func_0024C110(EffectCallback *);
extern void func_0024C020(EffectCallback *);
extern char D_004223E0[], D_004223F0[], D_00422400[];
extern s32 g_script_vm_action_word_00428328;
extern EffectCallback *D_00428330, *D_00428334;
extern u8 *D_004D27CC[];

static inline void restart_effect(EffectCallback *callback)
{
    EffectPayload *effect = &callback->payload;
    EffectObject *object;
    u32 mode;
    volatile EffectSamplingState *sampling;
    s32 i;

    switch (g_script_vm_action_word_00428328) {
    case 0:
        effect->mode = 0x10000;
        break;
    case 1:
        effect->mode = 0x10000;
        break;
    case 2:
        effect->mode = 0x10001;
        break;
    case 3:
        effect->mode = 0x10000;
        break;
    }
    mode = effect->mode;
    object = effect->object;
    sampling = &object->sampling;
    if (sampling->mode != mode) {
        for (i = 0; i < object->node_count; i++) {
            sampling->nodes[i].cached_a = -1;
            sampling->nodes[i].cached_b = -1;
            sampling->nodes[i].cached_c = -1;
        }
        sampling->previous_sample = -1.0f;
    }
    sampling->mode = mode;
    effect->object->sampling.time = 0.0f;
    apply_render_parameter_pair_if_second_nonzero(effect->object, 0.0f, 1.0f);
}

static inline void create_object(EffectPayload *effect, Context *context)
{
    effect->work = initialize_resource_descriptor(context->source->resource, 0);
    effect->object = create_motion_object(effect->work, 0, 0);
    populate_object_resource_match_indices(effect->object, 0, context->source->table->indices);
}

void func_0024C670(void)
{
    void *track;
    Context *context;
    EffectCallback *task;
    EffectPayload *effect;

    memset(&D_00428330, 0, 4);
    track = get_resource_header_entry(D_004D27CC[0], 0x27F);
    context = get_context_record_by_index(0, 0);

    task = register_priority_ordered_record(0x84000000, D_004223E0, context, func_0024C5F0, func_0024C470);
    effect = &task->payload;
    task->flags &= ~0x100;
    task->flags |= 0x100;
    D_00428330 = task;
    memset(effect, 0, 4);
    effect->track = track;
    effect->block = 1;
    create_object(effect, context);
    func_0024C2E0(task);
    effect->callback = func_0024C2E0;

    task = register_priority_ordered_record(0x84000000, D_004223F0, context, func_0024C5F0, func_0024C470);
    effect = &task->payload;
    task->flags &= ~0x100;
    task->flags |= 0x100;
    D_00428334 = task;
    memset(effect, 0, 4);
    effect->track = track;
    effect->block = 2;
    create_object(effect, context);
    func_0024C110(task);
    effect->callback = func_0024C110;

    context = get_context_record_by_index(0, 1);
    task = register_priority_ordered_record(0x84000000, D_00422400, context, func_0024C5F0, func_0024C470);
    effect = &task->payload;
    task->flags &= ~0x100;
    task->flags |= 0x100;
    memset(effect, 0, 4);
    effect->object = context->objects[0];
    restart_effect(task);
    effect->callback = func_0024C020;
}

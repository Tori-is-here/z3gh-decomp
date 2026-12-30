#include "m2c_prelude.h"
#include "descriptor_render_state.h"
#include "vu_matrix_state.h"
#include "vu_inline.h"

typedef union EffectVec {
    u128 alignment;
    f32 lanes[4];
} EffectVec;
typedef struct EffectDrawParams {
    u8 reserved00[0x20];
    s16 resource_bank;
    s16 resource_id;
    u8 reserved24[0x36];
    s16 optional_bank;
    u8 reserved5C[4];
    s16 optional_id;
} EffectDrawParams;

extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern void *func_0020D490(s32, s32, s64);
extern void set_resource_translation_context(u8 *, s32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void func_0020C300(void);

extern u8 * g_render_data_base;
extern void func_0020C410(const f32 *);
typedef struct EffectRecord EffectRecord;
extern void func_0020C220(EffectRecord *, const u128 *, s32);

typedef struct EffectDrawRecord {
    u8 reserved00[8];
    u8 *actor;
    EffectDrawParams *params;
    u8 reserved10[0x10];
    EffectVec position;
    u8 reserved30[0x14];
    u8 *record;
} EffectDrawRecord;

void func_002544B0(EffectDrawRecord *effect)
{
    EffectVec delta;
    EffectDrawParams *params = effect->params;
    s32 mode = *((s32 *)(effect->actor + 0x1350));
    u8 *header = func_0020D630(mode, params->resource_bank, params->resource_id);
    s32 offset = func_0020D360(mode, params->resource_bank, params->resource_id);
    s16 selector;
    set_resource_translation_context(header, offset);
    selector = params->optional_id;
    if (selector) {
        void *context = func_0020D490(mode, params->optional_bank, selector);
        if (context)
            set_descriptor_context_pointer(context);
    }
    if (effect->record) {
        push_vu_register_state(0);
        vu_load_transform(g_render_data_base + 0x60);
        {
            const EffectVec *position = &effect->position;
            vu_subtract(&delta, (void *)(*((const EffectVec **)(g_render_data_base + 0x264))), (void *)position);
        }
        func_0020C410(delta.lanes);
        copy_vu_matrix_stack_top_or_load(0);
        func_0020C220((EffectRecord *)effect->record, &effect->position.alignment, 0);
        dispatch_descriptor_record_phase_callbacks(effect->record);
        pop_vu_register_states(1);
        func_0020C300();
    }
}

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
extern u8 *func_0020D490(s32, s32, s64);
extern void set_resource_translation_context(u8 *, s32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void func_0020C300(void);

extern u8 * D_00428160;
extern u8 *D_00427A64;
extern void func_0020C410(const void *);
typedef struct EffectRecord EffectRecord;
extern void func_0020C220(EffectRecord *, const u128 *, s32);

typedef struct EffectDrawRecord {
    u8 reserved00[8];
    u8 *actor;
    EffectDrawParams *params;
    u8 reserved10[0x10];
    EffectVec position;
    u8 reserved30[0x14];
    u8 *first;
    u8 *second;
} EffectDrawRecord;

void func_00254980(EffectDrawRecord *effect)
{
    EffectVec delta;
    EffectDrawParams *params;
    u8 *actor;
    s32 mode;
    u8 *header;
    s32 offset;
    s16 selector;
    const u8 *matrix;
    actor = effect->actor;
    params = effect->params;
    mode = *((s32 *)(actor + 0x1350));
    header = func_0020D630(mode, params->resource_bank, params->resource_id);
    offset = func_0020D360(mode, params->resource_bank, params->resource_id);
    set_resource_translation_context(header, offset);
    selector = params->optional_id;
    if (selector) {
        u8 *context = func_0020D490(mode, params->optional_bank, selector);
        if (context)
            set_descriptor_context_pointer(context);
    }
    push_vu_register_state(0);
    matrix = D_00428160 + 0x60;
    vu_load_transform((void *)matrix);
    {
        EffectVec *out = &delta;
        const EffectVec *position = &effect->position;
        const EffectVec *scene_position = *((const EffectVec **)(D_00428160 + 0x264));
        vu_subtract(out, (void *)scene_position, (void *)position);
    }
    func_0020C410(delta.lanes);
    if (effect->first) {
        copy_vu_matrix_stack_top_or_load(0);
        {
            const EffectVec *position = &effect->position;
            vu_translate((void *)position);
        }
        dispatch_descriptor_record_phase_callbacks(effect->first);
    }
    if (effect->second) {
        copy_vu_matrix_stack_top_or_load(0);
        func_0020C220((EffectRecord *)effect->second, &effect->position.alignment, 0);
        dispatch_descriptor_record_phase_callbacks(effect->second);
    }
    pop_vu_register_states(1);
    func_0020C300();
    if (*((u8 **)(D_00427A64 + 0x7c)) != 0 && *((s16 *)(D_00427A64 + 0x82)) == *((s32 *)(actor + 0x1350))) {
        header = func_0020D630(0, 7, 0);
        offset = func_0020D360(mode, 7, 0);
        set_resource_translation_context(header, offset);
        push_vu_register_state(0);
        matrix = D_00428160 + 0x60;
        vu_load_transform((void *)matrix);
        {
            EffectVec *out = &delta;
            const EffectVec *position = &effect->position;
            const EffectVec *scene_position = *((const EffectVec **)(D_00428160 + 0x264));
            vu_subtract(out, (void *)scene_position, (void *)position);
        }
        func_0020C410(delta.lanes);
        copy_vu_matrix_stack_top_or_load(0);
        {
            const EffectVec *position = &effect->position;
            vu_translate((void *)position);
        }
        dispatch_descriptor_record_phase_callbacks(*((u8 **)(D_00427A64 + 0x7c)));
        pop_vu_register_states(1);
        func_0020C300();
    }
}

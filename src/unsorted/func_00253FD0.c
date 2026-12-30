#include "m2c_prelude.h"
#include "descriptor_render_state.h"
#include "vu_matrix_state.h"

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

extern void func_0020C3C0(const void *);
extern void func_0020C030(u8 *, u8 *, s32);

typedef struct EffectDrawRecord {
    u8 reserved00[8];
    u8 *actor;
    EffectDrawParams *params;
    u8 reserved10[0x30];
    EffectVec orientation;
    u32 reserved50;
    u8 *record;
} EffectDrawRecord;

void func_00253FD0(EffectDrawRecord *effect)
{
    u8 *actor = effect->actor;
    EffectDrawParams *params = effect->params;
    s32 mode = *(s32 *)(actor + 0x1350);
    u8 *header = func_0020D630(mode, params->resource_bank, params->resource_id);
    s32 offset = func_0020D360(mode, params->resource_bank, params->resource_id);
    s16 selector;
    set_resource_translation_context(header, offset);
    selector = params->optional_id;
    if (selector) {
        void *context = func_0020D490(mode, params->optional_bank, (s64)selector);
        if (context)
            set_descriptor_context_pointer(context);
    }
    if (effect->record) {
        func_0020C3C0(0);
        if (*(s32 *)(actor + 0x1CFC) == 0x1B ||
            *(s32 *)(actor + 0xB9C) == 0x20)
            func_0020C030(effect->record, (u8 *)&effect->orientation, 0);
        dispatch_descriptor_record_phase_callbacks(effect->record);
        func_0020C300();
    }
}

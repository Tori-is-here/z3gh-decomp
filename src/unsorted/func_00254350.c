#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vector_math.h"
#include "vu_inline.h"

typedef union EffectVector {
    u128 alignment;
    f32 lanes[4];
} EffectVector;

typedef struct EffectSetup {
    f32 timer;
    u32 flags;
    u8 *owner;
    u8 *params;
    EffectVector original_position;
    EffectVector position;
    EffectVector velocity;
    EffectVector rotation;
    u32 goal_word;
    OrderedResourceRecord *volatile resource;
} EffectSetup;

extern u8 *D_00427A64;
extern u8 *D_00428160;
extern s8 D_00428074;
extern void func_0020F730(EffectVector *, const void *, u32);
extern void func_0024DEF0(u8 *, const EffectVector *, u8 *, u8 *, f32);
extern void func_0024DD70(EffectVector *, const EffectVector *, u8 *, u8 *, f32);
extern OrderedResourceDescriptorRoot *func_0020D630(s32, s32, s32);
typedef struct EffectRecord EffectRecord;
extern void func_0020C220(EffectRecord *, const u128 *, s32);

/* Setup callback at index 3 of the script effect table. */
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *((f32 *) (D_00428160 + 0x8930)); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
void func_00254350(u8 *entry)
{
    EffectSetup *effect = (EffectSetup *)entry;
    u8 *params;
    u8 *owner = effect->owner;
    s32 mode;
    f32 multiplier;
    OrderedResourceDescriptorRoot *root;
    u32 resource_flags;
    void *r;
    params = effect->params;
    mode = *((s32 *)(owner + 0x1350));
    effect->goal_word = *((u32 *)(D_00427A64 + 0x30));
    func_0020F730(&effect->original_position, owner, *((u32 *)(params + 0x2C)));
    vu_copy(&effect->position, &effect->original_position);
    func_0024DEF0((u8 *)(&effect->velocity), &effect->original_position, owner, params, 30.0f);
    multiplier = frame_step();
    scale_vector4(effect->velocity.lanes, effect->velocity.lanes, *((f32 *)(params + 0x28)) * multiplier);
    root = func_0020D630(mode, *((s16 *)(params + 0x58)), *((s16 *)(params + 0x5E)));
    if (mode)
        resource_flags = 0x04000020u;
    else
        resource_flags = 0x04000010u;
    r = create_ordered_resource_record_with_children(root, resource_flags, 0);
    effect->resource = r;
    if (r) {
        if (*((s32 *)(owner + 0x1CFC)) == 0x1B || *((s32 *)(owner + 0xB9C)) == 0x20)
            func_0024DD70(&effect->rotation, &effect->original_position, owner, params, 30.0f);
        func_0020C220((EffectRecord *)effect->resource, &effect->position.alignment, 0);
    }
}

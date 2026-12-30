#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "character_animation_state.h"
#include "vu_inline.h"

typedef union EffectVector {
    u128 qword;
    f32 lanes[4];
} EffectVector;

typedef struct EffectRecord EffectRecord;
typedef struct EffectSetup {
    f32 timer;
    u32 flags;
    u8 *owner;
    u8 *params;
    EffectVector anchor;
    EffectVector position;
    EffectVector unused30;
    u32 goal_word;
    OrderedResourceRecord *volatile resource;
    u32 unused48;
    f32 time_limit;
    f32 elapsed;
} EffectSetup;

extern u8 *D_00427A64;
extern void func_0020F730(EffectVector *, const void *, u32);
extern void func_0024DEF0(u8 *, const EffectVector *, u8 *, u8 *, f32);
extern OrderedResourceDescriptorRoot *func_0020D630(s32, s32, s32);
extern void func_0020C220(EffectRecord *, const u128 *, s32);

void func_00254880(u8 *entry)
{
    EffectSetup *effect;
    u8 *params;
    u8 *owner;
    s32 mode;
    EffectVector delta;
    OrderedResourceDescriptorRoot *root;
    u32 flags;
    EffectRecord *res;
    effect = (EffectSetup *)entry;
    params = effect->params;
    owner = effect->owner;
    mode = *((s32 *)(owner + 0x1350));
    effect->goal_word = *((u32 *)(D_00427A64 + 0x30));
    func_0020F730(&effect->anchor, owner, 1);
    vu_copy(&effect->position, &effect->anchor);
    func_0024DEF0((u8 *)(&delta), &effect->anchor, owner, params, 30.0f);
    {
        EffectVector *position = &effect->position;
        {
            void *vp_0 = &effect->position;
            void *vp_1 = &effect->position;
            void *vp_2 = &delta;
            vu_add(vp_0, vp_1, vp_2);
        }
    }
    effect->time_limit = *((f32 *)(params + 0xCC));
    effect->elapsed = 0.0f;
    root = func_0020D630(mode, *((s16 *)(params + 0x58)), *((s16 *)(params + 0x5E)));
    if (mode)
        flags = 0x04000020u;
    else
        flags = 0x04000010u;
    res = (EffectRecord *)create_ordered_resource_record_with_children(root, flags, 0);
    effect->resource = (void *)res;
    func_0020C220(res, &effect->position.qword, 0);
    if (*((s32 *)(owner + 0xB9C)) == 0x2A)
        configure_character_animation_event(owner, mode + 2, 0x2E);
}

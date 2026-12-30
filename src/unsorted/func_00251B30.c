#include "m2c_prelude.h"
#include "character_animation_state.h"
#include "ordered_resource_record.h"
#include "vector_math.h"
#include "vu_inline.h"

typedef union { u128 alignment; f32 lanes[4]; u32 words[4]; } EffectVector;
typedef struct EffectSetup {
  f32 timer;
  u32 flags_storage;
  u8 *owner;
  u8 *params;
  EffectVector original_position;
  EffectVector position;
  EffectVector velocity;
  u32 goal_word;
  OrderedResourceRecord *resource;
  u32 untouched_48;
  f32 wait_frames;
  u32 task;
} EffectSetup;

void func_0020F730(EffectVector *, const void *, u32);
OrderedResourceDescriptorRoot *func_0020D630(s32, s32, s32);
extern u8 *D_00427A64;
extern u8 *D_00428160;
extern s8 D_00428074;

void func_00251B30(EffectSetup *effect)
{
    u8 *params = effect->params;
    u8 *owner = effect->owner;
    s32 mode = *((s32 *)(owner + 0x1350));
    OrderedResourceDescriptorRoot *root;
    f32 multiplier;
    u32 resource_flags;
    EffectVector raised;
    effect->goal_word = *((u32 *)(D_00427A64 + 0x30));
    configure_character_animation_event(owner, mode + 2, 0x2d);
    func_0020F730(&effect->original_position, *((const void **)(owner + 0x1354)), 0);
    effect->original_position.lanes[1] -= 20.0f;
    {
        EffectVector *dst = &effect->position;
        EffectVector *src = &effect->original_position;
        vu_copy(dst, src);
    }
    effect->velocity.lanes[0] = 0.0f;
    effect->velocity.lanes[1] = -1.0f;
    effect->velocity.lanes[2] = 0.0f;
    effect->velocity.lanes[3] = 1.0f;
    if (D_00428160) {
        multiplier = *((f32 *)(D_00428160 + 0x8930));
    } else {
        switch (D_00428074) {
        case 3:
            multiplier = 1.2f;
            break;

        default:
            multiplier = 1.0f;
            break;
        }
    }
    scale_vector4(effect->velocity.lanes, effect->velocity.lanes, *((f32 *)(params + 0x28)) * multiplier);
    effect->wait_frames = *((f32 *)(params + 0xcc));
    effect->timer += 40.0f;
    effect->task = 0;
    root = func_0020D630(mode, *((s16 *)(params + 0x58)), *((s16 *)(params + 0x5e)));
    if (mode) {
        resource_flags = 0x04000020;
    } else {
        resource_flags = 0x04000010;
    }
    effect->resource = create_ordered_resource_record_with_children(root, resource_flags, 0);
    {
        EffectVector *dst = &raised;
        EffectVector *src = &effect->position;
        vu_copy(dst, src);
    }
    raised.lanes[1] += 100.0f;
    {
        EffectVector *dst = &effect->position;
        EffectVector *src = &raised;
        vu_copy(dst, src);
    }
}

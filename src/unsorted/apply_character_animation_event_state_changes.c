#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u16 time;
    u8 pad02[2];
    s16 set_flags;
    u8 pad06[2];
    u32 clear_flags;
    u32 opaque_0C;
} AnimationEventChange;

typedef struct {
    s16 tag;
    s16 count;
    AnimationEventChange *changes;
} AnimationEventGroup;

typedef struct {
    u8 pad00[0x1C4];
    s16 group_flags;
} AnimationEventState;

extern AnimationEventState *volatile g_current_character_animation_event_records;

void apply_character_animation_event_state_changes(f32 previous, f32 next, AnimationEventGroup *group)
{
    s32 index = 0;
    s16 count = group->count;
    while (index < count && group->changes[index].time <= previous) {
        ++index;
    }

    if (index >= count) {
        return;
    }
    while (index < group->count && group->changes[index].time <= next) {
        AnimationEventChange *change = &group->changes[index];
        g_current_character_animation_event_records->group_flags |= (int)change->set_flags;
        g_current_character_animation_event_records->group_flags &= ~(group->changes[index].clear_flags & 0x1Fu);
        ++index;
    }
}

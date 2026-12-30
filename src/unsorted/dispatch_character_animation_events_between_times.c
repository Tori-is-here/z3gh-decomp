#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u16 time;
    s8 event_type;
    s8 operation;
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
    s16 current_flags;
} AnimationEventState;

extern AnimationEventState *volatile g_current_character_animation_event_records;
typedef char EventLayout[(sizeof(AnimationEventChange)==0x10 && offsetof(AnimationEventGroup,changes)==4 && offsetof(AnimationEventState,group_flags)==0x1C4) ? 1 : -1];

extern void enqueue_character_animation_event(AnimationEventState *, AnimationEventChange *);
extern void remove_character_animation_event_by_type(AnimationEventState *, s8);

void dispatch_character_animation_events_between_times(f32 previous, f32 next, AnimationEventGroup *group)
{
    AnimationEventChange *change;
    s32 index = 0;
    s16 count = group->count;
    while (index < count && group->changes[index].time <= previous) {
        ++index;
    }

    if (index >= count) {
        return;
    }
    while (index < group->count && (change = &group->changes[index])->time <= next) {
        if (change->operation != 0) {
            enqueue_character_animation_event(g_current_character_animation_event_records, change);
            switch (((u16)group->changes[index].clear_flags) & 0x10F) {
            case 1:
                g_current_character_animation_event_records->current_flags |= 1;
                break;

            case 4:
                g_current_character_animation_event_records->current_flags |= 2;
                break;

            case 2:
                g_current_character_animation_event_records->current_flags |= 4;
                break;

            case 8:
                g_current_character_animation_event_records->current_flags |= 8;
                break;
            }

        } else {
            AnimationEventState *state = g_current_character_animation_event_records;
            s8 event_type = ((volatile AnimationEventChange *)change)->event_type;
            remove_character_animation_event_by_type(state, event_type);
        }
        ++index;
    }
}

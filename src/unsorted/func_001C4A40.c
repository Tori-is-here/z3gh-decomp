#include "m2c_prelude.h"

typedef struct Entry { s32 unknown_00[2]; s32 flags; s32 unknown_0C; s16 action; s16 distance; } Entry;
typedef struct Metadata { u8 unknown_00[0x1C]; s16 kind; u8 unknown_1E[10]; } Metadata;
extern Metadata g_character_action_metadata_records[];
static inline Metadata *action_metadata(s32 action)
{
    return &g_character_action_metadata_records[action];
}
extern s32 test_character_animation_event_condition(void *, s32, u32);
extern void apply_character_animation_distance_delta(void *, s32, f32);
extern void enqueue_character_animation_state_value(void *, s32);
extern void func_001EA470(s32, s32, u32, s32 *, f32, f32);
#define ENTRY (*(Entry **)(character + 0x17A0))
void func_001C4A40(u8 *character)
{
    if (*(s32 *)(character + 0x1554) == 0 && *(s16 *)(character + 0x1A5C) == 0) {
        if (ENTRY->flags & 1) {
            apply_character_animation_distance_delta(character, 0, ENTRY->distance);
        } else if (ENTRY->flags & 2) {
            test_character_animation_event_condition(character, ENTRY->action, 0);
            if (ENTRY->flags & 8)
                *(s16 *)(character + 0x1A5A) = 1;
            *(s16 *)(character + 0x1A58) = ENTRY->action;
            if (*(s16 *)(character + 0x1A58) > 0 && action_metadata(*(s16 *)(character + 0x1A58))->kind == 0)
                func_001EA470(1, 0x16, 0, 0, 0.0f, 1.0f);
        }
        if (*(s16 *)(character + 0x13A4) <= -1)
            enqueue_character_animation_state_value(character, -1);
        *(s16 *)(character + 0x1A5C) = 1;
    }
}

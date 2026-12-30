#include "lighting_scene_setup.h"

#include "character_light_callbacks.h"
#include "character_light_transform.h"
#include "collision_scene_records.h"
#include "render_data_context.h"
#include "render_scalar_state.h"
#include "tcb_scheduler.h"

#include <stdint.h>
#include <string.h>

/* Target 0x001E62C0. Register the named lighting task and seed the first
 * setup callback's 0x30-byte context with the selected scene vector. */
void initialize_lighting_main_task(void);

/* Target 0x001E6340. Allocate an owner and transform record for every
 * character-light entry, then initialize the complete owner span from the
 * current scene's light vector. */
void initialize_character_light_scene_owners(void);

/* Target 0x001E6130. Dispatch through the indexed scene-setup callback. */
void dispatch_character_light_scene_callback(
    int32_t callback_index, int32_t selector, const void *setup_context);

/* Target 0x001E6160. Seed the shared config from the current scene and ask
 * callback zero to initialize either the full entry span or entry zero. */
void dispatch_character_light_scene_with_current_vector(
    int32_t initialize_all);

/* Target 0x001E61D0. Retire five fixed owner slots and clear both words of
 * each render-data entry after releasing the owner/transform pair. */
void release_character_light_scene_owners(void);

/* Target 0x001E6220. Retire the previous matching task before registering
 * and seeding its replacement. */
void restart_lighting_main_task(void);

/* Target 0x001E62B0. Retire matching [LIT] MAIN task records. */
void retire_lighting_main_task_records(void);

/* Target 0x001E5E80. A selector of -1 visits the full light-entry span;
 * other selectors initialize exactly that indexed entry. */
typedef struct LightEntry { CharacterLightTransformOwner *owner; void *record; } LightEntry;
void dispatch_character_light_scene_setup(int32_t selector, const void *setup_context)
{
    int32_t index;
    int32_t end_index;
    LightEntry *entries;
    uint8_t *base = (uint8_t *)g_render_data_base;
    entries = (LightEntry *)(base + 0x268);
    if (selector == -1) {
        index = 0;
        end_index = *((int32_t *)(base + 0x8918)) * 2 + 1;
    } else {
        index = selector;
        end_index = selector + 1;
    }
    for (; index < end_index; index++) {
        dispatch_character_light_initializer(entries[index].owner, setup_context);
    }
}

extern uint32_t load_render_word(uint32_t base, uint32_t offset);

extern int32_t load_render_i32(uint32_t base, uint32_t offset);

extern int16_t load_render_i16(uint32_t base, uint32_t offset);

extern int8_t load_render_i8(uint32_t base, uint32_t offset);

extern float load_render_f32(uint32_t base, uint32_t offset);

/* Target 0x001E55C0 (2004 release). Run the per-frame character-light owner updates and
 * coordinate each owner with the shared render scalar. */
void update_character_light_main_task(void);
